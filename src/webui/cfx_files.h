/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef CFX_FILES_H
#define CFX_FILES_H
#include <stddef.h>
void cfx_keep5(const char *dir, const char *name, const char *ext);
void cfx_pack_readme(const char *dir);
int  cfx_name_ok(const char *name);
int  cfx_copy_file(const char *src, const char *dst);
int  cfx_pack_put(const char *dir, size_t off, const char *data, size_t len, int last);
#endif
