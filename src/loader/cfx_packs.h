/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX: varios arquivos do LSFG 4 na pasta, com qualquer nome. Tamanho e Flow Scale vem do conteudo (SHA-256 na
 * tabela conhecida). O escolhido e copiado para o caminho fixo que o gerador le ao ligar. */
#ifndef OPTI_CFX_PACKS_H
#define OPTI_CFX_PACKS_H
#include <stddef.h>
#include <stdint.h>
#define CFX_PACK_MAX 16
void cfx_packs_scan(const char *dir, const char *active_path);           /* laco principal */
/* resolucao em uso (0 = nenhuma). Troca o arquivo ativo se preciso. in_use = o LSFG 4 esta ligado: nao mexe. */
void cfx_packs_output(uint32_t w, uint32_t h, int in_use);
/* "auto" ou o nome. NULL = aceito, senao o motivo. Qualquer thread. */
const char *cfx_packs_choose(const char *name, int in_use);
void cfx_packs_json(char *dst, size_t cap);
#endif
