/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef OPTI_ACS_COMPAT_H
#define OPTI_ACS_COMPAT_H

#include <string.h>
#include "opti_config.h"
#include "opti_ipc.h"

/* Scope experimental code to the game version and console that produced the
 * observed HDR/SDR and audio reports. Unknown versions and PPSA20397 retain
 * the previous behavior until independently validated. */
static inline int opti_acs_experimental_target(const char *title,
                                                const char *version,
                                                uint32_t model) {
    return title && version && model == OPTI_CONSOLE_BASE &&
           !strcmp(title, "PPSA20396") && !strcmp(version, "01.023.086");
}

static inline int opti_acs_early_capture_candidate(const char *title,
        const char *version, uint32_t model, int wait_swap,
        const OptiConfig *cfg, unsigned patch_count) {
    return opti_acs_experimental_target(title, version, model) &&
           wait_swap && cfg && !patch_count && !cfg->force_120hz &&
           cfg->fg_mode == OPTI_FG_LSFG && cfg->fg_multiplier == OPTI_FG_MULT_X2 &&
           cfg->upscaler == OPTI_UPSCALER_OFF;
}

/* Off/Off stage and LSFG x2 activation deliberately use the same restricted
 * configuration. Keep the global game-patch preference untouched; require an
 * independently resolved, patch-free default profile at capture and handoff. */
static inline int opti_acs_deferred_profile_ok(const char *id, unsigned patch_count) {
    return id && !strcmp(id, "default") && patch_count == 0u;
}
static inline int opti_acs_deferred_config_ok(const OptiConfig *cfg, int activate) {
    return cfg && cfg->auto_launch &&
           !cfg->force_120hz && cfg->upscaler == OPTI_UPSCALER_OFF &&
           cfg->fg_multiplier == OPTI_FG_MULT_X2 &&
           cfg->fg_mode == (activate ? OPTI_FG_LSFG : OPTI_FG_OFF);
}
#define OPTI_ACS_CAPTURE_MAX_MS 120000u
static inline int opti_acs_capture_window_ok(uint64_t armed, uint64_t now) {
    return armed && now >= armed && now - armed <= OPTI_ACS_CAPTURE_MAX_MS;
}
/* Return the first rejection reason. The only AUDIO3 eligibility change
 * is the additional exact, console-observed format/layout. */
static inline const char *opti_acs_delayed_record_reason(const OptiEarlySwapData *r) {
    uint64_t fmt = 0u;
    if (!r) return "no_record";
    if (r->magic != OPTI_EARLY_SWAP_MAGIC) return "native_success_not_published";
    if (r->calls_seen != 1u) return "registration_count";
    if (r->handle < 0) return "invalid_handle";
    if (r->set_index != 0) return "non_main_set";
    if (r->start_index != 0) return "nonzero_start";
    if (r->buf_count < 2 || r->buf_count > (int32_t)OPTI_EARLY_SWAP_MAX_BUF)
        return "buffer_count";
    if (r->buf0_metadata != 0u) return "nonzero_metadata";
    memcpy(&fmt, r->attr80 + 0x20u, sizeof(fmt));
    /* The ACS reports 55/44/Novo show the same complete format word:
     * 0x8100070422000000, in a native-success capture and ordinary HDR
     * presentation at 2160p with three game buffers. Admit only that exact
     * additional format and matching captured layout; do not relabel HDR
     * as SDR or request a VideoOut mode change. Keep all other gates. */
    if ((fmt >> 56) != 0x80u) {
        if (fmt != UINT64_C(0x8100070422000000))
            return "unsupported_delayed_format";
        if (r->buf_count != 3 || r->category != 0)
            return "known_hdr_layout_mismatch";
    }
    for (int i = 0; i < r->buf_count; ++i) {
        if (!r->buf_va[i]) return "null_buffer";
        for (int j = 0; j < i; ++j)
            if (r->buf_va[i] == r->buf_va[j]) return "duplicate_buffer";
    }
    return NULL;
}
static inline int opti_acs_delayed_record_ok(const OptiEarlySwapData *r) {
    return opti_acs_delayed_record_reason(r) == NULL;
}

/* Validate a whole readable interval, even when split into adjacent VMAs.
 * Unlike a search/scan, never skip a hole, probe past an invalid region, or
 * reduce the required interval. The callback is a protection query only. */
typedef int32_t (*OptiAcsSpanQuery)(void *ctx, uint64_t address,
                                    uint64_t *lo, uint64_t *hi, uint32_t *prot);
typedef struct OptiAcsSpanCheck {
    uint64_t covered;
    uint64_t first_span;
    uint32_t segments;
    uint32_t last_prot;
    int32_t last_rc;
    const char *reason;
} OptiAcsSpanCheck;
#define OPTI_ACS_MAP_MAX_SEGMENTS 32u
static inline int opti_acs_readable_span(OptiAcsSpanQuery query, void *ctx,
        uint64_t base, uint64_t need, OptiAcsSpanCheck *out) {
    OptiAcsSpanCheck result = {0};
    if (!query || !base || !need || need > UINT64_MAX - base) {
        result.reason = "invalid_range";
    } else {
        const uint64_t limit = base + need;
        uint64_t cursor = base;
        while (cursor < limit && result.segments < OPTI_ACS_MAP_MAX_SEGMENTS) {
            uint64_t lo = 0u, hi = 0u;
            uint32_t prot = 0u;
            result.last_rc = query(ctx, cursor, &lo, &hi, &prot);
            result.last_prot = prot;
            if (result.last_rc != 0) { result.reason = "query_failed_or_unmapped"; break; }
            if (lo > cursor || hi <= cursor) { result.reason = "gap_or_invalid_bounds"; break; }
            if (!(prot & 1u)) { result.reason = "unreadable"; break; }
            if (result.segments == 0u) result.first_span = hi - cursor;
            ++result.segments;
            cursor = hi < limit ? hi : limit;
            result.covered = cursor - base;
        }
        if (result.covered != need && !result.reason) result.reason = "segment_limit";
    }
    if (out) *out = result;
    return !result.reason && result.covered == need;
}

#endif
