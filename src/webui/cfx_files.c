/* SPDX-License-Identifier: GPL-3.0-or-later - CrimsonFX: pastas proprias, 5 arquivos no maximo e o pacote do LSFG 4. */
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "webui/cfx_files.h"

/* nome.ext vira nome.1.ext, 1 vira 2 ... o quinto e apagado: ficam o atual e 4 antigos */
void cfx_keep5(const char *dir, const char *name, const char *ext) {
    char a[700], b[700];
    snprintf(a, sizeof a, "%s/%s.4.%s", dir, name, ext);
    (void)remove(a);
    for (int i = 3; i >= 0; i--) {
        if (i) snprintf(a, sizeof a, "%s/%s.%d.%s", dir, name, i, ext);
        else snprintf(a, sizeof a, "%s/%s.%s", dir, name, ext);
        snprintf(b, sizeof b, "%s/%s.%d.%s", dir, name, i + 1, ext);
        (void)rename(a, b);
    }
}
/* so letras, numeros, espaco e . _ - ( ): nada que saia da pasta ou quebre o JSON */
int cfx_name_ok(const char *s) {
    const size_t n = strlen(s);
    if (n < 5 || n > 60 || s[0] == '.' || strcmp(s + n - 4, ".ngp")) return 0;
    return strspn(s, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 ._-()") == n;
}
/* grava com outro nome e troca no fim; o jogo le com outro usuario, por isso 0666 */
int cfx_copy_file(const char *src, const char *dst) {
    static char buf[65536];
    char tmp[720];
    size_t n;
    int bad;
    FILE *i, *o;
    if (snprintf(tmp, sizeof tmp, "%s.part", dst) >= (int)sizeof tmp || !(i = fopen(src, "rb"))) return -1;
    if (!(o = fopen(tmp, "wb"))) { fclose(i); return -1; }
    while ((n = fread(buf, 1, sizeof buf, i)) > 0 && fwrite(buf, 1, n, o) == n) {}
    bad = ferror(i) || ferror(o);
    fclose(i);
    if (fclose(o)) bad = 1;
    (void)chmod(tmp, 0666);
    if (bad || rename(tmp, dst)) { (void)remove(tmp); return -1; }
    return 0;
}
/* envio pela pagina, em partes seguidas; o nome definitivo vem do conteudo, na varredura. 0 = ok */
int cfx_pack_put(const char *dir, size_t off, const char *data, size_t len, int last) {
    char tmp[700], dst[700];
    struct stat st;
    FILE *f;
    int bad;
    if (!data || !len || off + len > 640u * 1024u) return -1;
    snprintf(tmp, sizeof tmp, "%s/upload.part", dir);
    snprintf(dst, sizeof dst, "%s/incoming.ngp", dir);
    if (off && (stat(tmp, &st) != 0 || (size_t)st.st_size != off)) return -1;
    if (!(f = fopen(tmp, off ? "ab" : "wb"))) return -1;
    bad = fwrite(data, 1, len, f) != len;
    if (fclose(f)) bad = 1;
    if (!bad && last) { (void)chmod(tmp, 0666); bad = rename(tmp, dst) != 0; }
    if (bad) (void)remove(tmp);
    return bad ? -1 : 0;
}
/* guia para quem nunca usou; nao troca um arquivo que ja existe */
void cfx_pack_readme(const char *dir) {
    char p[700];
    struct stat st;
    if (snprintf(p, sizeof p, "%s/README.txt", dir) >= (int)sizeof p || stat(p, &st) == 0) return;
    FILE *f = fopen(p, "w");
    if (!f) return;
    fputs("CrimsonFX - LSFG 4 files\n\n"
          "Put your own .ngp files here. Any name works: CrimsonFX reads the size from the file itself.\n"
          "You can keep several, for example one for 4K and one for 1440p.\n"
          "You can also send them from the CrimsonFX page.\n\n"
          "You make these files yourself, from your own copy of Lossless Scaling, with ps5-fgng:\n"
          "https://github.com/Swordpdf/ps5-fgng\n"
          "Pack sizes accepted: 1080p, 1440p and 4K. CrimsonFX plays at 1440p or 4K.\n"
          "Do not share these files. Everything else in CrimsonFX works without them.\n", f);
    fclose(f);
}
