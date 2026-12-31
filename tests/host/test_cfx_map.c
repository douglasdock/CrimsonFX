/* SPDX-License-Identifier: GPL-3.0-or-later - MOTION: liga/desliga no jogo simulado, preparo das copias e a rotina de verdade em C. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "loader/crimson_patch.h"
#include "loader/cfx_map.h"
#include "loader/cfx_tap.h"
#include "gpu/cfx_motion.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FALHOU linha %d: %s\n", __LINE__, #x); exit(1); } } while (0)
#define B 0x400000u
int tap(uint8_t *ctx, const uint8_t *desc, CfxTap *t, int (*ffx)(void *, const uint8_t *));
#include "../../tools/motion_tap.c"

static uint8_t call[8], cave[TAP_LEN], data[0x100];
static int writes, fail_at = -1;
static uint64_t now;
static uint8_t *at(uint64_t va, size_t n) {
    va -= B;
    if (va >= TAP_CALL && va + n <= TAP_CALL + 8) return call + (va - TAP_CALL);
    if (va >= TAP_CAVE && va + n <= TAP_CAVE + TAP_LEN) return cave + (va - TAP_CAVE);
    if (va >= TAP_DATA && va + n <= TAP_DATA + sizeof data) return data + (va - TAP_DATA);
    return NULL;
}
static int rd(uint64_t va, void *d, size_t n) { uint8_t *p = at(va, n); if (!p) return -1; memcpy(d, p, n); return 0; }
static int wr(uint64_t va, const uint8_t a[8], const uint8_t b[8]) {
    uint8_t *p = at(va, 8);
    CHECK(p && !(va & 7) && !memcmp(p, a, 8));
    if (p == call && !memcmp(b, tap_now, 8)) CHECK(!memcmp(cave, tap_code, TAP_LEN) && ((CfxTap *)(void *)data)->magic == CFX_TAP_MAGIC);
    if (fail_at >= 0 && writes >= fail_at) return -1;
    writes++; memcpy(p, b, 8); return 0;
}
static int alive(void) { return 1; }
static void lg(const char *l) { (void)l; }
static struct io O = {rd, wr, alive, lg, B, &GAME[1]};
static char seen[200];
static void run(int ms, int want) { for (int i = 0; i < ms; i += 500) { now += 500; const char *s = cfx_map_tick(&O, want, now); if (s) snprintf(seen, sizeof seen, "%s", s); } }
static void fresh(void) { cfx_map_closed(); memcpy(call, tap_was, 8); memset(cave, 0, sizeof cave); memset(data, 0, sizeof data); writes = 0; fail_at = -1; seen[0] = 0; }
static int off(void) { return !memcmp(call, tap_was, 8); }
static void test_map(void) {
    fresh(); CHECK(!cfx_map_ok()); run(1000, 0); CHECK(!writes && off() && cfx_map_ok());
    run(500, 1); CHECK(!off() && writes == (int)(TAP_LEN / 8) + 2); run(30000, 1); CHECK(!off() && !seen[0]);
    run(500, 0); CHECK(off() && cfx_map_ok()); writes = 0; run(500, 1); CHECK(!off() && writes == 1);      /* de novo: so a chamada */
    data[0] = 1; cfx_map_closed(); run(500, 0); CHECK(off()); run(500, 1); CHECK(!off());                  /* ferramenta reaberta */
    fresh(); cave[40] = 1; run(1000, 1); CHECK(!writes && off() && strstr(seen, "nothing was changed") && !cfx_map_ok());
    fresh(); data[0x20] = 1; run(1000, 1); CHECK(!writes && off() && !cfx_map_ok());
    fresh(); call[5] ^= 1; run(1000, 1); CHECK(!writes && !cfx_map_ok());
    fresh(); O.g = &GAME[0]; run(1000, 1); CHECK(!writes && !cfx_map_ok()); O.g = &GAME[1];
    for (int n = 0; n <= (int)(TAP_LEN / 8) + 1; n++) { fresh(); fail_at = n; run(1000, 1); CHECK(off() && strstr(seen, "nothing was changed")); fail_at = -1; cfx_map_closed(); run(500, 1); CHECK(!off()); }
    fresh(); run(500, 1); fail_at = 0; run(500, 0); CHECK(strstr(seen, "restart the PS5") && !cfx_map_ok()); writes = 0; run(5000, 1); CHECK(!writes);
}
/* ---- a rotina e o preparo, com os numeros medidos no PS5 dele ---- */
static uint8_t *img, obj[0x100], desc[0x1b0];
static uint32_t mv[8], dep[8], dcb[4096], *cb[4], *pool;
static int rc, allocs, calls;
static int ffx(void *c, const uint8_t *d) { CHECK(c == obj + 0x40 && d == desc); calls++; cb[2] += 10; return rc; }
static CfxTap *T(void) { return (CfxTap *)(void *)(img + CFX_TAP_DATA); }
static void mode(uint32_t w, uint32_t h, uint32_t dep_hi) {
    static const uint32_t M[8] = {0x20b85500, 0xc4000000, 0x00efc1a9, 0x91b0022c, 0, 0x00700000, 0, 0}, D[8] = {0x2094ce00, 0xc1600000, 0x00efc1a9, 0x91800204, 0, 0x00700000, 0x00280000, 0x0020953e};
    float s[2] = {(float)w, -(float)h};
    memcpy(mv, M, 32); memcpy(dep, D, 32); dep[0] = dep_hi;
    mv[1] = dep[1] = 0; mv[1] = 0xc4000000u | ((w - 1u) & 3u) << 30; dep[1] = 0x01600000u | ((w - 1u) & 3u) << 30; mv[1] = 0x04000000u | ((w - 1u) & 3u) << 30;
    mv[2] = dep[2] = ((w - 1u) >> 2) | (h - 1u) << 14;
    { const uint32_t mb = (((w + 127u) >> 7) * ((h + 127u) >> 7)) << 16; const uint64_t m = ((uint64_t)dep[0] << 8) + mb; dep[7] = (uint32_t)(m >> 16); }
    memcpy(desc + 0x170, s, 8); memcpy(desc + 0x178, &w, 4); memcpy(desc + 0x17c, &h, 4);
}
static void frame(void) { cb[2] = dcb; CHECK(tap(obj + 0x40, desc, T(), ffx) == rc); }
static int32_t al(void *c, uint64_t n, uint64_t a, int64_t *ph, void **va) { (void)c; (void)ph; CHECK(n >= 26u << 20 && a == 2u << 20); allocs++; *va = pool; return pool ? 0 : -1; }
static uint64_t ns;
static const OptiFrameInputs *go(int n) { const OptiFrameInputs *r = NULL; for (int i = 0; i < n; i++) { ns += 16000000u; frame(); r = cfx_motion_poll(al, NULL, ns); } return r; }
static void test_motion(void) {
    void *p;
    CHECK((img = calloc(1, CFX_TAP_IMAGE)) && !posix_memalign(&p, 2u << 20, 28u << 20)); pool = p;
    cb[0] = dcb; cb[1] = cb[3] = dcb + 4096; ns = 1000000000;
    p = cb; memcpy(desc + 0x10, &p, 8); p = mv; memcpy(desc + 0x78, &p, 8); p = dep; memcpy(desc + 0x48, &p, 8);
    obj[0x34] = 1; obj[0x35] = 1;
    mode(1704, 960, 0x2094ce00);
    CHECK(!cfx_motion_bound()); cfx_motion_bind((uint64_t)(uintptr_t)img, 0x1000); CHECK(!cfx_motion_bound());
    cfx_motion_bind((uint64_t)(uintptr_t)img, CFX_TAP_IMAGE); CHECK(cfx_motion_bound()); CHECK(!go(100) && !allocs && !T()->en);   /* sem a marca da ferramenta */
    T()->magic = CFX_TAP_MAGIC; CHECK(cfx_motion_bound());
    const OptiFrameInputs *in = go(60);
    CHECK(in && allocs == 1 && T()->en && cfx_motion_seq() > 2 && !T()->refused);
    CHECK(T()->mv_bytes == 210u << 16 && T()->dep_main == 112u << 16 && T()->dep_bytes == (112u + 2u) << 16);   /* bate com os enderecos medidos */
    CHECK(in->depth_inverted == 1 && in->mv_scale_x == 1704.0f && in->mv_scale_y == -960.0f && in->render_width == 1704);
    const uint64_t P = (uint64_t)(uintptr_t)pool;
    CHECK(((uint64_t)in->motion_vectors.words[0] << 8 | (uint64_t)(in->motion_vectors.words[1] & 255u) << 40) == P && in->motion_vectors.words[2] == mv[2] && in->motion_vectors.words[3] == mv[3]);
    CHECK((uint64_t)in->depth.words[7] << 16 == P + (210u << 16) + (112u << 16));
    /* os pacotes */
    frame(); CHECK(cb[2] == dcb + 24);
    CHECK(dcb[10] == 0xC0055000u && dcb[11] == 0x60300000u && dcb[12] == 0xb8550000u && dcb[13] == 0x20u && ((uint64_t)dcb[15] << 32 | dcb[14]) == P && dcb[16] == 210u << 16);
    CHECK(dcb[17] == 0xC0055000u && dcb[18] == 0xE0300000u && dcb[19] == 0x94ce0000u && dcb[20] == 0x20u && ((uint64_t)dcb[22] << 32 | dcb[21]) == P + (210u << 16) && dcb[23] == 114u << 16);
    /* a profundidade alterna de lugar */
    mode(1704, 960, 0x20993a00); { uint32_t c = T()->copies; frame(); CHECK(T()->copies == c + 1 && dcb[19] == 0x993a0000u); }
    /* qualquer coisa fora do esperado: nada entra no quadro */
    uint32_t c = T()->copies;
    mv[3] ^= 1u << 20; frame(); CHECK(cb[2] == dcb + 10); mv[3] ^= 1u << 20; mv[0] |= 1; frame(); CHECK(cb[2] == dcb + 10); mv[0] &= ~1u;
    dep[7]++; frame(); CHECK(cb[2] == dcb + 10); dep[7]--; dep[6] ^= 1u << 21; frame(); CHECK(cb[2] == dcb + 10); dep[6] ^= 1u << 21;
    cb[3] = dcb + 200; frame(); CHECK(cb[2] == dcb + 10); cb[3] = dcb + 4096; rc = 3; frame(); CHECK(cb[2] == dcb + 10); rc = 0;
    p = NULL; memcpy(desc + 0x78, &p, 8); frame(); CHECK(cb[2] == dcb + 10); p = mv; memcpy(desc + 0x78, &p, 8);
    CHECK(T()->copies == c); CHECK(go(3) && T()->copies == c + 3);
    /* menu sem FSR: continua com os ultimos dados e o contador parado (o gerador se desliga pelo contador) */
    for (int i = 0; i < 200; i++) { ns += 16000000u; CHECK(cfx_motion_poll(al, NULL, ns)); }
    /* trocou de resolucao: para, espera, mede de novo na mesma memoria */
    mode(1920, 1080, 0x2094ce00); in = go(40); in = go(100); CHECK(in && in->render_width == 1920 && allocs == 1 && T()->mv_bytes == (15u * 17u) << 16);
    /* desligar e ligar */
    cfx_motion_off(); CHECK(!T()->en && !cfx_motion_seq()); c = T()->copies; frame(); CHECK(T()->copies == c && cb[2] == dcb + 10);
    CHECK(!go(10)); CHECK(go(60) && allocs == 1);
    /* formato diferente: nunca liga */
    cfx_motion_off(); mv[1] ^= 1u << 20; CHECK(!go(200) && !T()->en); mv[1] ^= 1u << 20; mode(3840, 2160, 0x2094ce00); CHECK(!go(200) && !T()->en);
    mode(2560, 1440, 0x2094ce00); in = go(200); CHECK(in && in->render_width == 2560 && T()->mv_bytes == (20u * 23u) << 16 && T()->dep_bytes == (20u * 12u + 6u) << 16 && allocs == 1);
    cfx_motion_bind(0, 0); CHECK(!cfx_motion_bound());
    free(img); free(pool);
}
int main(void) { test_map(); test_motion(); puts("[ok] test_cfx_map"); return 0; }
