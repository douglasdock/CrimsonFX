/* SPDX-License-Identifier: GPL-3.0-or-later - CRIMSON-01: maquina de estados, travas e API, com memoria simulada. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "loader/crimson.h"
#include "loader/crimson_patch.h"
#include "loader/cfx_tap.h"
#include "webui/http_server.h"
#include "core/core_internal.h"

static const struct game *G = &GAME[0];
#define NBLOCK G->n
#define BLOCK G->b
static uint8_t mem[32][8];
static struct view V;
static int pid, ver = 1, fail_wr = -1, writes, says;
static uint64_t now;
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FALHOU linha %d: %s\n", __LINE__, #x); exit(1); } } while (0)

static int f_find(void) { return pid; }
static int f_alive(int p) { return p == pid; }
static int f_check(int p, uint64_t *b) { (void)p; *b = 0x400000; return ver == 1 ? (int)(G - GAME) + 1 : ver; }
static int f_rd(int p, uint64_t va, void *d, size_t n) {
    if (p != pid) return -1;
    va -= 0x400000;
    for (int i = 0; i < NBLOCK; i++) if (va == BLOCK[i].at) { CHECK(n == 8); memcpy(d, mem[i], 8); return 0; }
    const void *s = va == G->dims ? (void *)&V.w : va == G->outw ? (void *)&V.ow : va == G->outh ? (void *)&V.oh : va == G->applied ? (void *)&V.mode : va == G->hint ? (void *)&V.hint : NULL;
    if (!s) { CHECK(va == TAP_CALL && n == 8); s = tap_was; }   /* coletor desligado: so confere a chamada */
    memcpy(d, s, n); return 0;
}
static int f_wr(int p, uint64_t va, const uint8_t a[8], const uint8_t b[8]) {
    va -= 0x400000;
    if (p != pid) return -1;
    for (int i = 0; i < NBLOCK; i++) if (va == BLOCK[i].at) {
        CHECK(!memcmp(mem[i], a, 8));
        if (fail_wr >= 0 && writes >= fail_wr) return -1;
        writes++; memcpy(mem[i], b, 8); return 0;
    }
    CHECK(0); return -1;
}
static char last[200];
static int invites;
static void f_say(const char *m) { snprintf(last, sizeof last, "%s", m); invites += !!strstr(m, "BALANCED confirmed"); says++; }
static void f_log(const char *m) { (void)m; }
static const OptiCrimsonOps OPS = {f_find, f_alive, f_check, f_rd, f_wr, f_say, f_log};

static void code(int k) { for (int i = 0; i < NBLOCK; i++) memcpy(mem[i], BLOCK[i].v[k], 8); }
static int is(int k) { for (int i = 0; i < NBLOCK; i++) if (memcmp(mem[i], BLOCK[i].v[k], 8)) return 0; return 1; }
static int run(int ms, int att) { int d = 0; for (int i = 0; i < ms; i += 100) { now += 100; d += opti_crimson_tick(&OPS, att, now); } return d; }
static OptiCrimsonInfo I(void) { OptiCrimsonInfo x; opti_crimson_info(&x); CHECK(x.gate == (x.state == CR_ON || x.state == CR_PERF || x.state == CR_READY || x.state == CR_QUAL)); return x; }
static void eq(void)   { V = (struct view){2272, 1280, 3840, 2160, 3, 0x41f00000}; }
static void perf(void) { V = (struct view){1920, 1080, 3840, 2160, 4, 0x41a00000}; }
static void perfq(void){ V = (struct view){1704, 960, 2560, 1440, 2, 0x41a00000}; }
static void orig_perf(void) { V = (struct view){960, 540, 1920, 1080, 4, 0x41a00000}; }
static void hd(void) { V = (struct view){1920, 1080, 1920, 1080, 0, 0x41a00000}; }
static void fresh(void) { pid = 0; ver = 1; fail_wr = -1; writes = says = 0; code(ORIG); eq(); opti_crimson_reset_for_test(); run(1000, 0); pid = 42; }
static void to_on(int k) {
    fresh(); run(12000, 0); CHECK(I().state == CR_READY);
    CHECK(!opti_crimson_request(k, 0, 0)); run(1000, 0); CHECK(I().state == CR_MENU && is(k));
    if (k == UHD) perf(); else perfq();
    run(4000, 0); CHECK(I().state == CR_MENU);       /* ainda nao: 5 s seguidos */
    run(2000, 0); CHECK(I().state == CR_ON);
}
/* web */
static int w_att;
static int w_fg(void *u) { (void)u; return opti_crimson_gate(); }
static void w_js(void *u, char *d, size_t n) { (void)u; opti_crimson_json(d, n); }
static const char *w_rq(void *u, int t, int fg) { (void)u; return opti_crimson_request(t, w_att, fg); }
static int w_open(void *u) { (void)u; return pid != 0; }
static OptiHttpResponse R;
static int http(OptiWebUiServer *s, const char *m, const char *path, const char *body) {
    static OptiHttpRequest q; static char b[256];
    memset(&q, 0, sizeof q);
    snprintf(q.method, sizeof q.method, "%s", m); snprintf(q.path, sizeof q.path, "%s", path);
    snprintf(b, sizeof b, "%s", body); q.body = b; q.body_len = strlen(b);
    opti_http_response_free(&R);
    opti_webui_handle_request(s, &q, &R);
    return R.status;
}

static void machine(void) {
    (void)look; (void)apply;
    fresh();
    CHECK(opti_crimson_request(ORIG, 0, 0));
    run(3000, 0); CHECK(I().state == CR_LOADING);
    run(4000, 0); CHECK(I().state == CR_NEED_EQ && !writes);
    run(6000, 0); CHECK(I().state == CR_READY);
    CHECK(opti_crimson_request(3, 0, 0) && opti_crimson_request(-1, 0, 0) && opti_crimson_request(ORIG, 0, 0));
    CHECK(opti_crimson_request(UHD, 1, 0) && opti_crimson_request(UHD, 0, 1));
    /* saiu do Equilibrado entre o clique e a troca: nada e escrito */
    CHECK(!opti_crimson_request(UHD, 0, 0)); orig_perf(); run(1000, 0); CHECK(I().state == CR_NEED_EQ && !writes);
    eq(); run(4000, 0); CHECK(!writes); run(3000, 0); CHECK(I().state == CR_MENU && is(UHD));   /* o pedido espera o Equilibrado */
    /* escolher antes: com o jogo fechado, carregando ou em Desempenho; a ultima escolha vale; Desligado cancela */
    fresh(); pid = 0; CHECK(!opti_crimson_request(QHD, 0, 0)); run(5000, 0); pid = 42; orig_perf(); run(20000, 0); CHECK(I().state == CR_PERF && I().gate && !writes);   /* escolha guardada nao trava o gerador */
    { char j[400]; opti_crimson_json(j, sizeof j); CHECK(strstr(j, "\"plan\":\"1440\"")); }
    CHECK(!opti_crimson_request(UHD, 0, 0)); run(1000, 0); CHECK(!opti_crimson_request(QHD, 0, 0)); run(1000, 0); eq(); run(9000, 0); CHECK(I().state == CR_MENU && is(QHD));
    perfq(); run(6000, 0); CHECK(I().state == CR_ON && says >= 2);
    fresh(); run(3000, 0); CHECK(!opti_crimson_request(UHD, 0, 0)); run(1000, 0); CHECK(!opti_crimson_request(ORIG, 0, 0)); run(30000, 0); CHECK(I().state == CR_READY && !writes);
    CHECK(opti_crimson_request(ORIG, 0, 0));
    /* Desempenho original em 1080p: libera sem escrever nada */
    fresh(); hd(); run(9000, 0); CHECK(I().state == CR_NEED_EQ && !I().gate); run(3000, 0); CHECK(I().state == CR_PERF && I().gate && !writes);
    CHECK(!run(30000, 1) && I().gate); V.w = 0; CHECK(!run(1000, 1)); hd(); CHECK(!run(3000, 1) && I().gate);
    eq(); CHECK(run(3000, 1) == 1); CHECK(I().state == CR_NEED_EQ && !I().gate); hd(); run(6000, 1); CHECK(I().state == CR_PERF);
    CHECK(opti_crimson_request(UHD, 1, 0) && opti_crimson_request(UHD, 0, 1) && opti_crimson_request(ORIG, 0, 0));
    CHECK(!opti_crimson_request(UHD, 0, 0)); CHECK(!run(21000, 0)); CHECK(I().state == CR_PERF && I().gate && !writes);   /* 4K pedido: espera o Equilibrado, sem travar o gerador */
    eq(); run(9000, 0); CHECK(I().state == CR_MENU && is(UHD)); perf(); run(6000, 0); CHECK(I().state == CR_ON);
    CHECK(!opti_crimson_request(ORIG, 0, 0)); run(1000, 0); CHECK(is(ORIG) && !I().gate && strstr(last, "turned off")); hd(); run(6000, 0); CHECK(I().state == CR_PERF && strstr(last, "back to normal"));
    pid = 0; CHECK(run(1000, 0) == 1 && I().state == CR_NO_GAME);
    /* convite uma vez por abertura; depois de desligar, nunca */
    fresh(); invites = 0; run(12000, 0); CHECK(invites == 1); orig_perf(); run(2000, 0); eq(); run(8000, 0); CHECK(I().state == CR_READY && invites == 1);
    to_on(QHD); invites = 0; CHECK(!opti_crimson_request(ORIG, 0, 0)); run(1000, 0); eq(); run(8000, 0); CHECK(I().state == CR_READY && !invites && strstr(last, "back to normal"));
    fresh(); hd(); V.hint = 0x41f00000; run(30000, 0); CHECK(!I().gate);
    /* Equilibrado e Qualidade originais liberam o gerador; com ele ligado, um instante estranho nao desliga */
    fresh(); run(12000, 0); CHECK(I().state == CR_READY && I().gate && !writes); CHECK(!run(20000, 1)); V.w = 0; CHECK(!run(1000, 1)); eq(); CHECK(!run(3000, 1) && I().gate);
    V = (struct view){2560, 1440, 3840, 2160, 2, 0x41f00000}; CHECK(run(3000, 1) == 1 && !I().gate); run(6000, 1); CHECK(I().state == CR_QUAL && I().gate); CHECK(!run(30000, 1) && I().gate && !writes);
    eq(); run(3000, 1); CHECK(!I().gate); run(6000, 1); CHECK(I().state == CR_READY && I().gate && !writes);
    /* 01.000.828: o Desempenho original sai em 4K; libera sem escrever, e volta depois de desligar o 1440p (caso visto no PS5) */
    fresh(); perf(); run(12000, 0); CHECK(I().state == CR_PERF && I().gate && I().ow == 3840 && !writes); CHECK(!run(30000, 1) && I().gate); eq(); run(3000, 1); CHECK(!I().gate);
    to_on(QHD); CHECK(!opti_crimson_request(ORIG, 0, 0)); run(1000, 0); CHECK(is(ORIG)); run(20000, 0); CHECK(!I().gate); eq(); run(8000, 0); CHECK(I().state == CR_READY); perf(); run(9000, 0); CHECK(I().state == CR_PERF && I().gate);
    /* sobrou de outra abertura: limpa, mantem a escolha e aplica no Equilibrado */
    fresh(); code(UHD); CHECK(!opti_crimson_request(QHD, 0, 0)); run(30000, 0); CHECK(I().state == CR_MENU && is(QHD));
    /* gerador ainda segurando: espera */
    fresh(); run(3000, 0); CHECK(!opti_crimson_request(UHD, 0, 0)); run(1000, 0); run(30000, 1); CHECK(I().state == CR_READY && !writes); run(1000, 0); CHECK(I().state == CR_MENU);
    /* falha ao gravar: nao fica tentando */
    fresh(); run(12000, 0); fail_wr = 0; CHECK(!opti_crimson_request(UHD, 0, 0)); run(1000, 0); { const int q = says; run(60000, 0); CHECK(says <= q + 1 && !writes); } fail_wr = -1;

    /* outra versao, codigo desconhecido */
    fresh(); ver = 0; run(9000, 0); CHECK(I().state == CR_WRONG && !writes && opti_crimson_request(UHD, 0, 0));
    fresh(); mem[5][2] ^= 1; run(9000, 0); CHECK(I().state == CR_WRONG && !writes);
    fresh(); ver = -1; run(20000, 0); CHECK(I().state == CR_LOADING && !writes);

    for (int k = UHD; k <= QHD; k++) {
        const int other = UHD + QHD - k;
        to_on(k);
        CHECK(!run(30000, 1) && I().gate);
        CHECK(opti_crimson_request(other, 1, 0) && opti_crimson_request(ORIG, 1, 0) && opti_crimson_request(k, 0, 0));
        V.w = 0; CHECK(!run(500, 1)); if (k == UHD) perf(); else perfq(); CHECK(!run(3000, 1) && I().gate);   /* piscada curta */
        eq(); CHECK(run(3000, 1) == 1); CHECK(I().state == CR_LEFT);
        run(20000, 1); CHECK(I().state == CR_LEFT);
        if (k == UHD) perf(); else perfq();
        run(6000, 1); CHECK(I().state == CR_ON);
        CHECK(!opti_crimson_request(other, 0, 0)); CHECK(run(1000, 0) == 1); CHECK(is(other) && I().state == CR_MENU);
        run(20000, 0); CHECK(!I().gate);              /* tamanho antigo nao confirma a opcao nova */
        if (other == UHD) perf(); else perfq();
        run(6000, 0); CHECK(I().gate);
        CHECK(!opti_crimson_request(ORIG, 0, 0)); CHECK(run(1000, 0) == 1); CHECK(is(ORIG) && I().state == CR_NEED_EQ);
        to_on(k);
        pid = 0; CHECK(run(1000, 0) == 1); CHECK(I().state == CR_NO_GAME && !I().pid && I().target == ORIG);
        /* reabriu: o codigo que sobrou e limpo antes */
        writes = 0; pid = 43; eq(); run(5000, 0); CHECK(!writes); run(17000, 0); CHECK(is(ORIG) && writes); CHECK(I().state == CR_READY);
    }
    /* Desempenho original (saida 1080p) nunca libera, e o tempo acaba */
    fresh(); run(12000, 0); CHECK(!opti_crimson_request(UHD, 0, 0)); run(1000, 0); orig_perf();
    run(170000, 0); CHECK(I().state == CR_MENU); run(12000, 0); CHECK(I().state == CR_NEED_EQ && is(ORIG));
    /* 4K em Equilibrado (efeitos 30) nao libera */
    fresh(); run(12000, 0); CHECK(!opti_crimson_request(UHD, 0, 0)); run(1000, 0); perf(); V.hint = 0x41f00000; run(20000, 0); CHECK(!I().gate);
    /* mistura da 01/02 */
    fresh(); memcpy(mem[2], BLOCK[2].v[UHD], 8); run(25000, 0); CHECK(is(ORIG) && I().state == CR_READY);
    /* gravacao falha em cada ponto */
    for (int n = 0; n < NBLOCK; n++) {
        fresh(); run(12000, 0); CHECK(!opti_crimson_request(UHD, 0, 0)); fail_wr = n; run(1000, 0);
        CHECK(I().state == (n ? CR_ERROR : CR_NEED_EQ) && !I().gate);
        fail_wr = -1; if (n) { CHECK(opti_crimson_request(ORIG, 0, 0)); run(20000, 0); CHECK(I().state == CR_ERROR); }
    }

}
int main(void) {
    for (G = GAME; G < GAME + NGAME; G++) machine();
    G = &GAME[1];
    /* API */
    OptiSharedState *shm = opti_core_ipc_create();
    OptiWebUiOptions w;
    OptiWebUiServer *srv;
    OptiConfig c;
    CHECK(shm);
    memset(&w, 0, sizeof w);
    opti_ipc_init(shm); opti_config_init_defaults(&c); c.upscaler = OPTI_UPSCALER_OFF; c.fg_mode = OPTI_FG_OFF; opti_ipc_write_config(shm, &c);
    w.shm = shm;
    w.callbacks.fg_allowed = w_fg; w.callbacks.crimson_json = w_js; w.callbacks.crimson_request = w_rq; w.callbacks.game_open = w_open;
    CHECK((srv = opti_webui_create_headless(&w)) != NULL);
    fresh(); run(3000, 0);
    CHECK(http(srv, "POST", "/api/config", "{\"fg_mode\":\"lsfg4\"}") == 409);
    CHECK(http(srv, "POST", "/api/config", "{\"fg_mode\":\"fsr3_fg\"}") == 409);
    run(9000, 0);
    CHECK(http(srv, "GET", "/api/status", "") == 200 && strstr(R.body, "\"game_open\":true") && strstr(R.body, "\"crimson\":{\"state\":\"ready\",\"target\":\"off\",\"gate\":true"));
    CHECK(R.body[strlen(R.body) - 1] == '}');
    CHECK(http(srv, "GET", "/api/crimson", "") == 405 && http(srv, "POST", "/api/crimson", "8k") == 409 && http(srv, "POST", "/api/crimson", "") == 409);
    CHECK(http(srv, "POST", "/api/crimson", "4k") == 200); run(1000, 0); CHECK(is(UHD));
    CHECK(http(srv, "POST", "/api/config", "{\"fg_mode\":\"lsfg4\"}") == 409);
    perf(); run(6000, 0);
    CHECK(http(srv, "POST", "/api/config", "{\"fg_mode\":\"lsfg4\",\"upscaler\":\"fsr31\"}") == 200);
    CHECK(!opti_ipc_read_config(shm, &c) && c.fg_mode == OPTI_FG_LSFG && c.upscaler == OPTI_UPSCALER_OFF);
    CHECK(http(srv, "POST", "/api/crimson", "off") == 409 && http(srv, "POST", "/api/crimson", "1440") == 409);
    CHECK(http(srv, "POST", "/api/config", "{\"fg_mode\":\"off\"}") == 200 && http(srv, "POST", "/api/crimson", "1440") == 200);
    opti_http_response_free(&R); opti_webui_destroy_headless(srv); opti_core_ipc_destroy(shm);
    puts("PASS: crimson (estados, travas, falhas de gravacao, API)");
    return 0;
}
