/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX: metricas na TV. Um painel opaco gravado por cima do quadro gerado e do real, no fim do bloco do gerador. */
#ifndef OPTI_CFX_OSD_H
#define OPTI_CFX_OSD_H
#include "vk_context.h"
#include "opti_backend.h"
#define CFX_OSD_TEXT 64
typedef struct CfxOsd CfxOsd;
CfxOsd  *cfx_osd_create(OptiVkContext *vk);              /* NULL = o gerador segue sem o painel */
void     cfx_osd_destroy(CfxOsd *o);                     /* so com a GPU parada */
void     cfx_osd_set_text(const char *text);             /* qualquer thread do modulo */
void     cfx_osd_draw(CfxOsd *o, uint32_t out_w, uint32_t out_h, uint32_t corner, int big);   /* CPU: monta o painel */
/* Comandos para colar depois do bloco do gerador: 1 barreira e um desenho por imagem. 0 = nao cabe ou nao pode.
 * src: se nao for NULL, a ultima imagem recebe a copia inteira de src ja com o painel, e src fica intacta. */
uint32_t cfx_osd_tail(CfxOsd *o, const OptiGfx10Desc *const *img, uint32_t count, uint32_t w, uint32_t h, int hdr,
                      const OptiGfx10Desc *src, uint32_t *dst, uint32_t max);
/* so CPU, para teste: devolve largura e altura do painel */
void     cfx_osd_raster(const char *text, uint32_t out_w, uint32_t out_h, uint32_t corner, int big,
                        uint32_t head[8], uint8_t *pix, uint32_t cap);
#endif
