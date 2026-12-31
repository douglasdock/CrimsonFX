/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX: ver cfx_osd.h. Cada imagem de destino tem um comando gravado uma vez e nunca refeito enquanto existir,
 * entao nada que a GPU ainda usa e reescrito. O texto muda na memoria que o shader le, em duas metades alternadas. */
#include "cfx_osd.h"
#include "cfx_font.h"
#include "gpu_internal.h"
#include "ps5vk/ps5vk_opti.h"
#ifdef OPTI_HAVE_SHADERS_SPV
#include "shaders_spv.h"
#endif
#include <stdlib.h>
#include <string.h>

#define PANEL_W   1600u
#define PANEL_H   96u
#define PANEL_WORDS (PANEL_W * PANEL_H / 4u)
#define DATA_AT   32u                        /* palavras: 0 = metade ativa, 4 e 12 = cabecalhos, 24 = marca da GPU */
#define SLOTS     48u
#define SLOT_WORDS 512u

struct CfxOsd {
    OptiVkContext    *vk;
    uint64_t          pool, set, set_copy;
    OptiVkComputePipe pipe, pipe_copy;
    OptiVkImage       raw, raw_src;
    OptiVkBuffer      buf;
    void             *cmd[SLOTS];
    uint32_t          used, half, full_logged;
    uint32_t          key[SLOTS][18], n[SLOTS], words[SLOTS][SLOT_WORDS];
    char              shown[CFX_OSD_TEXT];
    uint32_t          sw, sh, scorner, sbig, drawn;
};

static char g_text[CFX_OSD_TEXT];
static volatile uint32_t g_seq;

void cfx_osd_set_text(const char *t) {       /* um so escritor; leitor confere a sequencia */
    if (!t || !strncmp(t, g_text, sizeof g_text - 1u)) return;
    __atomic_add_fetch(&g_seq, 1u, __ATOMIC_ACQ_REL);
    strncpy(g_text, t, sizeof g_text - 1u);
    __atomic_add_fetch(&g_seq, 1u, __ATOMIC_ACQ_REL);
}

static uint32_t font_at(uint32_t g, uint32_t x, uint32_t y) {
    const uint32_t i = (g * CFX_GH + y) * CFX_GW + x;
    const uint32_t v = k_cfx_font[i >> 1];
    return ((i & 1u) ? v >> 4 : v & 15u) * 17u;
}

void cfx_osd_raster(const char *text, uint32_t out_w, uint32_t out_h, uint32_t corner, int big,
                    uint32_t head[8], uint8_t *pix, uint32_t cap) {
    const size_t   len = text ? strnlen(text, CFX_OSD_TEXT) : 0u;
    uint32_t       gh  = out_h * (big ? 30u : 21u) / 1080u;           /* altura da letra */
    uint32_t       gw, pad, bar, w, h, mx = out_w / 40u, my = out_h / 40u;
    size_t         c;
    memset(head, 0, 8u * sizeof *head);
    if (!len || !out_w || !out_h) return;
    if (gh < 12u) gh = 12u;
    gw = gh * CFX_GW / CFX_GH; pad = gh / 3u; bar = gh / 7u + 1u;
    w = (uint32_t)len * gw + 2u * pad + bar; h = gh + pad;
    if (w > PANEL_W || h > PANEL_H || w + 2u * mx > out_w || h + 2u * my > out_h || PANEL_W * h > cap) return;
    memset(pix, 0, PANEL_W * h);
    for (c = 0u; c < len; ++c) {
        const char    *at = strchr(k_cfx_chars, text[c]);
        const uint32_t g  = at && text[c] ? (uint32_t)(at - k_cfx_chars) : 0u;
        uint32_t       x, y;
        if (!g) continue;
        for (y = 0u; y < gh; ++y) for (x = 0u; x < gw; ++x) {         /* media da area: letra lisa em qualquer tamanho */
            uint32_t x0 = x * CFX_GW / gw, x1 = (x + 1u) * CFX_GW / gw, y0 = y * CFX_GH / gh, y1 = (y + 1u) * CFX_GH / gh, sx, sy, s = 0u;
            if (x1 <= x0) x1 = x0 + 1u;
            if (y1 <= y0) y1 = y0 + 1u;
            for (sy = y0; sy < y1; ++sy) for (sx = x0; sx < x1; ++sx) s += font_at(g, sx, sy);
            pix[(y + pad / 2u) * PANEL_W + bar + pad + (uint32_t)c * gw + x] = (uint8_t)(s / ((x1 - x0) * (y1 - y0)));
        }
    }
    head[0] = w; head[1] = h;
    head[2] = (corner == 2u || corner == 4u) ? out_w - mx - w : mx;
    head[3] = corner >= 3u ? out_h - my - h : my;
    head[5] = PANEL_W / 4u; head[6] = bar;
}

void cfx_osd_draw(CfxOsd *o, uint32_t out_w, uint32_t out_h, uint32_t corner, int big) {
    char     t[CFX_OSD_TEXT];
    uint32_t s1 = __atomic_load_n(&g_seq, __ATOMIC_ACQUIRE), half, *d;
    if (!o || (s1 & 1u)) return;
    memcpy(t, g_text, sizeof t);
    __atomic_thread_fence(__ATOMIC_ACQUIRE);
    if (__atomic_load_n(&g_seq, __ATOMIC_ACQUIRE) != s1) return;
    t[sizeof t - 1u] = 0;
    if (o->drawn && !strcmp(t, o->shown) && o->sw == out_w && o->sh == out_h && o->scorner == corner && o->sbig == (uint32_t)!!big) return;
    d = (uint32_t *)o->buf.mapped;
    if (!d) return;
    half = o->half ^ 1u;
    {
        uint32_t  head[8];
        uint32_t *at = d + DATA_AT + half * PANEL_WORDS;
        cfx_osd_raster(t, out_w, out_h, corner, big, head, (uint8_t *)at, PANEL_W * PANEL_H);
        head[4] = DATA_AT + half * PANEL_WORDS;
        memcpy(d + 4u + half * 8u, head, sizeof head);
        opti_ps5vk_flush_cache(at, PANEL_W * PANEL_H);
        opti_ps5vk_flush_cache(d, 24u * 4u);
        __atomic_store_n(&d[0], half, __ATOMIC_RELEASE);
        opti_ps5vk_flush_cache(d, 4u);
    }
    o->half = half; o->drawn = 1u;
    memcpy(o->shown, t, sizeof t);
    o->sw = out_w; o->sh = out_h; o->scorner = corner; o->sbig = (uint32_t)!!big;
}

void cfx_osd_destroy(CfxOsd *o) {
    if (!o) return;
    opti_vk_destroy_compute_pipe(o->vk, &o->pipe);
    opti_vk_destroy_compute_pipe(o->vk, &o->pipe_copy);
    if (o->pool) opti_vk_destroy_desc_pool(o->vk, o->pool);
    for (uint32_t i = 0u; i < SLOTS; i += 16u) if (o->cmd[i]) opti_vk_free_cmd_bufs(o->vk, 16u, o->cmd + i);
    opti_vk_destroy_buffer(o->vk, &o->buf);
    opti_vk_destroy_image(o->vk, &o->raw);
    opti_vk_destroy_image(o->vk, &o->raw_src);
    free(o);
}

CfxOsd *cfx_osd_create(OptiVkContext *vk) {
    static const OptiVkBindingDesc bind[3] = {{0u, OPTI_VK_BIND_STORAGE_BUFFER}, {1u, OPTI_VK_BIND_STORAGE_IMAGE}, {2u, OPTI_VK_BIND_SAMPLED_IMAGE}};
    const uint32_t *spv = NULL, *spv2 = NULL;
    size_t          n = 0u, n2 = 0u;
    OptiVkDescWrite w[3];
    CfxOsd         *o;
    if (!vk || !opti_vk_ctx_is_ready(vk)) return NULL;
#ifdef OPTI_HAVE_SHADERS_SPV
    for (size_t i = 0u; i < (size_t)OPTI_SPV_SHADER_COUNT; ++i) {
        if (strstr(g_opti_spv_shaders[i].name, "opti_cfx_osd")) { spv = g_opti_spv_shaders[i].words; n = g_opti_spv_shaders[i].word_count; }
        if (strstr(g_opti_spv_shaders[i].name, "opti_cfx_real")) { spv2 = g_opti_spv_shaders[i].words; n2 = g_opti_spv_shaders[i].word_count; }
    }
#endif
    if (!spv || !spv2 || !(o = (CfxOsd *)calloc(1u, sizeof *o))) return NULL;
    o->vk = vk;
    memset(w, 0, sizeof w);
    w[0].binding = 0u; w[0].kind = OPTI_VK_BIND_STORAGE_BUFFER; w[0].buf = &o->buf;
    w[0].buf_range = (DATA_AT + 2u * PANEL_WORDS) * 4u;
    w[1].binding = 1u; w[1].kind = OPTI_VK_BIND_STORAGE_IMAGE; w[1].img = &o->raw;
    w[2].binding = 2u; w[2].kind = OPTI_VK_BIND_SAMPLED_IMAGE; w[2].img = &o->raw_src;
    if (opti_vk_create_buffer(vk, w[0].buf_range, 0, 1, &o->buf) != 0 || !o->buf.mapped ||
        opti_vk_create_image_2d(vk, 8u, 8u, OPTI_VK_FMT_RGBA8, 1, 0, &o->raw) != 0 ||
        opti_vk_create_image_2d(vk, 8u, 8u, OPTI_VK_FMT_RGBA8, 0, 1, &o->raw_src) != 0 ||
        opti_vk_create_desc_pool(vk, 4u, &o->pool) != 0 ||
        opti_vk_alloc_cmd_bufs(vk, 16u, o->cmd) != 0 || opti_vk_alloc_cmd_bufs(vk, 16u, o->cmd + 16) != 0 ||
        opti_vk_alloc_cmd_bufs(vk, 16u, o->cmd + 32) != 0 ||   /* limite: 16 por pedido */
        opti_vk_create_compute_pipe(vk, spv, n, bind, 2u, 16u, &o->pipe) != 0 ||
        opti_vk_alloc_and_update_set(vk, o->pool, &o->pipe, w, 2u, &o->set) != 0 ||
        opti_vk_create_compute_pipe(vk, spv2, n2, bind, 3u, 16u, &o->pipe_copy) != 0 ||
        opti_vk_alloc_and_update_set(vk, o->pool, &o->pipe_copy, w, 3u, &o->set_copy) != 0) {
        cfx_osd_destroy(o);
        return NULL;
    }
    return o;
}

static int slot_for(CfxOsd *o, const OptiGfx10Desc *d, const OptiGfx10Desc *src, uint32_t w, uint32_t h, int hdr) {
    uint32_t key[18], i, pc[4] = {w | h << 16, hdr ? 1u : 0u, 0u, 0u};
    uint32_t *mark = (uint32_t *)o->buf.mapped + 24u;
    memset(key, 0, sizeof key);
    if (src) memcpy(key + 10, src->words, 32u);
    memcpy(key, d->words, 32u); key[8] = pc[0]; key[9] = pc[1];
    for (i = 0u; i < o->used; ++i) if (!memcmp(o->key[i], key, sizeof key)) return o->n[i] ? (int)i : -1;
    if (o->used >= SLOTS) return -1;
    i = o->used++;
    memcpy(o->key[i], key, sizeof key);
    if (opti_vk_cmd_begin(o->vk, o->cmd[i]) != 0) return -1;
    opti_ps5vk_set_raw_view((OptiVkImageView)(uintptr_t)o->raw.view, d->words);
    if (src) {
        opti_ps5vk_set_raw_view((OptiVkImageView)(uintptr_t)o->raw_src.view, src->words);
        opti_vk_cmd_dispatch(o->vk, o->cmd[i], &o->pipe_copy, o->set_copy, pc, sizeof pc, (w + 7u) / 8u, (h + 7u) / 8u, 1u);
        opti_ps5vk_set_raw_view((OptiVkImageView)(uintptr_t)o->raw_src.view, NULL);
    } else {
        opti_vk_cmd_dispatch(o->vk, o->cmd[i], &o->pipe, o->set, pc, sizeof pc, PANEL_W / 8u, PANEL_H / 8u, 1u);
    }
    opti_ps5vk_set_raw_view((OptiVkImageView)(uintptr_t)o->raw.view, NULL);
    if (opti_vk_cmd_end(o->vk, o->cmd[i]) != 0) return -1;
    o->n[i] = opti_ps5vk_build_inline(o->cmd[i], o->words[i], SLOT_WORDS, NULL, 0u, mark, 1u);
    return o->n[i] ? (int)i : -1;
}

uint32_t cfx_osd_tail(CfxOsd *o, const OptiGfx10Desc *const *img, uint32_t count, uint32_t w, uint32_t h, int hdr,
                      const OptiGfx10Desc *src, uint32_t *dst, uint32_t max) {
    int      s[3];
    uint32_t i, at = 17u;
    uint64_t mark;
    if (!o || !o->drawn || !count || count > 3u || w > 0xFFFFu || h > 0xFFFFu) return 0u;
    if (src && (!src->valid || opti_tsharp_width(src->words) != w || opti_tsharp_height(src->words) != h)) return 0u;
    for (i = 0u; i < count; ++i) {
        if (!img[i] || !img[i]->valid || opti_tsharp_width(img[i]->words) != w || opti_tsharp_height(img[i]->words) != h ||
            img[i]->words[6] != img[0]->words[6] || (s[i] = slot_for(o, img[i], i + 1u == count ? src : NULL, w, h, hdr)) < 0) {
            if (o->used >= SLOTS && !o->full_logged) { o->full_logged = 1u; opti_core_logf((uint8_t)OPTI_LOG_WARN, "osd", "too many images; panel off until the generator restarts"); }
            return 0u;
        }
        at += o->n[s[i]];
    }
    if (at > max) return 0u;
    /* O pacer troca o endereco e o valor desta barreira, como nas outras. Antes de desenhar, espera o gerador terminar. */
    mark = (uint64_t)(uintptr_t)((uint32_t *)o->buf.mapped + 24u);
    dst[0] = OPTI_PS5VK_RELEASE_MEM_HDR; dst[1] = OPTI_PS5VK_BARRIER_EOP_FULL_WORD; dst[2] = OPTI_PS5VK_BARRIER_DATA_SEL;
    dst[3] = (uint32_t)mark; dst[4] = (uint32_t)(mark >> 32); dst[5] = 1u; dst[6] = dst[7] = 0u;
    dst[8] = OPTI_PS5VK_WAIT_REG_MEM64_HDR; dst[9] = OPTI_PS5VK_WAIT_GEQUAL_PFP;
    dst[10] = dst[3]; dst[11] = dst[4]; dst[12] = 1u; dst[13] = 0u; dst[14] = dst[15] = 0xFFFFFFFFu;
    dst[16] = OPTI_PS5VK_WAIT_POLL_INTERVAL;
    for (i = 0u, at = 17u; i < count; ++i) { memcpy(dst + at, o->words[s[i]], o->n[s[i]] * 4u); at += o->n[s[i]]; }
    return at;
}
