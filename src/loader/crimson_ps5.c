/* SPDX-License-Identifier: GPL-3.0-or-later
 * CRIMSON-01: acesso ao jogo no PS5. Mesma leitura e escrita do CRM-4K 03, confirmada no console. */
#include "loader/crimson.h"
#include "loader/crimson_patch.h"
#include "loader/cfx_hw.h"
#ifndef __PROSPERO__
const OptiCrimsonOps *opti_crimson_ps5_ops(void) { return NULL; }
#else
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <ps5/kernel.h>
#include <ps5/mdbg.h>
#include "core/core_internal.h"
#include "loader/loader_internal.h"
#include "webui/cfx_files.h"

#define DIR OPTI_DEFAULT_LOGS_DIR
int kernel_proc_getpaddr(int pid, unsigned long vaddr, unsigned long *paddr, unsigned long *plen);
extern unsigned long KERNEL_ADDRESS_DMAP_BASE;

static void ps5_log(const char *l) {   /* o arquivo tem de sobreviver a um travamento */
    static FILE *f;
    opti_core_logf(OPTI_LOG_INFO, "crimson", "%s", l);
    if (!f) {
        cfx_keep5(DIR, "steps", "txt");
        if (!(f = fopen(DIR "/steps.txt", "w"))) return;
        fprintf(f, "CrimsonFX 10, time=%lld\n", (long long)time(NULL));
    }
    fprintf(f, "%s\n", l);
    fflush(f);
    fsync(fileno(f));
}
static void ps5_say(const char *m) { ps5_log(m); opti_loader_notify("CrimsonFX: %s", cfx_tr(m)); }
static int ps5_alive(int pid) { return !(kill(pid, 0) && errno == ESRCH); }
static int ps5_rd(int pid, uint64_t va, void *d, size_t n) { return mdbg_copyout(pid, (intptr_t)va, d, n) ? -1 : 0; }

/* 1: chamada do sistema. 2, so se ela nao gravar: a pagina fisica, depois de conferir que ela mostra os bytes esperados. */
static int ps5_wr(int pid, uint64_t va, const uint8_t from[8], const uint8_t to[8]) {
    char l[128];
    uint8_t v[8] = {0}, seen[8] = {0};
    unsigned long pa = 0, left = 0;
    int step = 1;
    if ((va & 7) || ps5_rd(pid, va, v, 8) || memcmp(v, from, 8)) { ps5_log("  unexpected bytes, nothing written"); return -1; }
    (void)mdbg_copyin(pid, to, (intptr_t)va, 8);
    if (ps5_rd(pid, va, v, 8) == 0 && !memcmp(v, to, 8)) return 0;
    if (!memcmp(v, from, 8) && ps5_alive(pid) && kernel_proc_getpaddr(pid, va, &pa, &left) == 0 && left >= 8) {
        step = 2;
        if (kernel_copyout((intptr_t)(KERNEL_ADDRESS_DMAP_BASE + pa), seen, 8) == 0 && !memcmp(seen, from, 8) && ps5_alive(pid)) {
            step = 3;
            if (kernel_copyin(to, (intptr_t)(KERNEL_ADDRESS_DMAP_BASE + pa), 8) == 0) step = 4;
        }
    }
    const int ok = ps5_rd(pid, va, v, 8) == 0 && !memcmp(v, to, 8);
    if (!ok) {   /* sucesso ja aparece na linha de quem chamou; assim o registro guarda mais historia */
        snprintf(l, sizeof l, "  step=%d written=%d", step, ok);
        ps5_log(l);
    }
    return ok ? 0 : -1;
}
static int ps5_find(void) {
    OptiWatchedProc p;
    return opti_proc_find_active_game_ex(NULL, &p) > 0 && p.run_state == OPTI_PROC_RUNNING && !strcmp(p.title_id, OPTI_CRIMSON_TITLE) ? (int)p.pid : 0;
}
/* A versao e reconhecida pelo codigo: os 13 blocos de uma das tabelas tem de estar todos la (original ou ja trocado).
 * O numero em param.json e o tamanho da imagem so vao para o relatorio: na 01.000.828 o texto nao era o esperado. */
static int ps5_check(int pid, uint64_t *base) {
    static char t[65536];
    static int last_pid, tries;
    char l[160], ver[24] = "?";
    int hit[NGAME] = {0};
    unsigned long a = 0, o[8];
    if (pid != last_pid) { last_pid = pid; tries = 0; }
    /* o quarto campo depois de `handle` no registro do carregador e o tamanho; handle 0 = o proprio jogo */
    const intptr_t proc = kernel_get_proc(pid);
    if (!proc || kernel_copyout(proc + 0x3e8, &a, sizeof a) || a < 0xffff800000000000ul || kernel_copyout((intptr_t)a, &a, sizeof a) ||
        a < 0xffff800000000000ul || kernel_copyout((intptr_t)a, o, sizeof o)) return -1;
    for (int k = 0; o[5] == 0 && k < NGAME; k++)
        for (int i = 0; i < GAME[k].n; i++) {
            uint8_t c[8];
            if (GAME[k].b[i].at + 8 > o[7] || ps5_rd(pid, o[6] + GAME[k].b[i].at, c, 8)) continue;
            for (int v = 0; v < NVAR; v++) if (!memcmp(c, GAME[k].b[i].v[v], 8)) { hit[k]++; break; }
        }
    int k = 0;
    while (k < NGAME && hit[k] != GAME[k].n) k++;
    if (k == NGAME && ++tries < 40) return -1;   /* 20 s: o jogo pode estar terminando de abrir */
    FILE *j = fopen("/system_data/priv/appmeta/" OPTI_CRIMSON_TITLE "/param.json", "rb");
    if (j) {
        t[fread(t, 1, sizeof t - 1, j)] = 0;
        fclose(j);
        const char *v = strstr(t, "\"contentVersion\"");
        if (v && (v = strchr(v + 16, '"'))) {
            size_t n = strcspn(v + 1, "\"");
            if (n < sizeof ver) { memcpy(ver, v + 1, n); ver[n] = 0; }
        }
    }
    snprintf(l, sizeof l, "param version=%s image=0x%lx handle=%lu code: 568=%d/%d 828=%d/%d", ver, o[7], o[5],
             hit[0], GAME[0].n, hit[1], GAME[1].n);
    ps5_log(l);
    if (k == NGAME) return 0;
    *base = o[6];
    return k + 1;
}
const OptiCrimsonOps *opti_crimson_ps5_ops(void) {
    static const OptiCrimsonOps ops = {ps5_find, ps5_alive, ps5_check, ps5_rd, ps5_wr, ps5_say, ps5_log};
    return &ops;
}
#endif
