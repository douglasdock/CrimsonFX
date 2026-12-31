/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX: FPS da TV, temperaturas e ventoinha. Nada aqui toca no jogo.
 * FPS: contador de flips de /dev/dce, como no PrefBar (c) 2026 X1NONs, que segue OnionHEN/etaHEN e PHU Games Tools.
 * Ventoinha: registro autoservo de /dev/icc_fan, como no PrefBar e no ShadowMountPlus. */
#ifndef OPTI_CFX_HW_H
#define OPTI_CFX_HW_H
#include <stddef.h>
#include <stdint.h>
#define CFX_WORDS 12
#define CFX_FAN_BYTES 28
typedef struct CfxHwOps {
    int (*flips)(uint64_t words[CFX_WORDS]);          /* 0 = ok */
    int (*temps)(int *cpu, int *soc);
    int (*fan_get)(uint8_t rec[CFX_FAN_BYTES]);
    int (*fan_set)(const uint8_t rec[CFX_FAN_BYTES]);
    void (*log)(const char *msg);
    void (*say)(const char *msg);                     /* aviso na TV */
} CfxHwOps;
void cfx_hw_tick(const CfxHwOps *ops, uint64_t now_ms);   /* laco principal */
void cfx_hw_shutdown(const CfxHwOps *ops);                /* devolve a ventoinha ao valor do console */
int  cfx_fan_request(int celsius);                        /* 0 = Auto ou 55 a 85. 0 = aceito */
void cfx_hw_json(char *dst, size_t cap);
void cfx_hw_new_session(void);                            /* jogo abriu: zera media, minimo e maximas */
/* linha das metricas na TV. items: 1 FPS, 2 temperaturas, 4 resolucao; \x7f = grau */
void cfx_hw_osd(char *d, size_t n, int items, float real, float gen, uint32_t out_h);
void cfx_hw_set_pack(uint32_t w, uint32_t h);
void cfx_hw_reset_for_test(void);
const CfxHwOps *cfx_hw_ps5_ops(void);
/* idioma do console */
int cfx_lang_pt(void);
int cfx_lang_raw(void);
int cfx_lang_known(void);
void cfx_lang_load(const char *path);
void cfx_lang_set(int pt);
const char *cfx_tr(const char *en);
const char *cfx_tr_to(int pt, const char *en);
extern const char *const cfx_text[][2];
#endif
