/* SPDX-License-Identifier: GPL-3.0-or-later - ver cfx_packs.h */
#include "loader/cfx_packs.h"
#include <dirent.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "core/core_internal.h"
#include "gpu/fg_lsfg4.h"
#include "loader/cfx_hw.h"
#include "webui/cfx_files.h"

typedef struct { char name[64]; uint32_t w, h, flow; } Pack;
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static Pack  L[CFX_PACK_MAX];
static int   n, bad;
static char  root[512], act_path[512], sel[64] = "", active[64] = "";
static uint32_t out_w, out_h;

static int fits(const Pack *p) { return out_w && p->w == out_w && p->h == out_h; }
/* o escolhido, se servir; senao o do tamanho certo com Flow Scale mais perto de 50 (empate: o mais leve) */
static const Pack *pick(void) {
    const Pack *b = NULL;
    unsigned bd = 1000;
    for (int i = 0; i < n; i++) {
        const unsigned d = L[i].flow > 50 ? 2 * (L[i].flow - 50) + 1 : 2 * (50 - L[i].flow);
        if (!fits(&L[i])) continue;
        if (sel[0] && !strcmp(sel, L[i].name)) return &L[i];
        if (d < bd) { bd = d; b = &L[i]; }
    }
    return b;
}
static int activate(const Pack *p) {
    char src[700];
    if (p && !strcmp(active, p->name)) return 0;
    active[0] = 0;
    cfx_hw_set_pack(0, 0);
    if (!p) { (void)remove(act_path); return 0; }
    snprintf(src, sizeof src, "%s/%s", root, p->name);
    if (cfx_copy_file(src, act_path)) { opti_core_logf(OPTI_LOG_WARN, "lsfg", "could not copy %s", p->name); return -1; }
    snprintf(active, sizeof active, "%s", p->name);
    cfx_hw_set_pack(p->w, p->h);
    opti_core_logf(OPTI_LOG_INFO, "lsfg", "using %s (%ux%u flow=%u)", p->name, (unsigned)p->w, (unsigned)p->h, (unsigned)p->flow);
    return 0;
}
void cfx_packs_scan(const char *dir, const char *active_path) {
    Pack T[CFX_PACK_MAX];
    int  tn = 0, tb = 0;
    DIR *d = opendir(dir);
    struct dirent *e;
    memset(T, 0, sizeof T);
    while (d && (e = readdir(d)) != NULL) {
        const size_t len = strlen(e->d_name);
        char p[700];
        OptiLsfg4BudgetInfo info;
        if (len < 5 || strcmp(e->d_name + len - 4, ".ngp")) continue;
        if (!cfx_name_ok(e->d_name)) { tb++; continue; }
        snprintf(p, sizeof p, "%s/%s", dir, e->d_name);
        memset(&info, 0, sizeof info);
        opti_lsfg4_budget_cache_reset();
        if (opti_lsfg4_budget_probe_path(p, &info)) {
            if (!strcmp(e->d_name, "incoming.ngp")) (void)remove(p);   /* envio que nao e um arquivo do LSFG 4 */
            tb++; opti_core_logf(OPTI_LOG_WARN, "lsfg", "not recognized: %s", e->d_name); continue; }
        if (tn == CFX_PACK_MAX) continue;
        snprintf(T[tn].name, sizeof T[tn].name, "%.60s", e->d_name);
        if (!strcmp(e->d_name, "incoming.ngp")) {                      /* o site sempre salva "lsfg4.ngp": nome pelo conteudo */
            char q[700];
            if (info.height == 2160u) snprintf(T[tn].name, sizeof T[tn].name, "lsfg4_4k_%u.ngp", (unsigned)info.flow_scale);
            else snprintf(T[tn].name, sizeof T[tn].name, "lsfg4_%up_%u.ngp", (unsigned)info.height, (unsigned)info.flow_scale);
            snprintf(q, sizeof q, "%s/%s", dir, T[tn].name);
            if (rename(p, q)) { tb++; continue; }
        }
        {
            int seen = 0;
            for (int i = 0; i < tn; i++) seen |= !strcmp(T[i].name, T[tn].name);
            if (seen) continue;
        }
        T[tn].w = info.width; T[tn].h = info.height; T[tn].flow = info.flow_scale;
        opti_core_logf(OPTI_LOG_INFO, "lsfg", "found %s (%ux%u flow=%u)", T[tn].name, (unsigned)info.width, (unsigned)info.height, (unsigned)info.flow_scale);
        tn++;
    }
    if (d) closedir(d);
    opti_lsfg4_budget_cache_reset();
    for (int i = 1; i < tn; i++)                               /* maior primeiro, depois Flow Scale */
        for (int j = i; j > 0 && (T[j].w > T[j-1].w || (T[j].w == T[j-1].w && T[j].flow < T[j-1].flow)); j--) { const Pack x = T[j]; T[j] = T[j-1]; T[j-1] = x; }
    pthread_mutex_lock(&mu);
    memcpy(L, T, sizeof L);
    n = tn; bad = tb;
    snprintf(root, sizeof root, "%s", dir);
    snprintf(act_path, sizeof act_path, "%s", active_path);
    active[0] = 0;                                             /* copiar de novo: o conteudo pode ter mudado */
    pthread_mutex_unlock(&mu);
}
void cfx_packs_output(uint32_t w, uint32_t h, int in_use) {
    if (in_use) return;
    pthread_mutex_lock(&mu);
    if (root[0]) {
        const Pack *p;
        out_w = w; out_h = h;
        p = pick();
        if (p || active[0]) (void)activate(p);
        else cfx_hw_set_pack(0, 0);
    }
    pthread_mutex_unlock(&mu);
}
const char *cfx_packs_choose(const char *name, int in_use) {
    const char *why = NULL;
    if (in_use) return "Turn LSFG 4 off before changing its file.";
    pthread_mutex_lock(&mu);
    if (!strcmp(name, "auto")) sel[0] = 0;
    else {
        int i = 0;
        while (i < n && strcmp(L[i].name, name)) i++;
        if (i == n) why = "This file is not in the folder.";
        else if (!fits(&L[i])) why = "This file does not fit the resolution in use.";
        else snprintf(sel, sizeof sel, "%s", name);
    }
    if (!why && out_w && activate(pick())) why = "The file could not be copied.";
    pthread_mutex_unlock(&mu);
    return why;
}
void cfx_packs_json(char *dst, size_t cap) {
    size_t u;
    pthread_mutex_lock(&mu);
    u = (size_t)snprintf(dst, cap, "{\"sel\":\"%s\",\"active\":\"%s\",\"bad\":%d,\"list\":[", sel[0] ? sel : "auto", active, bad);
    for (int i = 0; i < n && u + 160 < cap; i++)
        u += (size_t)snprintf(dst + u, cap - u, "%s{\"name\":\"%s\",\"w\":%u,\"h\":%u,\"flow\":%u}", i ? "," : "", L[i].name, (unsigned)L[i].w, (unsigned)L[i].h, (unsigned)L[i].flow);
    snprintf(dst + u, cap - u, "]}");
    pthread_mutex_unlock(&mu);
}
