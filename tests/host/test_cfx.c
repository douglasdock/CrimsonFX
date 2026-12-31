/* SPDX-License-Identifier: GPL-3.0-or-later - CrimsonFX: FPS, ventoinha, pastas e trava com o Prism5. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "loader/cfx_hw.h"
#include "loader/loader_internal.h"
#include "webui/cfx_files.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FALHOU linha %d: %s\n", __LINE__, #x); exit(1); } } while (0)
static int said, soc = 64;
static uint64_t W[CFX_WORDS], now;
static int dce_bad, fan_bad, fan_sets, revert;
static uint8_t fan[CFX_FAN_BYTES];
static int o_flips(uint64_t w[CFX_WORDS]) { if (dce_bad) return -1; memcpy(w, W, sizeof W); return 0; }
static int o_temps(int *c, int *s) { *c = 71; *s = soc; return 0; }
static int o_get(uint8_t r[CFX_FAN_BYTES]) { if (fan_bad == 1) return -1; memcpy(r, fan, sizeof fan); return 0; }
static int o_set(const uint8_t r[CFX_FAN_BYTES]) {
    for (int i = 0; i < CFX_FAN_BYTES; i++) CHECK(i == 5 || r[i] == fan[i]);   /* so a temperatura muda */
    CHECK(r[5] >= 55 && r[5] <= 91);
    fan_sets++; if (fan_bad == 2) return 0; memcpy(fan, r, sizeof fan); return 0;
}
static void o_log(const char *m) { (void)m; }
static void o_say(const char *m) { (void)m; said++; }
static const CfxHwOps O = {o_flips, o_temps, o_get, o_set, o_log, o_say};
static char J[512];
static const char *json(void) { cfx_hw_json(J, sizeof J); return J; }
static void run(int ms, int word, int fps) {
    static int acc;
    for (int i = 0; i < ms; i += 50) { now += 50; acc += fps * 50; W[word] += (uint64_t)(acc / 1000); acc %= 1000; W[7] += 50000; W[9] = now * 1000;
        if (revert && i % 1000 == 0) fan[5] = 77;
        cfx_hw_tick(&O, now); }
}
static void put(const char *p, const char *t) { FILE *f = fopen(p, "wb"); CHECK(f); fputs(t, f); fclose(f); }
static int has(const char *p, const char *t) { char b[64] = {0}; FILE *f = fopen(p, "rb"); if (!f) return 0; b[fread(b, 1, 63, f)] = 0; fclose(f); return !strcmp(b, t); }
static void fresh(void) { cfx_hw_reset_for_test(); memset(W, 0, sizeof W); for (int i = 0; i < CFX_FAN_BYTES; i++) fan[i] = (uint8_t)(i * 3 + 1); fan[5] = 77; fan_sets = fan_bad = dce_bad = revert = 0; }

int main(void) {
    fresh(); CHECK(strstr(json(), "\"fps\":null"));
    run(5000, 1, 45); CHECK(strstr(json(), "\"fps\":45.") || strstr(json(), "\"fps\":44.9")); CHECK(strstr(J, "\"cpu\":71,\"soc\":64,\"fan\":0"));
    run(3000, 1, 0); CHECK(strstr(json(), "\"fps\":0.0"));                    /* tela parada, nao troca de campo */
    run(3000, 1, 60); CHECK(strstr(json(), "\"fps\":60.") || strstr(J, "\"fps\":59.9"));
    dce_bad = 1; run(2000, 1, 60); CHECK(strstr(json(), "\"fps\":null"));
    fresh(); run(12000, 4, 57); CHECK(strstr(json(), "\"fps\":57.") || strstr(J, "\"fps\":56.9"));   /* contador em outro campo */
    fresh(); run(12000, 1, 0); CHECK(!strstr(json(), "\"fps\":1"));
    /* ventoinha */
    fresh(); run(20000, 1, 60); CHECK(!fan_sets);                              /* Auto nunca escreve */
    CHECK(cfx_fan_request(86) && cfx_fan_request(54) && cfx_fan_request(-1));
    CHECK(!cfx_fan_request(65)); run(100, 1, 60); CHECK(fan[5] == 65 && fan_sets == 1 && strstr(json(), "\"fan\":65,\"fan_now\":65,\"fan_ok\":true"));
    run(10000, 1, 60); CHECK(fan_sets == 1);                                   /* sem regravar a toa */
    revert = 1; run(10000, 1, 60); revert = 0; run(4000, 1, 60); CHECK(fan[5] == 65 && fan_sets > 2);   /* o console repos: grava de novo */
    CHECK(!cfx_fan_request(55)); run(100, 1, 60); CHECK(fan[5] == 55);
    CHECK(!cfx_fan_request(0)); run(100, 1, 60); CHECK(fan[5] == 77 && strstr(json(), "\"fan\":0,\"fan_now\":0"));
    CHECK(!cfx_fan_request(60)); run(100, 1, 60); cfx_hw_shutdown(&O); CHECK(fan[5] == 77);
    /* acima do padrao: protecao */
    fresh(); CHECK(cfx_fan_request(80)); run(3000, 1, 60); CHECK(!cfx_fan_request(82)); run(30000, 1, 60); CHECK(fan[5] == 82 && !said);
    soc = 88; run(5000, 1, 60); soc = 80; run(3000, 1, 60); soc = 88; run(7000, 1, 60); CHECK(fan[5] == 82 && !said);
    run(6000, 1, 60); CHECK(fan[5] == 77 && said == 1 && strstr(json(), "\"fan\":0,\"fan_now\":0,\"fan_ok\":true,\"fan_hot\":true"));
    CHECK(!cfx_fan_request(70)); run(30000, 1, 60); CHECK(fan[5] == 70 && said == 1 && strstr(json(), "\"fan_hot\":false"));
    soc = 64; run(2000, 1, 60); CHECK(!cfx_fan_request(84)); run(1000, 1, 60); soc = 0; run(13000, 1, 60); CHECK(fan[5] == 77 && said == 2); soc = 64;
    /* sessao */
    fresh(); run(20000, 1, 60); run(20000, 1, 40); CHECK(strstr(json(), "\"low\":40.") || strstr(J, "\"low\":39.")); CHECK(strstr(J, "\"avg\":50.") || strstr(J, "\"avg\":49.")); CHECK(strstr(J, "\"cpu_max\":71,\"soc_max\":64"));
    cfx_hw_new_session(); run(1500, 1, 40); CHECK(strstr(json(), "\"low\":0.0"));
    fresh(); fan_bad = 1; CHECK(!cfx_fan_request(60)); run(10000, 1, 60); CHECK(!fan_sets && strstr(json(), "\"fan\":0,\"fan_now\":0,\"fan_ok\":false"));
    fresh(); fan_bad = 2; CHECK(!cfx_fan_request(60)); run(20000, 1, 60); CHECK(fan_sets <= 3 && strstr(json(), "\"fan_ok\":false"));
    fresh(); fan[5] = 0; CHECK(!cfx_fan_request(60)); run(10000, 1, 60); CHECK(!fan_sets);   /* registro estranho */
    cfx_hw_shutdown(NULL);
    /* idioma: toda mensagem falada tem traducao, com os mesmos % */
    for (int i = 0; cfx_text[i][0]; i++) {
        const char *x = cfx_text[i][0], *y = cfx_text[i][1];
        while ((x = strchr(x, '%')) != NULL) { y = strchr(y, '%'); CHECK(y && x[1] == y[1]); x++; y++; }
        CHECK(!strchr(y, '%'));
        CHECK(cfx_tr_to(1, cfx_text[i][0]) == cfx_text[i][1] && cfx_tr_to(0, cfx_text[i][0]) == cfx_text[i][0]);
    }
    { char d2[] = "/tmp/cflXXXXXX", f[64]; CHECK(mkdtemp(d2)); snprintf(f, sizeof f, "%s/lang.txt", d2);
      cfx_lang_load(f); CHECK(!cfx_lang_known() && !cfx_lang_pt()); cfx_lang_set(1); CHECK(cfx_lang_pt() && has(f, "pt\n") && strstr(json(), "\"lang\":\"pt\"")); cfx_lang_set(0); CHECK(!cfx_lang_pt() && has(f, "en\n")); put(f, "pt\n"); cfx_lang_load(f); CHECK(cfx_lang_pt()); cfx_lang_set(0); }
    CHECK(!strcmp(cfx_tr("sem traducao"), "sem traducao"));
    static char src[400000];
    const char *files[] = {"src/loader/crimson.c", "src/loader/cfx_hw.c"};
    for (int f = 0; f < 2; f++) {
        FILE *in = fopen(files[f], "rb"); CHECK(in); src[fread(src, 1, sizeof src - 1, in)] = 0; fclose(in);
        for (char *p = src; (p = strstr(p, "say(")) != NULL; p++) {
            char *q = strchr(p, '"'), *e; if (!q || q - p > 80 || strchr(p, ';') < q) continue;
            CHECK((e = strchr(q + 1, '"'))); *e = 0; CHECK(cfx_tr_to(1, q + 1) != q + 1); *e = '"';
        }
    }
    /* pastas */
    char d[] = "/tmp/cfxXXXXXX", a[256], b[256], t[16];
    CHECK(mkdtemp(d));
    snprintf(a, sizeof a, "%s/r.json", d);
    for (int i = 0; i < 9; i++) { cfx_keep5(d, "r", "json"); snprintf(t, sizeof t, "%d", i); put(a, t); }
    CHECK(has(a, "8"));
    for (int i = 1; i <= 5; i++) { snprintf(b, sizeof b, "%s/r.%d.json", d, i); snprintf(t, sizeof t, "%d", 8 - i); CHECK(i == 5 ? access(b, F_OK) != 0 : has(b, t)); }
    cfx_pack_readme(d); snprintf(a, sizeof a, "%s/README.txt", d); CHECK(access(a, F_OK) == 0);
    put(a, "meu"); cfx_pack_readme(d); CHECK(has(a, "meu"));
    CHECK(cfx_name_ok("lsfg4 (1).ngp") && cfx_name_ok("a_1440p-50.ngp") && !cfx_name_ok("../a.ngp") && !cfx_name_ok("a\"b.ngp") && !cfx_name_ok(".ngp") && !cfx_name_ok("a.txt") && !cfx_name_ok("a/b.ngp"));
    CHECK(!cfx_pack_put(d, 0, "abc", 3, 0) && !cfx_pack_put(d, 3, "de", 2, 1)); snprintf(a, sizeof a, "%s/incoming.ngp", d); CHECK(has(a, "abcde"));
    CHECK(cfx_pack_put(d, 5, "x", 1, 1) == -1 && !cfx_pack_put(d, 0, "abc", 3, 0) && cfx_pack_put(d, 4, "x", 1, 1) == -1 && cfx_pack_put(d, 0, "x", 700000, 1) == -1);
    CHECK(has(a, "abcde")); (void)remove(a);
    snprintf(b, sizeof b, "%s/dst", d); put(a, "novo"); CHECK(!cfx_copy_file(a, b) && has(b, "novo") && cfx_copy_file("/nao/existe", b) == -1 && has(b, "novo")); (void)remove(a);
    /* Prism5 */
    snprintf(a, sizeof a, "%s/prism5.pid", d);
    CHECK(!cfx_find_prism5(d, 0));
    snprintf(b, sizeof b, "%d %lld", (int)getppid(), (long long)opti_handoff_proc_start_us(getppid())); put(a, b); CHECK(cfx_find_prism5(d, 0) == getppid());
    cfx_guard_prism5(d, 0); CHECK(access(a, F_OK) == 0);                      /* arquivo de outro nao e apagado */
    put(a, "999999 5"); CHECK(!cfx_find_prism5(d, 0));                         /* sobrou de um KP */
    cfx_guard_prism5(d, 1); snprintf(b, sizeof b, "%d %lld\n", (int)getpid(), (long long)opti_handoff_proc_start_us(getpid())); CHECK(has(a, b));
    cfx_guard_prism5(d, 0); CHECK(access(a, F_OK) != 0);
    cfx_guard_prism5("/nao/existe", 1); CHECK(access("/nao", F_OK) != 0);
    puts("PASS: cfx (FPS, ventoinha, pastas, trava com o Prism5)");
    return 0;
}
