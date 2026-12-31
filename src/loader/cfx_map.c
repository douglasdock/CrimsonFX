/* SPDX-License-Identifier: GPL-3.0-or-later - ver cfx_map.h. So o laco principal mexe em m. */
#include <stdio.h>
#include "loader/cfx_map.h"
#include "loader/crimson_patch.h"
#include "loader/cfx_tap.h"
#include "gpu/cfx_motion.h"

_Static_assert(TAP_DATA == CFX_TAP_DATA && sizeof(CfxTap) <= 0x100, "area do MOTION");
#define MAGIC_AT (TAP_DATA + (uint32_t)__builtin_offsetof(CfxTap, magic))
enum { M_NEW, M_OFF, M_ON, M_REFUSED, M_BAD };   /* REFUSED: o codigo nao e o esperado, nada foi mudado. BAD: nao voltou ao original */
static struct { int st; uint64_t next; uint32_t calls, copies, refused; } m;
static volatile int p_ok;

static int call_is(const struct io *o, const uint8_t v[8]) {
    uint8_t c[8];
    return o->rd(o->base + TAP_CALL, c, 8) == 0 && !memcmp(c, v, 8);
}
static int unhook(const struct io *o) {
    if (call_is(o, tap_was)) return 0;
    if (!call_is(o, tap_now)) return -1;
    o->log("motion: restoring the call");
    return o->wr(o->base + TAP_CALL, tap_now, tap_was);
}
/* o espaco no fim do codigo e o do fim dos dados tem de estar vazios (ou ser os nossos, de antes) */
static int hook(const struct io *o) {
    static const uint8_t zero[8];
    const uint64_t magic = CFX_TAP_MAGIC;
    uint8_t c[TAP_LEN], z[0x100], w[8];
    memcpy(w, &magic, 8);
    if (!call_is(o, tap_was) || o->rd(o->base + TAP_CAVE, c, TAP_LEN) || o->rd(o->base + TAP_DATA, z, sizeof z)) return -1;
    if (memcmp(z + __builtin_offsetof(CfxTap, magic), w, 8)) {
        for (size_t i = 0; i < sizeof z; i++) if (z[i]) return -1;
        for (uint32_t i = 0; i < TAP_LEN; i += 8)      /* vazio, ou um comeco nosso que falhou no meio */
            if (memcmp(c + i, zero, 8) && memcmp(c + i, tap_code + i, 8)) return -1;
        o->log("motion: writing the copy routine");
        for (uint32_t i = 0; i < TAP_LEN; i += 8)
            if (memcmp(c + i, tap_code + i, 8) && o->wr(o->base + TAP_CAVE + i, zero, tap_code + i)) return -1;
        if (o->rd(o->base + TAP_CAVE, c, TAP_LEN)) return -1;
        if (memcmp(c, tap_code, TAP_LEN) || o->wr(o->base + MAGIC_AT, zero, w)) return -1;
    } else if (memcmp(c, tap_code, TAP_LEN)) return -1;
    o->log("motion: redirecting the call");
    return o->wr(o->base + TAP_CALL, tap_was, tap_now);
}
void cfx_map_closed(void) {
    memset(&m, 0, sizeof m);
    __atomic_store_n(&p_ok, 0, __ATOMIC_RELEASE);
}
int cfx_map_ok(void) { return __atomic_load_n(&p_ok, __ATOMIC_ACQUIRE); }
const char *cfx_map_tick(const struct io *o, int want, uint64_t now) {
    static const char bad[] = "MOTION: could not restore the game. Close it and restart the PS5.";
    if (strcmp(o->g->ver, "01.000.828")) return NULL;
    if (m.st == M_NEW) {                               /* pode ter sobrado ligado de outra abertura da ferramenta */
        m.st = unhook(o) ? M_REFUSED : M_OFF;
        __atomic_store_n(&p_ok, m.st == M_OFF, __ATOMIC_RELEASE);
    }
    if (m.st == M_OFF && want) {
        if (hook(o) == 0) { m.st = M_ON; m.next = now + 5000u; return NULL; }
        m.st = unhook(o) ? M_BAD : M_REFUSED;
        __atomic_store_n(&p_ok, 0, __ATOMIC_RELEASE);
        return m.st == M_BAD ? (o->alive() ? bad : NULL) : "MOTION: this game does not match, nothing was changed. Use another generator.";
    }
    if (m.st != M_ON) return NULL;
    if (!want) {
        m.st = unhook(o) ? M_BAD : M_OFF;
        if (m.st == M_BAD) __atomic_store_n(&p_ok, 0, __ATOMIC_RELEASE);
        return m.st == M_BAD ? (o->alive() ? bad : NULL) : NULL;
    }
    if (now >= m.next) {
        CfxTap t;
        m.next = now + 10000u;
        if (o->rd(o->base + TAP_DATA, &t, sizeof t) == 0) {
            char l[160];
            snprintf(l, sizeof l, "motion: enabled=%u calls=+%u copies=+%u refused=+%u why=%u", t.en, t.calls - m.calls, t.copies - m.copies, t.refused - m.refused, t.why);
            m.calls = t.calls; m.copies = t.copies; m.refused = t.refused;
            o->log(l);
        }
    }
    return NULL;
}
