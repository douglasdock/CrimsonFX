/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX 10: dados do MOTION. A rotina tools/motion_tap.c roda logo depois do FSR 3 do jogo e pede a GPU (CP DMA) uma
 * copia dos vetores de movimento e da profundidade, porque o jogo reaproveita essa memoria no resto do quadro. A ideia de
 * copiar nesse momento vem do pbz-fg (newHeath) e do fgng (Swordpdf). */
#ifndef CFX_MOTION_H
#define CFX_MOTION_H
#include <stdint.h>
#include "opti_adapter.h"

#define CFX_TAP_DATA 0xBB87200u          /* fim dos dados do jogo 01.000.828, sem uso */
#define CFX_TAP_IMAGE 0xBB88000u
#define CFX_TAP_MAGIC 0x3031584643544F4Dull
typedef struct CfxTap {
    volatile uint32_t en;                /* modulo: 1 = pode copiar */
    volatile uint32_t calls, copies, refused, why;
    uint32_t dep_main, mv_bytes, dep_bytes;
    uint64_t mv_dst, dep_dst;
    uint32_t mv[8], dep[8];              /* en=0: o ultimo visto. en=1: o esperado */
    uint32_t scale[2], render[2], flags, pad;
    uint64_t magic;                      /* escrito pela ferramenta depois de instalar a rotina */
} CfxTap;
typedef int32_t (*CfxMotionAlloc)(void *ctx, uint64_t bytes, uint64_t align, int64_t *phys, void **va);

void cfx_motion_bind(uint64_t eboot_base, uint64_t eboot_size);   /* 0 = nao e o Crimson */
int  cfx_motion_bound(void);
void cfx_motion_off(void);                                        /* para de copiar; a memoria fica reservada ate o jogo fechar */
/* trabalhador do pipeline. NULL = ainda sem dados: o gerador segue so pela imagem */
const OptiFrameInputs *cfx_motion_poll(CfxMotionAlloc alloc, void *ctx, uint64_t now_ns);
uint32_t cfx_motion_seq(void);                                    /* quadros copiados; 0 = desligado */
#endif
