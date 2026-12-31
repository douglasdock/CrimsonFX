/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "loader/gta1003_budget.h"

#include <string.h>

#include "opti_config.h"

static const uint32_t k_sites[OPTI_GTA1003_SITES] = {
    0x00806e3bu, 0x00c41dd8u, 0x00c42009u, 0x063b8558u, 0x066c1db2u,
    0x083f7794u, 0x083f7b84u, 0x084b84b4u, 0x08a6d8ccu, 0x08a6df48u
};

int opti_gta1003_scope(const char *title, const char *version, uint32_t model) {
    return title && version && model == (uint32_t)OPTI_CONSOLE_BASE &&
           strcmp(title, OPTI_GTA1003_TITLE) == 0 && strcmp(version, OPTI_GTA1003_VERSION) == 0;
}

uint64_t opti_gta1003_site(unsigned i) {
    return i < OPTI_GTA1003_SITES ? k_sites[i] : 0u;
}

/* An execute-only page can report success without copying: read twice over different
 * fillers so leftover bytes are never taken for the game's. */
static int read_u64(OptiGta1003Read rd, void *ctx, uint64_t va, uint64_t *out) {
    uint64_t a = UINT64_C(0x5aa55aa55aa55aa5), b = UINT64_C(0xa55aa55aa55aa55a);
    if (rd(ctx, va, &a, sizeof(a)) != 0 || rd(ctx, va, &b, sizeof(b)) != 0 || a != b) {
        return -1;
    }
    *out = a;
    return 0;
}

static int write_u64(OptiGta1003Read rd, OptiGta1003Write wr, void *ctx, uint64_t va, uint64_t v) {
    uint64_t now = 0u;
    return (wr(ctx, va, &v, sizeof(v)) == 0 && read_u64(rd, ctx, va, &now) == 0 && now == v) ? 0 : -1;
}

OptiGta1003Result opti_gta1003_apply(uint64_t base, OptiGta1003Read rd, OptiGta1003Write wr,
                                     void *ctx, unsigned *matched_out) {
    const uint64_t reduced = OPTI_GTA1003_POOL - OPTI_GTA1003_CUT_BYTES;
    unsigned       stock = 0u, done = 0u, i;
    uint64_t       heap = 0u;

    if (matched_out) *matched_out = 0u;
    if (!base || !rd || !wr) return OPTI_GTA1003_NOT_READY;
    for (i = 0u; i < OPTI_GTA1003_SITES; ++i) {
        uint64_t cur = 0u;
        if (read_u64(rd, ctx, base + k_sites[i], &cur) != 0) continue;
        if (cur == OPTI_GTA1003_POOL) ++stock;
        else if (cur == reduced) ++done;
    }
    if (matched_out) *matched_out = stock + done;
    if (done == OPTI_GTA1003_SITES) return OPTI_GTA1003_APPLIED;
    if (stock != OPTI_GTA1003_SITES) return OPTI_GTA1003_NOT_READY;
    if (read_u64(rd, ctx, base + OPTI_GTA1003_HEAP_RVA, &heap) != 0) return OPTI_GTA1003_NOT_READY;
    if (heap != 0u) return OPTI_GTA1003_TOO_LATE;

    for (i = 0u; i < OPTI_GTA1003_SITES; ++i) {
        if (write_u64(rd, wr, ctx, base + k_sites[i], reduced) != 0) {
            int      ok = 1;
            unsigned j;
            for (j = 0u; j <= i; ++j) {
                if (write_u64(rd, wr, ctx, base + k_sites[j], OPTI_GTA1003_POOL) != 0) ok = 0;
            }
            return ok ? OPTI_GTA1003_RESTORED : OPTI_GTA1003_UNCERTAIN;
        }
    }
    return OPTI_GTA1003_APPLIED;
}
