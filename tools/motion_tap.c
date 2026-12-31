/* SPDX-License-Identifier: GPL-3.0-or-later
 * Codigo colocado no fim do executavel do Crimson Desert 01.000.828 (ver tools/gen_motion_tap.py). Sem pilha extra, sem
 * chamadas alem da original e sem mexer em registradores da GPU: so dois pacotes DMA_DATA depois dos do FSR. */
#include "../src/gpu/cfx_motion.h"
typedef int (*Ffx)(void *, const uint8_t *);
#define U32(p) (*(const uint32_t *)(p))
#define PTR(p) (*(uint32_t *const *)(p))

static uint32_t *dma(uint32_t *q, uint64_t src, uint64_t dst, uint32_t n, uint32_t sync) {
    q[0] = 0xC0055000u;                       /* DMA_DATA, 7 palavras */
    q[1] = 0x60300000u | sync;                /* ME, origem e destino pela cache L2 */
    q[2] = (uint32_t)src; q[3] = (uint32_t)(src >> 32);
    q[4] = (uint32_t)dst; q[5] = (uint32_t)(dst >> 32);
    q[6] = n;
    return q + 7;
}
int tap(uint8_t *ctx, const uint8_t *desc, CfxTap *t, Ffx ffx) {
    const int rc = ffx(ctx, desc);
    const uint32_t *const mv = PTR(desc + 0x78), *const dep = PTR(desc + 0x48);
    uint32_t **const cb = (uint32_t **)PTR(desc + 0x10);
    const uint32_t flags = ctx[-12] | (uint32_t)ctx[-11] << 8 | (uint32_t)ctx[-9] << 16;
    t->calls = t->calls + 1;
    if (rc || !mv || !dep || !cb) return rc;
    if (!t->en) {
        for (int i = 0; i < 8; i++) { t->mv[i] = mv[i]; t->dep[i] = dep[i]; }
        for (int i = 0; i < 2; i++) { t->scale[i] = U32(desc + 0x170 + 4 * i); t->render[i] = U32(desc + 0x178 + 4 * i); }
        t->flags = flags;
        return rc;
    }
    const uint64_t a = (uint64_t)mv[0] << 8 | (uint64_t)(mv[1] & 255u) << 40, b = (uint64_t)dep[0] << 8 | (uint64_t)(dep[1] & 255u) << 40;
    const uint64_t meta = (uint64_t)dep[7] << 16 | (uint64_t)(dep[6] >> 24) << 8;
    uint32_t bad = (mv[0] | dep[0]) & 255u;   /* 64 KB */
    bad |= (mv[1] ^ t->mv[1]) >> 8 | (dep[1] ^ t->dep[1]) >> 8 | (mv[6] ^ t->mv[6]) | (mv[7] ^ t->mv[7]) | ((dep[6] ^ t->dep[6]) & 0xFFFFFFu);
    for (int i = 2; i < 6; i++) bad |= (mv[i] ^ t->mv[i]) | (dep[i] ^ t->dep[i]);
    for (int i = 0; i < 2; i++) bad |= (U32(desc + 0x170 + 4 * i) ^ t->scale[i]) | (U32(desc + 0x178 + 4 * i) ^ t->render[i]);
    if (bad || flags != t->flags || meta != b + t->dep_main) { t->why = 1; goto no; }
    uint32_t *q = cb[2];                      /* cursor que sobe; cb[3] e o que desce */
    if (cb[3] < q || cb[3] - q < 256) { t->why = 2; goto no; }
    q = dma(q, a, t->mv_dst, t->mv_bytes, 0);
    q = dma(q, b, t->dep_dst, t->dep_bytes, 0x80000000u);   /* CP_SYNC: o que vem depois espera as duas */
    cb[2] = q;
    t->copies = t->copies + 1;
    return rc;
no:
    t->refused = t->refused + 1;
    return rc;
}
