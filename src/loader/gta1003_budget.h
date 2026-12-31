/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef OPTI_GTA1003_BUDGET_H
#define OPTI_GTA1003_BUDGET_H
#include <stddef.h>
#include <stdint.h>

/* GTA VI PPSA16755 01.003.001, PS5 Base only.
 * The main pool size (6236 MiB) is a 64-bit immediate at ten code sites. The site
 * list comes from ViceTuner's 01.003.001 profile (HSgod/ViceTuner, GPL-3.0). All ten
 * are checked before the first write; a failed write restores every site. */
#define OPTI_GTA1003_TITLE     "PPSA16755"
#define OPTI_GTA1003_VERSION   "01.003.001"
#define OPTI_GTA1003_SITES     10u
#define OPTI_GTA1003_POOL      UINT64_C(0x185c00000)
#define OPTI_GTA1003_CUT_BYTES (UINT64_C(512) << 20)
/* Render heap size in .bss: nonzero once the game has set up its pools. */
#define OPTI_GTA1003_HEAP_RVA  UINT64_C(0x0e2ee5a0)

typedef enum OptiGta1003Result {
    OPTI_GTA1003_APPLIED   = 1,
    OPTI_GTA1003_NOT_READY = 0,  /* nothing written, may be retried */
    OPTI_GTA1003_TOO_LATE  = -1, /* pools already created, nothing written */
    OPTI_GTA1003_RESTORED  = -2, /* a write failed and all sites are stock again */
    OPTI_GTA1003_UNCERTAIN = -3  /* a write failed and a site could not be restored */
} OptiGta1003Result;

typedef int (*OptiGta1003Read)(void *, uint64_t, void *, size_t);
typedef int (*OptiGta1003Write)(void *, uint64_t, const void *, size_t);

int opti_gta1003_scope(const char *title, const char *version, uint32_t model);
uint64_t opti_gta1003_site(unsigned i);
/* matched_out: sites holding the stock value (or the reduced one) at the last check. */
OptiGta1003Result opti_gta1003_apply(uint64_t base, OptiGta1003Read rd, OptiGta1003Write wr,
                                     void *ctx, unsigned *matched_out);
#endif
