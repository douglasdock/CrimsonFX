// SPDX-License-Identifier: GPL-3.0-or-later
// CrimsonFX 11: MOTION. Metodo do ps5-mvfg / FGNG (Sword e colaboradores, GPL-3.0), reescrito para o Crimson Desert.
// Referencia: https://github.com/Swordpdf/ps5-fgng (shaders/motion) e pbz-fg, de newHeath.
// B(x) = A(x + m): m em pontos do render, do quadro novo (B) para o antigo (A). Profundidade invertida: maior = mais perto.
layout(push_constant) uniform CfxPc {
    uint  out_wh;
    uint  rnd_wh;
    uint  flags;     // 1 = proteger HUD, 8 = HDR PQ
    float t;
    float sx;
    float sy;
    float near;
    uint  pad;
} pc;
ivec2 rsize() { return ivec2(int(pc.rnd_wh & 0xFFFFu), int(pc.rnd_wh >> 16u)); }
uint  cell(ivec2 q, ivec2 n) { return uint(q.y * n.x + q.x); }
float metres(float d) { return pc.near / max(d, pc.near * 1e-5); }
