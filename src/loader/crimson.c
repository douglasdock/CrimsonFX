/* SPDX-License-Identifier: GPL-3.0-or-later
 * CRIMSON-01: ver crimson.h. So o laco principal mexe em g; a pagina le a copia publicada e deixa um pedido. */
#include "loader/crimson.h"
#include "loader/crimson_patch.h"
#include "loader/cfx_map.h"

#define HINT_EQ   0x41f00000u   /* Equilibrado e Qualidade */
#define HINT_PERF 0x41a00000u   /* Desempenho */
#define TICKS_OK  10            /* 5 s a cada 500 ms */
#define MENU_MS   180000u
enum { NOTE_NONE, NOTE_CLEANED, NOTE_TIMEOUT, NOTE_FAILED, NOTE_OFF };

static struct {
    int state, target, gate, pid, note, okn, okp, okq, bad, plan, told;   /* plan: escolhida antes da hora, entra no Equilibrado */
    uint64_t next, settle, deadline, base;
    const struct game *game;
    struct view v;
} g;
static volatile int g_want = -1, p_locked, p_plan;
static volatile int p_k4;     /* 4K faz diferenca so na 01.000.568; na 828 o Desempenho ja sai assim */
static volatile int p_state, p_target, p_gate, p_pid, p_note;
static volatile int p_left;   /* segundos que faltam para trocar no menu */
static volatile uint32_t p_w, p_h, p_ow, p_oh;
static const OptiCrimsonOps *g_ops;

static int rd(uint64_t va, void *d, size_t n) { return g_ops->rd(g.pid, va, d, n); }
static int wr(uint64_t va, const uint8_t f[8], const uint8_t t[8]) { return g_ops->wr(g.pid, va, f, t); }
static int alive(void) { return g_ops->alive(g.pid); }
static void lg(const char *l) { g_ops->log(l); }

static void publish(void) {
#define PUB(d, s) __atomic_store_n(&d, s, __ATOMIC_RELEASE)
    PUB(p_k4, g.game == &GAME[0]);
    PUB(p_state, g.state); PUB(p_target, g.target); PUB(p_gate, g.gate); PUB(p_pid, g.pid); PUB(p_note, g.note); PUB(p_plan, g.plan);
    PUB(p_w, g.v.w); PUB(p_h, g.v.h); PUB(p_ow, g.v.ow); PUB(p_oh, g.v.oh);
#undef PUB
}
static volatile int p_motion;
void opti_crimson_set_motion(int on) { __atomic_store_n(&p_motion, on, __ATOMIC_RELEASE); }
static int motion_on(void) { return __atomic_load_n(&p_motion, __ATOMIC_ACQUIRE); }
static void go(int state) {
    static const char *const name[] = {"no game", "loading", "wrong version", "needs Balanced", "ready",
                                       "waiting for the menu", "confirmed", "left Performance", "original Performance", "error", "original Quality"};
    if (state != g.state) {
        char l[160];
        snprintf(l, sizeof l, "%s -> %s (render=%ux%u output=%ux%u scale=%u hint=%x)", name[g.state], name[state],
                 g.v.w, g.v.h, g.v.ow, g.v.oh, g.v.mode, g.v.hint);
        lg(l);
    }
    g.state = state;
    g.gate = state == CR_ON || state == CR_PERF || state == CR_READY || state == CR_QUAL;
    g.okn = g.okp = g.okq = g.bad = 0;
}
static int is_eq(const struct view *v) { return v->mode == 3 && v->ow == 3840 && v->oh == 2160 && v->w == 2272 && v->h == 1280 && v->hint == HINT_EQ; }
/* saida do Desempenho original: 1080p, ou 4K a partir de 1080p (visto no PS5 na 01.000.828, com o codigo original) */
static int perf_out(const struct view *v) { return (v->ow == 1920 && v->oh == 1080) || (v->ow == 3840 && v->oh == 2160); }
static int is_perf(const struct view *v) { return v->hint == HINT_PERF && perf_out(v) && v->w >= 640 && v->w <= 1920 && v->h >= 360 && v->h <= 1088; }
/* o outro modo original em 4K com o alvo de 30: Qualidade */
static int is_qual(const struct view *v) { return v->hint == HINT_EQ && !is_eq(v) && v->ow == 3840 && v->oh == 2160 && v->w >= 1920 && v->w <= 3840 && v->h >= 1080 && v->h <= 2160; }
static int size_ok(const struct view *v, int k) {
    return k == UHD ? v->ow == 3840 && v->oh == 2160 && v->w == 1920 && v->h >= 1080 && v->h <= 1088 && v->mode == 4
         : k == QHD ? v->ow == 2560 && v->oh == 1440 && v->w >= 1696 && v->w <= 1712 && v->h >= 952 && v->h <= 968 && v->mode == 2 : 0;
}
static void off(const struct io *o, int note) {   /* volta ao codigo original */
    if (put_all(o, ORIG)) { go(CR_ERROR); g_ops->say("could not restore the game. Close it and restart the PS5."); return; }
    g.target = ORIG;
    if (note != NOTE_CLEANED) g.plan = ORIG;
    g.note = note;
    go(CR_NEED_EQ);
    if (note == NOTE_OFF) g_ops->say("turned off. Now switch the graphics mode in the game menu to go back to normal.");
}
/* chegou a um modo original: confirma se a pessoa tinha desligado; senao, convida a escolher so uma vez por abertura */
static void back(const OptiCrimsonOps *ops, int invite) {
    if (g.note == NOTE_OFF) ops->say("the game is back to normal.");
    else if (invite && !g.told && g.plan == ORIG) ops->say("BALANCED confirmed. Generators unlocked.");
    if (invite || g.note == NOTE_OFF) g.told = 1;
    g.note = NOTE_NONE;
}
static void choose(const struct io *o, int to, uint64_t now) {
    const int first = g.target == ORIG;
    const int r = apply(o, to);
    g.plan = ORIG;                                /* falhou: nao tenta de novo sozinho */
    if (r == GONE) return;                        /* o proximo tick ve o jogo fechado */
    if (r == BROKEN) { go(CR_ERROR); g_ops->say("stopped halfway. Close the game and restart the PS5."); return; }
    if (r == WAITING) { g.target = ORIG; g.note = NOTE_FAILED; go(CR_NEED_EQ); g_ops->say("the change failed and was undone."); return; }
    g.target = to;
    g.plan = ORIG;
    g.note = NOTE_NONE;
    g.deadline = now + MENU_MS;
    go(CR_MENU);
    g_ops->say(first ? "ready. In the game menu, switch to PERFORMANCE." :
                       "ready. In the game menu, go to BALANCED, then back to PERFORMANCE.");
}

int opti_crimson_tick(const OptiCrimsonOps *ops, int attached, uint64_t now) {
    const struct io o = {rd, wr, alive, lg, g.base, g.game};
    const int had_gate = g.gate;
    g_ops = ops;
    if (!ops || now < g.next) return 0;
    g.next = now + 500u;
    if (g.pid && !ops->alive(g.pid)) {
        go(CR_NO_GAME);
        cfx_map_closed();
        memset(&g, 0, sizeof g);
        g.next = now + 500u;
        __atomic_store_n(&g_want, -1, __ATOMIC_RELEASE);
        publish();
        ops->say("game closed. Waiting for the game... You can turn CrimsonFX off now.");
        return had_gate;
    }
    if (!g.pid) {
        g.pid = ops->find();
        if (!g.pid) { publish(); return 0; }
        g.settle = now + 5000u;
        go(CR_LOADING);
        ops->say("game found, loading...");
    }
    if (g.state == CR_LOADING && now >= g.settle && !g.base) {
        const int c = ops->check(g.pid, &g.base);
        if (c == 0) { g.base = 0; go(CR_WRONG); ops->say("this game version is not supported. Nothing was changed."); }
        if (c < 1 || c > NGAME) g.base = 0;
        else {
            char l[64];
            g.game = &GAME[c - 1];
            snprintf(l, sizeof l, "game version %s", g.game->ver);
            ops->log(l);
        }
        publish();
        return 0;                                 /* o.base so vale no proximo tick */
    }
    if (g.state == CR_WRONG || g.state == CR_ERROR || !g.base || look(&o, &g.v)) { publish(); return had_gate && !g.gate; }

    if (g.state != CR_LOADING) {
        const char *const s = cfx_map_tick(&o, g.gate && motion_on(), now);
        if (s) ops->say(s);
    }
    int want = __atomic_exchange_n(&g_want, -1, __ATOMIC_ACQ_REL);
    if (g.state == CR_LOADING || g.state == CR_NEED_EQ || g.state == CR_READY || ((g.state == CR_PERF || g.state == CR_QUAL) && !attached)) {
        if (want >= 0) { g.plan = want; g.note = NOTE_NONE; }
        want = -1;
    }
    if (want >= 0 && attached) want = -1;         /* o gerador ainda segura as imagens do jogo */
    switch (g.state) {
    case CR_LOADING: {
        const int k = which(&o);
        const int up = g.v.w && g.v.h && g.v.ow && g.v.oh;
        g.okn = up ? g.okn + 1 : 0;
        if (k < 0) go(CR_WRONG);
        else if (k == ORIG && up) go(CR_NEED_EQ);
        else if (k != ORIG && g.okn >= 2 * TICKS_OK) off(&o, NOTE_CLEANED);   /* sobrou de outra abertura */
        break;
    }
    case CR_NEED_EQ:
        g.okn = is_eq(&g.v) ? g.okn + 1 : 0;
        g.okp = is_perf(&g.v) ? g.okp + 1 : 0;   /* uma escolha guardada nao trava o gerador: ela entra no proximo Equilibrado */
        g.okq = is_qual(&g.v) ? g.okq + 1 : 0;
        if (g.okq >= TICKS_OK && which(&o) == ORIG) { go(CR_QUAL); back(ops, 0); break; }
        if (g.okp >= TICKS_OK && which(&o) == ORIG) { go(CR_PERF); back(ops, 0); break; }
        if (g.okn >= TICKS_OK && which(&o) == ORIG) {
            go(CR_READY);
            back(ops, 1);
        }
        break;
    case CR_PERF:
        g.bad = g.v.w && perf_out(&g.v) && g.v.hint != HINT_EQ ? 0 : g.bad + 1;
        if (g.bad >= 4) go(CR_NEED_EQ);
        break;
    case CR_QUAL:
        g.bad = is_qual(&g.v) ? 0 : g.bad + 1;
        if (g.bad >= 4) go(CR_NEED_EQ);
        break;
    case CR_READY:
        if (!is_eq(&g.v)) {                       /* com o gerador ligado, um instante estranho nao desliga */
            if (!attached || ++g.bad >= 4) go(CR_NEED_EQ);
            break;
        }
        g.bad = 0;
        g.note = NOTE_NONE;
        if (g.plan != ORIG && !attached) choose(&o, g.plan, now);
        break;
    case CR_MENU:
        if (want == ORIG) { off(&o, NOTE_OFF); break; }
        g.okn = size_ok(&g.v, g.target) && g.v.hint == HINT_PERF ? g.okn + 1 : 0;
        if (g.okn >= TICKS_OK) {
            go(CR_ON);
            ops->say(g.target == UHD ? "4K output is on. Generators unlocked." :
                                       "1440p output is on. Generators unlocked.");
        } else if (now >= g.deadline) {
            off(&o, NOTE_TIMEOUT);
            if (g.state != CR_ERROR) ops->say("time ran out, so it was turned off. Switch the graphics mode in the menu.");
        }
        break;
    case CR_ON:
        if (want == ORIG) { off(&o, NOTE_OFF); break; }
        if (want > 0 && want != g.target) { choose(&o, want, now); break; }
        g.bad = size_ok(&g.v, g.target) && g.v.hint != HINT_EQ ? 0 : g.bad + 1;
        if (g.bad >= 4) go(CR_LEFT);
        break;
    case CR_LEFT:
        if (want == ORIG) { off(&o, NOTE_OFF); break; }
        if (want > 0 && want != g.target) { choose(&o, want, now); break; }
        g.okn = size_ok(&g.v, g.target) && g.v.hint == HINT_PERF ? g.okn + 1 : 0;
        if (g.okn >= TICKS_OK) go(CR_ON);
        break;
    default: break;
    }
    __atomic_store_n(&p_left, g.state == CR_MENU && g.deadline > now ? (int)((g.deadline - now) / 1000u) : 0, __ATOMIC_RELEASE);
    publish();
    return had_gate && !g.gate;
}

void opti_crimson_info(OptiCrimsonInfo *x) {
#define GET(s) __atomic_load_n(&s, __ATOMIC_ACQUIRE)
    *x = (OptiCrimsonInfo){GET(p_state), GET(p_target), GET(p_gate), GET(p_pid), GET(p_note), GET(p_w), GET(p_h), GET(p_ow), GET(p_oh)};
#undef GET
}
int opti_crimson_gate(void) { return __atomic_load_n(&p_gate, __ATOMIC_ACQUIRE); }

static int plan_now(void) {   /* o pedido que o laco ainda nao leu vale mais */
    const int w = __atomic_load_n(&g_want, __ATOMIC_ACQUIRE);
    return w >= 0 ? w : __atomic_load_n(&p_plan, __ATOMIC_ACQUIRE);
}
const char *opti_crimson_request(int to, int attached, int fg_on) {
    OptiCrimsonInfo x;
    opti_crimson_info(&x);
    if (to < ORIG || to > QHD) return "Unknown option.";
    if (fg_on) return "Turn frame generation off before changing the resolution.";
    if (attached) return "Turn frame generation off and wait 5 seconds, then change the resolution.";
    if (x.state == CR_ERROR) return "Close the game and restart the PS5.";
    if (x.state == CR_WRONG) return "This game version is not supported.";
    if (to == ORIG) { if (x.target == ORIG && !plan_now()) return "Already off."; }
    else if (x.state == CR_MENU) return "Finish the switch in the game menu first.";
    else if (to == x.target) return "This resolution is already on.";
    __atomic_store_n(&g_want, to, __ATOMIC_RELEASE);
    return NULL;
}
void opti_crimson_set_locked(int l) { __atomic_store_n(&p_locked, l, __ATOMIC_RELEASE); }
void opti_crimson_json(char *dst, size_t cap) {
    static const char *const st[] = {"no_game", "loading", "wrong", "need_eq", "ready", "menu", "on", "left", "perf", "error", "qual"};
    static const char *const tg[] = {"off", "4k", "1440"};
    static const char *const nt[] = {"", "cleaned", "timeout", "failed", "off"};
    OptiCrimsonInfo x;
    opti_crimson_info(&x);
    snprintf(dst, cap, "{\"state\":\"%s\",\"target\":\"%s\",\"gate\":%s,\"note\":\"%s\",\"render\":\"%ux%u\",\"output\":\"%ux%u\",\"locked\":%s,\"left\":%d,\"plan\":\"%s\",\"k4\":%s}",
             st[x.state], tg[x.target], x.gate ? "true" : "false", nt[x.note], x.w, x.h, x.ow, x.oh, __atomic_load_n(&p_locked, __ATOMIC_ACQUIRE) ? "true" : "false", __atomic_load_n(&p_left, __ATOMIC_ACQUIRE), tg[plan_now()], __atomic_load_n(&p_k4, __ATOMIC_ACQUIRE) ? "true" : "false");
}
void opti_crimson_reset_for_test(void) { memset(&g, 0, sizeof g); g_want = -1; p_locked = p_left = 0; cfx_map_closed(); publish(); }
