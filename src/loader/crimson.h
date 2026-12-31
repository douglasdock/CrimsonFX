/* SPDX-License-Identifier: GPL-3.0-or-later
 * CRIMSON-01: resolucao de saida do Crimson Desert (PPSA25286 01.000.568 e 01.000.828, PS5 Base) e a trava dos geradores.
 * A maquina de estados e C puro, testada no PC; o acesso ao jogo fica em crimson_ps5.c. */
#ifndef OPTI_CRIMSON_H
#define OPTI_CRIMSON_H
#include <stddef.h>
#include <stdint.h>

#define OPTI_CRIMSON_TITLE "PPSA25286"

typedef enum OptiCrimsonState {
    CR_NO_GAME,   /* jogo fechado */
    CR_LOADING,   /* jogo abrindo */
    CR_WRONG,     /* outra versao ou codigo desconhecido: nada e alterado */
    CR_NEED_EQ,   /* falta ficar 5 s no Equilibrado original */
    CR_READY,     /* Equilibrado confirmado: pode escolher 4K ou 1440p */
    CR_MENU,      /* codigo alterado; esperando a pessoa ir para Desempenho */
    CR_ON,        /* Desempenho confirmado na resolucao pedida: geradores liberados */
    CR_LEFT,      /* saiu do Desempenho: geradores bloqueados ate voltar */
    CR_PERF,      /* Desempenho original (1080p ou 4K), nada alterado: geradores liberados */
    CR_ERROR,      /* nao deu para voltar ao original: reiniciar */
    CR_QUAL,      /* Qualidade original, nada alterado: geradores liberados */
} OptiCrimsonState;

typedef struct OptiCrimsonOps {
    int  (*find)(void);                                        /* pid do Crimson rodando, ou 0 */
    int  (*alive)(int pid);
    int  (*check)(int pid, uint64_t *base);                    /* 1.. = posicao da versao em GAME, 0 = outra, -1 = ainda nao da para saber */
    int  (*rd)(int pid, uint64_t va, void *dst, size_t n);
    int  (*wr)(int pid, uint64_t va, const uint8_t from[8], const uint8_t to[8]);
    void (*say)(const char *msg);
    void (*log)(const char *msg);
} OptiCrimsonOps;

typedef struct OptiCrimsonInfo {
    int      state, target, gate, pid, note;
    uint32_t w, h, ow, oh;
} OptiCrimsonInfo;

/* Laco principal. attached = o Prism5 ja entrou no jogo. Devolve 1 quando o gerador tem de ser desligado agora. */
int  opti_crimson_tick(const OptiCrimsonOps *ops, int attached, uint64_t now_ms);
void opti_crimson_info(OptiCrimsonInfo *out);                  /* qualquer thread */
/* Pedido da pagina: 0 desligado, 1 4K, 2 1440p. NULL = aceito, senao o motivo da recusa. */
const char *opti_crimson_request(int target, int attached, int fg_on);
/* 1 = o gerador pode ligar */
int  opti_crimson_gate(void);
void opti_crimson_set_motion(int on);           /* o gerador escolhido e o MOTION */
/* 1 = o gerador ainda segura as imagens do jogo: a resolucao nao pode mudar */
void opti_crimson_set_locked(int locked);
void opti_crimson_json(char *dst, size_t cap);
void opti_crimson_reset_for_test(void);

const OptiCrimsonOps *opti_crimson_ps5_ops(void);              /* NULL fora do PS5 */
#endif
