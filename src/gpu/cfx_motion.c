/* SPDX-License-Identifier: GPL-3.0-or-later - ver cfx_motion.h. bind: antes de tudo; off/poll: so o trabalhador do pipeline (off tambem no fim). */
#include <stdio.h>
#include <string.h>
#include "gpu/cfx_motion.h"
#include "core/core_internal.h"

#define ALIGN (UINT64_C(2) << 20)
/* 2560x1440, o maior tamanho interno (Qualidade): 20x23 blocos de movimento + 20x12 de profundidade + 6 de HTILE */
#define POOL ((uint64_t)(20u * 23u + 20u * 12u + 6u) << 16)
static CfxTap *volatile g_tap;
static uint64_t g_mem;                   /* reservada uma vez e nunca devolvida: a GPU pode ainda ter uma copia na fila */
static uint8_t  g_nomem, g_wait;
static uint32_t g_base, g_last, g_ref, g_calls, g_logged;
static uint64_t g_t;
static OptiFrameInputs g_in;

#define RD(x) __atomic_load_n(&(x), __ATOMIC_ACQUIRE)
void cfx_motion_bind(uint64_t base, uint64_t size) {
    if (base) opti_core_logf((uint8_t)OPTI_LOG_INFO, "motion", "game image %llx", (unsigned long long)size);
    __atomic_store_n(&g_tap, base && size >= CFX_TAP_IMAGE ? (CfxTap *)(uintptr_t)(base + CFX_TAP_DATA) : NULL, __ATOMIC_RELEASE);
}
static CfxTap *tap(void) { CfxTap *t = RD(g_tap); return t && RD(t->magic) == CFX_TAP_MAGIC ? t : NULL; }
int cfx_motion_bound(void) { return RD(g_tap) != NULL; }
void cfx_motion_off(void) {
    CfxTap *t = tap();
    if (t && RD(t->en)) __atomic_store_n(&t->en, 0u, __ATOMIC_SEQ_CST);
    g_wait = 0u;
}
uint32_t cfx_motion_seq(void) {
    const CfxTap *t = tap();
    return t && RD(t->en) ? RD(t->copies) : 0u;
}
static uint32_t dim(const uint32_t *w, int y) { return y ? ((w[2] >> 14) & 0x3FFFu) + 1u : ((w[1] >> 30) | ((w[2] & 0xFFFu) << 2)) + 1u; }
static void say(uint32_t code, const char *text) {
    if (g_logged == code) return;
    g_logged = code;
    opti_core_logf((uint8_t)OPTI_LOG_INFO, "motion", "%s", text);
}
/* formato (gfx10): 64 = RG32F em 64KB_R_X, 22 = R32F em 64KB_Z_X com HTILE logo depois */
static int setup(CfxTap *t, CfxMotionAlloc alloc, void *ctx) {
    CfxTap s;
    const uint32_t c0 = RD(t->calls);
    memcpy(&s, (const void *)t, sizeof s);
    if (RD(t->calls) != c0) return 0;                      /* a rotina escreveu no meio: na proxima */
    const uint32_t w = dim(s.mv, 0), h = dim(s.mv, 1), bw = (w + 127u) >> 7;
    const uint32_t main = (bw * ((h + 127u) >> 7)) << 16, htile = (((w + 1023u) >> 10) * ((h + 1023u) >> 10)) << 16;
    const uint64_t db = (uint64_t)s.dep[0] << 8 | (uint64_t)(s.dep[1] & 255u) << 40;
    const uint64_t meta = (uint64_t)s.dep[7] << 16 | (uint64_t)(s.dep[6] >> 24) << 8;
    if (((s.mv[1] >> 20) & 0x1FFu) != 64u || ((s.dep[1] >> 20) & 0x1FFu) != 22u || ((s.mv[3] >> 20) & 31u) != 27u ||
        ((s.dep[3] >> 20) & 31u) != 24u || (s.mv[3] >> 28) != 9u || (s.dep[3] >> 28) != 9u || s.mv[6] || s.mv[7] ||
        (s.mv[0] & 255u) || (s.dep[0] & 255u) || dim(s.dep, 0) != w || dim(s.dep, 1) != h || w != s.render[0] || h != s.render[1] ||
        w < 640u || h < 360u || w > 2560u || h > 1440u || meta != db + main) {
        char l[200];
        snprintf(l, sizeof l, "unexpected data, not used: mv %08x %08x %08x %08x depth %08x %08x %08x %08x %08x %08x render %ux%u",
                 s.mv[0], s.mv[1], s.mv[2], s.mv[3], s.dep[0], s.dep[1], s.dep[2], s.dep[3], s.dep[6], s.dep[7], s.render[0], s.render[1]);
        say(2u, l);
        return 0;
    }
    if (!g_mem && !g_nomem) {
        int64_t phys = -1;
        void *va = NULL;
        if (!alloc || alloc(ctx, (POOL + ALIGN - 1u) & ~(ALIGN - 1u), ALIGN, &phys, &va) || !va || ((uintptr_t)va & 0xFFFFu)) g_nomem = 1u;
        else g_mem = (uint64_t)(uintptr_t)va;
    }
    if (!g_mem) { say(3u, "no memory for the copies"); return 0; }
    t->mv_bytes = (bw * ((h + 63u) >> 6)) << 16;
    t->dep_main = main;
    t->dep_bytes = main + htile;
    t->mv_dst = g_mem;
    t->dep_dst = g_mem + t->mv_bytes;
    if ((uint64_t)t->mv_bytes + t->dep_bytes > POOL) { say(2u, "unexpected size, not used"); return 0; }
    float sc[2];
    memcpy(sc, s.scale, sizeof sc);
    memset(&g_in, 0, sizeof g_in);
    memcpy(g_in.motion_vectors.words, s.mv, 32u);
    memcpy(g_in.depth.words, s.dep, 32u);
    g_in.motion_vectors.words[0] = (uint32_t)(t->mv_dst >> 8);
    g_in.motion_vectors.words[1] = (s.mv[1] & ~255u) | (uint32_t)(t->mv_dst >> 40);
    g_in.depth.words[0] = (uint32_t)(t->dep_dst >> 8);
    g_in.depth.words[1] = (s.dep[1] & ~255u) | (uint32_t)(t->dep_dst >> 40);
    g_in.depth.words[6] = s.dep[6] & 0xFFFFFFu;
    g_in.depth.words[7] = (uint32_t)((t->dep_dst + main) >> 16);
    g_in.motion_vectors.valid = g_in.depth.valid = 1u;
    g_in.render_width = w; g_in.render_height = h;
    g_in.mv_scale_x = sc[0]; g_in.mv_scale_y = sc[1];
    g_in.depth_inverted = (uint8_t)((s.flags & 255u) != 0u);
    g_in.pre_exposure = 1.0f;
    {
        char l[160];
        snprintf(l, sizeof l, "copying %ux%u: mv %u KB depth %u KB scale %.0f,%.0f inverted=%u jittered=%u", w, h,
                 t->mv_bytes >> 10, t->dep_bytes >> 10, (double)sc[0], (double)sc[1], g_in.depth_inverted, (s.flags >> 16) & 1u);
        g_logged = 0u;
        say(1u, l);
    }
    g_base = g_last = RD(t->copies);
    g_ref = RD(t->refused);
    __atomic_store_n(&t->en, 1u, __ATOMIC_SEQ_CST);
    return 1;
}
const OptiFrameInputs *cfx_motion_poll(CfxMotionAlloc alloc, void *ctx, uint64_t now) {
    CfxTap *t = tap();
    if (!t) return NULL;
    if (RD(t->en) && !g_mem) cfx_motion_off();             /* sobrou de um modulo anterior */
    if (!RD(t->en)) {
        if (!g_wait) { g_wait = 1u; g_t = now; g_calls = RD(t->calls); return NULL; }
        /* meio segundo: as copias que ficaram na fila terminam; duas chamadas: os dados anotados sao os de agora */
        if (now - g_t < UINT64_C(500000000) || RD(t->calls) - g_calls < 2u) return NULL;
        g_t = now;
        if (setup(t, alloc, ctx)) g_wait = 0u;
        return NULL;
    }
    const uint32_t c = RD(t->copies), r = RD(t->refused);
    if (c != g_last) { g_last = c; g_t = now; g_ref = r; }
    else if (r != g_ref && now - g_t > UINT64_C(1000000000)) {
        cfx_motion_off();
        say(4u, "the game changed the picture, measuring again");
        return NULL;
    }
    return c - g_base >= 2u ? &g_in : NULL;                /* a primeira ja passou pela GPU */
}
