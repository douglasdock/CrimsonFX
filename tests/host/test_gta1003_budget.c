/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "loader/gta1003_budget.h"
#include "opti_config.h"

#define BASE UINT64_C(0x400000)
typedef struct Mock {
    uint64_t site[OPTI_GTA1003_SITES], heap;
    int writes, fail_at, fail_from, no_copy, heap_fail;
} Mock;
static uint64_t *slot(Mock *m, uint64_t va) {
    if (va == BASE + OPTI_GTA1003_HEAP_RVA) return &m->heap;
    for (unsigned i = 0; i < OPTI_GTA1003_SITES; ++i)
        if (va == BASE + opti_gta1003_site(i)) return &m->site[i];
    assert(!"unexpected address");
    return NULL;
}
static int rd(void *c, uint64_t va, void *d, size_t n) {
    Mock *m = c;
    uint64_t *s = slot(m, va);
    assert(n == 8);
    if (m->heap_fail && s == &m->heap) return -1;
    if (!m->no_copy) memcpy(d, s, n);
    return 0;
}
static int wr(void *c, uint64_t va, const void *d, size_t n) {
    Mock *m = c;
    uint64_t *s = slot(m, va);
    assert(n == 8 && s != &m->heap);
    ++m->writes;
    if (m->writes == m->fail_at || (m->fail_from && m->writes >= m->fail_from)) return -1;
    memcpy(s, d, n);
    return 0;
}
static Mock stock(void) {
    Mock m;
    memset(&m, 0, sizeof(m));
    for (unsigned i = 0; i < OPTI_GTA1003_SITES; ++i) m.site[i] = OPTI_GTA1003_POOL;
    return m;
}
static int all(const Mock *m, uint64_t v) {
    for (unsigned i = 0; i < OPTI_GTA1003_SITES; ++i) if (m->site[i] != v) return 0;
    return 1;
}
int main(void) {
    const uint64_t cut = OPTI_GTA1003_POOL - OPTI_GTA1003_CUT_BYTES;
    unsigned n = 0;
    assert(cut == UINT64_C(0x165c00000));
    assert(opti_gta1003_scope("PPSA16755", "01.003.001", OPTI_CONSOLE_BASE));
    assert(!opti_gta1003_scope("PPSA16755", "01.003.001", OPTI_CONSOLE_PRO));
    assert(!opti_gta1003_scope("PPSA16755", "01.003.001", OPTI_CONSOLE_UNKNOWN));
    assert(!opti_gta1003_scope("PPSA16755", "01.002.001", OPTI_CONSOLE_BASE));
    assert(!opti_gta1003_scope("PPSA16755", "", OPTI_CONSOLE_BASE));
    assert(!opti_gta1003_scope("PPSA16755", NULL, OPTI_CONSOLE_BASE));
    assert(!opti_gta1003_scope("PPSA38500", "01.003.001", OPTI_CONSOLE_BASE));
    Mock m = stock();
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_APPLIED && n == 10 && all(&m, cut));
    m.writes = 0; m.heap = 5; /* reload with the game already cut */
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_APPLIED && !m.writes);
    for (unsigned i = 0; i < OPTI_GTA1003_SITES; ++i) { /* any mismatch: no write at all */
        m = stock(); m.site[i] ^= 1;
        assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_NOT_READY && n == 9 && !m.writes);
    }
    m = stock(); m.site[3] = cut; /* mixed state is never extended */
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_NOT_READY && !m.writes);
    m = stock(); m.heap = 0x3550;
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_TOO_LATE && !m.writes);
    m = stock(); m.heap_fail = 1;
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_NOT_READY && !m.writes);
    m = stock(); m.no_copy = 1; /* execute-only page */
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_NOT_READY && n == 0 && !m.writes);
    for (int f = 1; f <= 10; ++f) {
        m = stock(); m.fail_at = f;
        assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_RESTORED && all(&m, OPTI_GTA1003_POOL));
    }
    m = stock(); m.fail_from = 5;
    assert(opti_gta1003_apply(BASE, rd, wr, &m, &n) == OPTI_GTA1003_UNCERTAIN);
    puts("[PASS] GTA VI 01.003.001 budget: scope, all-or-nothing, late start, execute-only, rollback");
    return 0;
}
