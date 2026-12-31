/* SPDX-License-Identifier: GPL-3.0-or-later - ver cfx_hw.h */
#include "loader/cfx_hw.h"
#include <stdio.h>
#include <string.h>

#define FAN_BYTE 5            /* temperatura-alvo dentro do registro */
#define FAN_DEFAULT 77        /* valor do proprio console */
#define FAN_MIN 55
#define FAN_MAX 85
#define SOC_HOT 88            /* so com alvo acima do padrao: volta ao Auto depois de 10 s */
#define CPU_HOT 95
static struct {
    uint64_t next_fps, last_ms, words[CFX_WORDS], next_fan;
    int have, word, streak[CFX_WORDS];
    int fan_held, fan_orig, fan_fail, hot;
    uint64_t sum10, n;
    int win10, win_n, low10, cmax, smax;
} h = {.word = -1};
static volatile int p_fps10 = -1, p_cpu, p_soc, p_fan_want, p_fan_now, p_fan_ok = 1, p_fan_hot, p_avg10, p_low10, p_cmax, p_smax, p_new;
static volatile uint32_t p_pw, p_ph;
#define PUT(v, x) __atomic_store_n(&(v), (x), __ATOMIC_RELEASE)
#define GET(v) __atomic_load_n(&(v), __ATOMIC_ACQUIRE)

static void fps_tick(const CfxHwOps *o, uint64_t now) {
    uint64_t w[CFX_WORDS];
    int cpu = 0, soc = 0;
    if (now < h.next_fps) return;
    h.next_fps = now + 1000u;
    if (o->temps(&cpu, &soc)) cpu = soc = 0;
    PUT(p_cpu, cpu > 0 && cpu < 130 ? cpu : 0);
    PUT(p_soc, soc > 0 && soc < 130 ? soc : 0);
    if (__atomic_exchange_n(&p_new, 0, __ATOMIC_ACQ_REL)) {
        h.sum10 = h.n = 0;
        h.win10 = h.win_n = h.low10 = h.cmax = h.smax = 0;
        PUT(p_avg10, 0); PUT(p_low10, 0); PUT(p_cmax, 0); PUT(p_smax, 0);
    }
    if (GET(p_cpu) > h.cmax) PUT(p_cmax, h.cmax = GET(p_cpu));
    if (GET(p_soc) > h.smax) PUT(p_smax, h.smax = GET(p_soc));
    /* alvo mais quente que o padrao do console: se esquentar demais, ou sem leitura de temperatura, volta ao Auto */
    if (GET(p_fan_want) > FAN_DEFAULT && (GET(p_soc) >= SOC_HOT || GET(p_cpu) >= CPU_HOT || !GET(p_soc))) {
        if (++h.hot >= 10) {
            PUT(p_fan_want, 0);
            PUT(p_fan_hot, 1);
            h.hot = 0;
            o->say("too hot, so the fan is back on Auto.");
        }
    } else h.hot = 0;
    if (o->flips(w)) { h.have = 0; PUT(p_fps10, -1); return; }
    const uint64_t dt = now - h.last_ms;
    if (h.have && dt >= 500u && dt <= 3000u) {
        int out = -1;
        for (int i = 0; i < CFX_WORDS; i++) {
            const uint64_t d = w[i] - h.words[i];
            const int ok = w[i] >= h.words[i] && d < 1000u && d * 1000u >= 10u * dt && d * 1000u <= 130u * dt;
            h.streak[i] = ok ? h.streak[i] + 1 : 0;
            /* o campo 1 e o normal; outro so depois de 5 s seguidos parecendo um contador de quadros */
            if (h.word < 0 && ok && (i == 1 || (h.streak[i] >= 5 && !h.streak[1]))) h.word = i;
        }
        if (h.word >= 0 && w[h.word] >= h.words[h.word]) {
            const uint64_t d = w[h.word] - h.words[h.word];
            if (d < 1000u) out = (int)((d * 10000u + dt / 2u) / dt);
        }
        PUT(p_fps10, out);
        if (out > 50) {                                     /* sem carregamento nem tela parada */
            h.sum10 += (uint64_t)out; h.n++;
            PUT(p_avg10, (int)(h.sum10 / h.n));
            h.win10 += out;
            if (++h.win_n == 5) {                           /* minimo: pior media de 5 s */
                const int a = h.win10 / 5;
                if (!h.low10 || a < h.low10) PUT(p_low10, h.low10 = a);
                h.win10 = h.win_n = 0;
            }
        } else h.win10 = h.win_n = 0;
    }
    memcpy(h.words, w, sizeof w);
    h.have = 1;
    h.last_ms = now;
}
/* le o registro, troca so a temperatura, grava e confere */
static int fan_write(const CfxHwOps *o, int c) {
    uint8_t r[CFX_FAN_BYTES], v[CFX_FAN_BYTES];
    if (o->fan_get(r)) return -1;
    if (r[FAN_BYTE] < 30 || r[FAN_BYTE] > 100) return -1;   /* registro diferente do conhecido: nao grava */
    if (!h.fan_held) h.fan_orig = r[FAN_BYTE] >= 71 && r[FAN_BYTE] <= 91 ? r[FAN_BYTE] : FAN_DEFAULT;
    if (r[FAN_BYTE] == c) return 0;
    r[FAN_BYTE] = (uint8_t)c;
    if (o->fan_set(r) || o->fan_get(v)) return -1;
    return v[FAN_BYTE] == c ? 0 : -1;
}
static void fan_tick(const CfxHwOps *o, uint64_t now) {
    const int want = GET(p_fan_want);
    char l[96];
    if (now < h.next_fan && want == h.fan_held) return;
    if (!want && !h.fan_held) return;                       /* Auto: nada e escrito */
    h.next_fan = now + 2000u;                               /* o console repoe o valor dele: conferir a cada 2 s */
    if (want) {
        const int first = !h.fan_held, bad = fan_write(o, want);
        if (!bad) {
            if (h.fan_held != want) { snprintf(l, sizeof l, "fan: %d C (console: %d C)", want, h.fan_orig); o->log(l); }
            h.fan_held = want;
            h.fan_fail = 0;
        } else if (++h.fan_fail >= 3) {                     /* desiste e volta ao console */
            o->log("fan: this console refused the change, back to Auto");
            PUT(p_fan_ok, 0);
            PUT(p_fan_want, 0);
            if (first) h.fan_held = 0;
        }
    } else if (!fan_write(o, h.fan_orig)) {
        h.fan_held = h.fan_fail = 0;
        o->log("fan: back to the console's own setting");
    } else if (++h.fan_fail >= 6) {
        h.fan_held = h.fan_fail = 0;
        o->log("fan: could not restore; the console restores it on restart");
    }
    PUT(p_fan_now, h.fan_held);
}
void cfx_hw_tick(const CfxHwOps *o, uint64_t now) { if (o) { fps_tick(o, now); fan_tick(o, now); } }
void cfx_hw_shutdown(const CfxHwOps *o) {
    PUT(p_fan_want, 0);
    for (int i = 0; o && i < 3 && h.fan_held; i++)
        if (!fan_write(o, h.fan_orig)) { h.fan_held = 0; o->log("fan: back to the console's own setting"); }
    PUT(p_fan_now, h.fan_held);
}
int cfx_fan_request(int c) {
    if (c != 0 && (c < FAN_MIN || c > FAN_MAX)) return -1;
    if (c > FAN_DEFAULT && !GET(p_soc)) return -1;          /* sem sensor, nada acima do padrao */
    PUT(p_fan_hot, 0);
    PUT(p_fan_ok, 1);
    PUT(p_fan_want, c);
    return 0;
}
void cfx_hw_new_session(void) { PUT(p_new, 1); }
void cfx_hw_set_pack(uint32_t w, uint32_t hh) { PUT(p_pw, w); PUT(p_ph, hh); }
void cfx_hw_json(char *d, size_t n) {
    const int f = GET(p_fps10);
    char fps[16] = "null";
    if (f >= 0) snprintf(fps, sizeof fps, "%d.%d", f / 10, f % 10);
    snprintf(d, n, "{\"fps\":%s,\"cpu\":%d,\"soc\":%d,\"fan\":%d,\"fan_now\":%d,\"fan_ok\":%s,\"fan_hot\":%s,\"pack\":\"%ux%u\",\"avg\":%d.%d,\"low\":%d.%d,\"cpu_max\":%d,\"soc_max\":%d,\"lang\":\"%s\",\"lang_raw\":%d}",
             fps, GET(p_cpu), GET(p_soc), GET(p_fan_want), GET(p_fan_now), GET(p_fan_ok) ? "true" : "false", GET(p_fan_hot) ? "true" : "false", GET(p_pw), GET(p_ph),
             GET(p_avg10) / 10, GET(p_avg10) % 10, GET(p_low10) / 10, GET(p_low10) % 10, GET(p_cmax), GET(p_smax), !cfx_lang_known() ? "" : cfx_lang_pt() ? "pt" : "en", cfx_lang_raw());
}
void cfx_hw_osd(char *d, size_t n, int items, float real, float gen, uint32_t out_h) {
    const int r = real > 0.f && real < 400.f ? (int)(real + .5f) : 0, x = gen > 0.f && gen < 400.f ? (int)(gen + .5f) : 0;
    const int tv = GET(p_fps10) >= 0 ? (GET(p_fps10) + 5) / 10 : r + x;
    char a[24] = "", b[28] = "", c[12] = "";
    if (items & 1) snprintf(a, sizeof a, x ? "%3d FPS (%d+%d)" : "%3d FPS", tv, r, x);
    if (items & 2) snprintf(b, sizeof b, "%sCPU %d\x7f SoC %d\x7f", *a ? "  " : "", GET(p_cpu), GET(p_soc));
    if ((items & 4) && out_h) snprintf(c, sizeof c, "%s%up", *a || *b ? "  " : "", out_h % 10000u);
    snprintf(d, n, "%s%s%s", a, b, c);
}
void cfx_hw_reset_for_test(void) {
    memset(&h, 0, sizeof h);
    h.word = -1;
    p_fps10 = -1; p_cpu = p_soc = p_fan_want = p_fan_now = 0; p_fan_ok = 1; p_pw = p_ph = 0; p_fan_hot = p_avg10 = p_low10 = p_cmax = p_smax = p_new = 0;
}
