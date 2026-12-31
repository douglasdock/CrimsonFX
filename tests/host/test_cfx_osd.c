/* CrimsonFX 06: painel na TV, texto, configuracao e barreiras dentro do bloco do LSFG 4 */
#include "gpu/cfx_osd.h"
#include "gpu/flip_pacer.h"
#include "gpu/gpu_internal.h"
#include "loader/cfx_hw.h"
#include "core/core_internal.h"
#include "ps5vk/ps5vk_opti.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { printf("FALHOU linha %d: %s\n", __LINE__, #x); return 1; } } while (0)
static void barrier(uint32_t *d, uint32_t v) {
    memset(d, 0, 68); d[0] = OPTI_PS5VK_RELEASE_MEM_HDR; d[1] = OPTI_PS5VK_BARRIER_EOP_FULL_WORD; d[2] = OPTI_PS5VK_BARRIER_DATA_SEL;
    d[3] = d[10] = 0x1234; d[5] = d[12] = v; d[8] = OPTI_PS5VK_WAIT_REG_MEM64_HDR; d[9] = OPTI_PS5VK_WAIT_GEQUAL_PFP;
}
int main(void) {
    static const uint32_t res[3][2] = {{1920, 1080}, {2560, 1440}, {3840, 2160}};
    static uint8_t pix[1600 * 96];
    char big[64], t[64];
    uint32_t h[8];
    memset(big, '8', sizeof big); big[42] = 0;          /* mais comprido que qualquer linha real */
    for (int r = 0; r < 3; r++) for (uint32_t c = 1; c <= 4; c++) for (int b = 0; b < 2; b++) {
        cfx_osd_raster(big, res[r][0], res[r][1], c, b, h, pix, sizeof pix);
        CHECK(h[0] > 200 && h[0] <= 1600 && h[1] <= 96 && h[2] + h[0] < res[r][0] && h[3] + h[1] < res[r][1]);
        CHECK((h[2] < res[r][0] / 4) == (c == 1 || c == 3) || h[0] > res[r][0] / 2); CHECK((h[3] < res[r][1] / 2) == (c <= 2));
    }
    memset(big, '8', sizeof big);
    cfx_osd_raster(big, 1920, 1080, 1, 1, h, pix, sizeof pix);     /* sem fim de texto: nao estoura */
    cfx_osd_raster("", 1920, 1080, 1, 0, h, pix, sizeof pix); CHECK(!h[0]);
    cfx_osd_raster("60", 64, 36, 1, 0, h, pix, sizeof pix);
    cfx_osd_raster("60", 3840, 2160, 1, 0, h, pix, 100); CHECK(!h[0]);
    CHECK(!cfx_osd_create(NULL) && !cfx_osd_tail(NULL, NULL, 0, 0, 0, 0, NULL, NULL, 0)); cfx_osd_draw(NULL, 1920, 1080, 1, 0); cfx_osd_destroy(NULL);
    /* texto */
    cfx_hw_reset_for_test();
    cfx_hw_osd(t, sizeof t, 1, 29.97f, 29.6f, 1440); CHECK(!strcmp(t, " 60 FPS (30+30)"));
    cfx_hw_osd(t, sizeof t, 1, 51.2f, 0.f, 1440); CHECK(!strcmp(t, " 51 FPS"));
    cfx_hw_osd(t, sizeof t, 7, 30.f, 30.f, 2160); CHECK(!strcmp(t, " 60 FPS (30+30)  CPU 0\x7f SoC 0\x7f  2160p"));
    cfx_hw_osd(t, sizeof t, 4, 1e9f, -5.f, 1080); CHECK(!strcmp(t, "1080p"));
    /* configuracao: nasce desligado, valores ruins voltam ao padrao, sobrevive a gravar e ler */
    OptiConfig a, b; static char ini[16384];
    opti_config_init_defaults(&a); opti_config_clamp(&a); CHECK(!a.cfx_osd && !a.cfx_edge && a.cfx_osd_items == 3);
    a.cfx_osd = 9; a.cfx_osd_items = 99; a.cfx_edge = 7; opti_config_clamp(&a); CHECK(!a.cfx_osd && a.cfx_osd_items == 3 && !a.cfx_edge);
    a.cfx_osd = 4; a.cfx_osd_items = 5; a.cfx_edge = a.cfx_osd_big = 1; a.fg_mode = OPTI_FG_FSR3;
    CHECK(opti_config_serialize_ini(&a, ini, sizeof ini) > 0); opti_config_init_defaults(&b); CHECK(opti_config_parse_ini(ini, strlen(ini), &b) >= 0);
    CHECK(b.cfx_osd == 4 && b.cfx_osd_items == 5 && b.cfx_edge && b.cfx_osd_big);
    opti_config_reset_for_start(&b); CHECK(!b.cfx_osd && b.cfx_edge);
    /* ligar o painel ou o polimento refaz o bloco; canto e tamanho nao */
    b = a; const uint32_t k = opti_gpu_fg_compute_cfg_hash(NULL, &a, 0);
    b.cfx_osd = 1; b.cfx_osd_big = 0; CHECK(opti_gpu_fg_compute_cfg_hash(NULL, &b, 0) == k);
    b.cfx_osd = 0; CHECK(opti_gpu_fg_compute_cfg_hash(NULL, &b, 0) != k); b = a; b.cfx_edge = 0; CHECK(opti_gpu_fg_compute_cfg_hash(NULL, &b, 0) != k);
    /* bloco do LSFG 4: a barreira do grafo fica intacta; a do painel e trocada e marcada */
    OptiFlipPacer *p = calloc(1, sizeof *p); static uint32_t w[200];
    for (int i = 0; i < 200; i++) w[i] = OPTI_PS5VK_PKT3_NOP1;
    barrier(w + 40, 7); barrier(w + 100, 1);
    for (int on = 0; on < 2; on++) {
        p->cfx_tail_at = on ? 100 : 0;
        CHECK(opti_flip_pacer_set_swap_fg_slot_real_ex(p, 0, 0, 1, 2, -1, -1, w, 200, 1, 1));
        CHECK(p->swap_fg_barrier_count[0][0] == 1u + on);
        const uint32_t *d = p->lsfg_fg_words, head = p->swap_fg_word_count[0][0] - 200u;   /* host: carimbo de tempo no fim entra na conta */
        uint32_t g = 0; while (g < head + 60 && !(d[g + 40] == w[40] && d[g + 45] == 7)) g++;
        CHECK(d[g + 43] == 0x1234);
        if (on) { CHECK(p->swap_fg_barrier_offs[0][0][1] == g + 100); CHECK(d[g + 103] != 0x1234 && d[g + 103] == d[g + 110]); }
        else CHECK(d[g + 103] == 0x1234);
    }
    free(p->lsfg_fg_words); free(p);
    puts("PASS: cfx_osd (painel, texto, configuracao, barreiras)");
    return 0;
}
