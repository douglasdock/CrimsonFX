/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX: console em portugues (Portugal 7 ou Brasil 17) = avisos em portugues; qualquer outra lingua = ingles.
 * Cada par tem os mesmos %s e %u, na mesma ordem (conferido em test_cfx). */
#include <stdio.h>
#include <string.h>
#include "loader/cfx_hw.h"
#include "core/core_internal.h"
const char *const cfx_text[][2] = {
    {"could not restore the game. Close it and restart the PS5.", "não consegui voltar o jogo ao original. Feche o jogo e reinicie o PS5."},
    {"stopped halfway. Close the game and restart the PS5.", "parei no meio da troca. Feche o jogo e reinicie o PS5."},
    {"the change failed and was undone.", "a troca falhou e foi desfeita."},
    {"ready. In the game menu, switch to PERFORMANCE.", "pronto. No menu do jogo, troque para DESEMPENHO."},
    {"ready. In the game menu, go to BALANCED, then back to PERFORMANCE.", "pronto. No menu do jogo, vá para EQUILIBRADO e volte para DESEMPENHO."},
    {"game closed. Waiting for the game... You can turn CrimsonFX off now.", "jogo fechado. Esperando o jogo... Você já pode desligar o CrimsonFX."},
    {"game found, loading...", "jogo encontrado, carregando..."},
    {"this game version is not supported. Nothing was changed.", "esta versão do jogo não é suportada. Nada foi alterado."},
    {"BALANCED confirmed. Generators unlocked.", "EQUILIBRADO confirmado. Geradores liberados."},
    {"turned off. Now switch the graphics mode in the game menu to go back to normal.", "desligado. Agora troque o modo gráfico no menu do jogo para voltar ao normal."},
    {"the game is back to normal.", "o jogo voltou ao normal."},
    {"4K output is on. Generators unlocked.", "saída em 4K ligada. Geradores liberados."},
    {"1440p output is on. Generators unlocked.", "saída em 1440p ligada. Geradores liberados."},
    {"time ran out, so it was turned off. Switch the graphics mode in the menu.", "passou o tempo e foi desligado. Troque o modo gráfico no menu."},
    {"too hot, so the fan is back on Auto.", "esquentou demais, a ventoinha voltou para o Auto."},
    {"CrimsonFX: frame generation is off, the graphics mode changed.", "CrimsonFX: gerador desligado, o modo gráfico mudou."},
    {"CrimsonFX is already open. This second copy was closed and nothing was changed.", "O CrimsonFX já está aberto. Esta segunda cópia foi fechada e nada foi alterado."},
    {"CrimsonFX: Prism5 is open. Close the game, turn Prism5 off and send CrimsonFX again.", "CrimsonFX: o Prism5 está aberto. Feche o jogo, desligue o Prism5 e envie o CrimsonFX de novo."},
    {"MOTION: this game does not match, nothing was changed. Use another generator.", "MOTION: este jogo não confere, nada foi alterado. Use outro gerador."},
    {"MOTION: could not restore the game. Close it and restart the PS5.", "MOTION: não consegui voltar o jogo ao original. Feche o jogo e reinicie o PS5."},
    {"CrimsonFX: MOTION does not match this game and was turned off.", "CrimsonFX: o MOTION não serve para este jogo e foi desligado."},
    {"CrimsonFX 12 (%s): waiting for the game... Page on port %u.", "CrimsonFX 12 (%s): esperando o jogo... Página na porta %u."},
    {"CrimsonFX is off. Send the ELF again to use it.", "CrimsonFX desligado. Envie a ELF de novo para usar."},
    {"CrimsonFX Web UI ready (port %u)", "Página do CrimsonFX pronta (porta %u)"},
    {"CrimsonFX GPU module active on %s (%s)", "Gerador do CrimsonFX ativo em %s (%s)"},
    {"CrimsonFX attached to %s (%s)", "CrimsonFX conectado a %s (%s)"},
    {0, 0},
};
#ifdef __PROSPERO__
extern int sceSystemServiceParamGetInt(int id, int *value) __attribute__((weak));
#endif
static int raw = -1;   /* o que o console respondeu; -1 = nao respondeu */
static int console_pt(void);
int cfx_lang_raw(void) { (void)console_pt(); return raw; }
static volatile int forced = -1;                /* escolhida na pagina: 1 = portugues, 0 = ingles */
static char lang_file[640];
/* a escolha da pagina vale tambem para os avisos na TV e fica para as proximas aberturas */
void cfx_lang_load(const char *path) {
    FILE *f;
    int c;
    snprintf(lang_file, sizeof lang_file, "%s", path);
    if (!(f = fopen(path, "r"))) return;
    c = fgetc(f);
    fclose(f);
    if (c == 'p' || c == 'e') __atomic_store_n(&forced, c == 'p', __ATOMIC_RELEASE);
}
void cfx_lang_set(int pt) {
    FILE *f;
    if (__atomic_exchange_n(&forced, !!pt, __ATOMIC_ACQ_REL) == !!pt) return;
    if (!lang_file[0] || !(f = fopen(lang_file, "w"))) return;
    fputs(pt ? "pt\n" : "en\n", f);
    fclose(f);
}
static int console_pt(void) {
    static int known = -1;
    if (known < 0) {
        known = 0;
#ifdef __PROSPERO__
        int v = -1, rc = -1;
        if (sceSystemServiceParamGetInt) rc = sceSystemServiceParamGetInt(1, &v);
        if (rc == 0) { raw = v; known = v == 7 || v == 17; }
        opti_core_logf(OPTI_LOG_INFO, "console", "language: rc=0x%x value=%d portuguese=%d", (unsigned)rc, v, known);
#endif
    }
    return known;
}
int cfx_lang_pt(void) {
    const int f = __atomic_load_n(&forced, __ATOMIC_ACQUIRE);
    return f >= 0 ? f : console_pt();
}
/* 1 = a lingua e conhecida (escolhida, ou o console respondeu) */
int cfx_lang_known(void) { return __atomic_load_n(&forced, __ATOMIC_ACQUIRE) >= 0 || cfx_lang_raw() >= 0; }
const char *cfx_tr_to(int pt, const char *en) {
    for (int i = 0; pt && en && cfx_text[i][0]; i++)
        if (!strcmp(cfx_text[i][0], en)) return cfx_text[i][1];
    return en;
}
const char *cfx_tr(const char *en) { return cfx_tr_to(cfx_lang_pt(), en); }
