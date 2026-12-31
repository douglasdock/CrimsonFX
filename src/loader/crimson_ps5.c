/* SPDX-License-Identifier: GPL-3.0-or-later
 * CRIMSON-01: acesso ao jogo no PS5. Mesma leitura e escrita do CRM-4K 03, confirmada no console. */
#include "loader/crimson.h"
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
#define GAMEVER "01.000.568"
#define IMAGE UINT64_C(0xb0b4000)
int kernel_proc_getpaddr(int pid, unsigned long vaddr, unsigned long *paddr, unsigned long *plen);
extern unsigned long KERNEL_ADDRESS_DMAP_BASE;

static void ps5_log(const char *l) {   /* o arquivo tem de sobreviver a um travamento */
    static FILE *f;
    opti_core_logf(OPTI_LOG_INFO, "crimson", "%s", l);
    if (!f) {
        cfx_keep5(DIR, "steps", "txt");
        if (!(f = fopen(DIR "/steps.txt", "w"))) return;
        fprintf(f, "CrimsonFX 07, time=%lld\n", (long long)time(NULL));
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
    snprintf(l, sizeof l, "  step=%d written=%d", step, ok);
    ps5_log(l);
    return ok ? 0 : -1;
}
static int ps5_find(void) {
    OptiWatchedProc p;
    return opti_proc_find_active_game_ex(NULL, &p) > 0 && p.run_state == OPTI_PROC_RUNNING && !strcmp(p.title_id, OPTI_CRIMSON_TITLE) ? (int)p.pid : 0;
}
static int ps5_check(int pid, uint64_t *base) {
    static char t[65536];
    unsigned long a = 0, o[8];
    FILE *j = fopen("/system_data/priv/appmeta/" OPTI_CRIMSON_TITLE "/param.json", "rb");
    if (!j) return -1;
    t[fread(t, 1, sizeof t - 1, j)] = 0;
    fclose(j);
    const char *v = strstr(t, "\"contentVersion\"");
    if (!v || !(v = strchr(v + 16, '"'))) return -1;
    if (strncmp(v + 1, GAMEVER "\"", sizeof GAMEVER)) return 0;
    /* tamanho da imagem: o quarto campo depois de `handle` no registro do carregador; handle 0 = o proprio jogo */
    const intptr_t proc = kernel_get_proc(pid);
    if (!proc || kernel_copyout(proc + 0x3e8, &a, sizeof a) || a < 0xffff800000000000ul || kernel_copyout((intptr_t)a, &a, sizeof a) ||
        a < 0xffff800000000000ul || kernel_copyout((intptr_t)a, o, sizeof o)) return -1;
    *base = o[6];
    return o[5] == 0 && o[7] == IMAGE;
}
const OptiCrimsonOps *opti_crimson_ps5_ops(void) {
    static const OptiCrimsonOps ops = {ps5_find, ps5_alive, ps5_check, ps5_rd, ps5_wr, ps5_say, ps5_log};
    return &ops;
}
#endif
