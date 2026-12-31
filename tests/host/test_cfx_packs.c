/* SPDX-License-Identifier: GPL-3.0-or-later - CrimsonFX: escolha entre varios arquivos. Os arquivos aqui sao texto "largura altura flow". */
#include <stdint.h>
#include "gpu/fg_lsfg4.h"
static int fake_probe(const char *path, OptiLsfg4BudgetInfo *out);
#define opti_lsfg4_budget_probe_path fake_probe
#define opti_lsfg4_budget_cache_reset() ((void)0)
#include "../../src/loader/cfx_packs.c"
#include <stdlib.h>
#include <unistd.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FALHOU linha %d: %s\n", __LINE__, #x); exit(1); } } while (0)
static int fake_probe(const char *path, OptiLsfg4BudgetInfo *o) {
    FILE *f = fopen(path, "r"); if (!f) return -1;
    const int k = fscanf(f, "%u %u %u", &o->width, &o->height, &o->flow_scale); fclose(f); return k == 3 ? 0 : -1;
}
static char D[] = "/tmp/cfpXXXXXX", A[128], J[2600];
static void put(const char *n1, const char *t) { char p[200]; snprintf(p, sizeof p, "%s/%s", D, n1); FILE *f = fopen(p, "w"); CHECK(f); fputs(t, f); fclose(f); }
static int act(const char *t) { char b[64] = {0}; FILE *f = fopen(A, "r"); if (!f) return !t; b[fread(b, 1, 63, f)] = 0; fclose(f); return t && !strcmp(b, t); }
static int js(const char *t) { cfx_packs_json(J, sizeof J); return strstr(J, t) != NULL; }
int main(void) {
    CHECK(mkdtemp(D)); snprintf(A, sizeof A, "%s_active", D);
    cfx_packs_scan(D, A); cfx_packs_output(3840, 2160, 0); CHECK(act(NULL) && js("\"list\":[]") && js("\"sel\":\"auto\""));
    /* o caso dele: nomes livres */
    put("lsfg4.ngp", "3840 2160 50"); put("lsfg4_1440p.ngp", "2560 1440 50"); put("lsfg4_1080p.ngp", "1920 1080 50"); put("nota.txt", "x"); put("ruim.ngp", "lixo");
    cfx_packs_scan(D, A); CHECK(js("\"bad\":1") && js("{\"name\":\"lsfg4.ngp\",\"w\":3840,\"h\":2160,\"flow\":50},{\"name\":\"lsfg4_1440p.ngp\""));
    cfx_packs_output(0, 0, 0); CHECK(act(NULL));
    cfx_packs_output(3840, 2160, 0); CHECK(act("3840 2160 50") && js("\"active\":\"lsfg4.ngp\""));
    cfx_packs_output(2560, 1440, 1); CHECK(act("3840 2160 50"));                    /* LSFG ligado: nao mexe */
    cfx_packs_output(2560, 1440, 0); CHECK(act("2560 1440 50"));
    CHECK(cfx_packs_choose("lsfg4.ngp", 0) && cfx_packs_choose("nao.ngp", 0) && cfx_packs_choose("auto", 1) && !cfx_packs_choose("auto", 0) && act("2560 1440 50"));
    /* envio: tres vezes "lsfg4.ngp" do site, nada e perdido */
    put("incoming.ngp", "3840 2160 25"); cfx_packs_scan(D, A); put("incoming.ngp", "3840 2160 33"); cfx_packs_scan(D, A); put("incoming.ngp", "2560 1440 75"); cfx_packs_scan(D, A);
    CHECK(js("\"lsfg4_4k_25.ngp\"") && js("\"lsfg4_4k_33.ngp\"") && js("\"lsfg4_1440p_75.ngp\"") && js("\"lsfg4.ngp\"") && !js("incoming"));
    put("incoming.ngp", "lixo"); cfx_packs_scan(D, A); snprintf(J, sizeof J, "%s/incoming.ngp", D); CHECK(access(J, F_OK) != 0);
    cfx_packs_output(3840, 2160, 0); CHECK(act("3840 2160 50"));                     /* Auto fica no 50% */
    CHECK(!cfx_packs_choose("lsfg4_4k_25.ngp", 0) && act("3840 2160 25") && js("\"sel\":\"lsfg4_4k_25.ngp\""));
    cfx_packs_output(2560, 1440, 0); CHECK(act("2560 1440 50")); cfx_packs_output(3840, 2160, 0); CHECK(act("3840 2160 25"));
    CHECK(!cfx_packs_choose("auto", 0) && act("3840 2160 50"));
    /* cheio: o JSON nao estoura */
    for (int i = 0; i < 40; i++) { char m[96]; snprintf(m, sizeof m, "um nome bem comprido para encher o espaco (%02d).ngp", i); put(m, "3840 2160 40"); }
    cfx_packs_scan(D, A); cfx_packs_json(J, sizeof J); CHECK(J[strlen(J) - 1] == '}' && J[strlen(J) - 2] == ']' && strlen(J) < sizeof J - 1);
    puts("PASS: cfx_packs");
    return 0;
}
