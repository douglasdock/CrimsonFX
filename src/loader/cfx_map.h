/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX 10: liga e desliga a rotina do MOTION no jogo (cfx_tap.h). So a versao 01.000.828. Enquanto o modulo nao
 * preparar a memoria, a rotina so observa. */
#ifndef CFX_MAP_H
#define CFX_MAP_H
#include <stdint.h>
struct io;
const char *cfx_map_tick(const struct io *o, int want, uint64_t now);   /* laco principal; devolve a mensagem para a TV ou NULL */
void cfx_map_closed(void);                                             /* jogo fechou */
int  cfx_map_ok(void);                                                 /* 1 = este jogo aceita o MOTION */
#endif
