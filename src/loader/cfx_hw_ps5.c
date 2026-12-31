/* SPDX-License-Identifier: GPL-3.0-or-later
 * CrimsonFX: acesso aos sensores e a ventoinha no PS5. Chamadas tiradas do PrefBar (c) 2026 X1NONs, GPL-3.0-or-later. */
#include "loader/cfx_hw.h"
#ifndef __PROSPERO__
const CfxHwOps *cfx_hw_ps5_ops(void) { return NULL; }
#else
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include "core/core_internal.h"
#include "loader/loader_internal.h"
#ifndef O_DIRECT
#define O_DIRECT 0x00010000   /* fcntl.h do SDK, escondido pelo modo POSIX */
#endif
extern int sceKernelGetCpuTemperature(int *) __attribute__((weak));
extern int sceKernelGetSocSensorTemperature(int, int *) __attribute__((weak));

static int ps5_flips(uint64_t w[CFX_WORDS]) {
    static int fd = -1, sign;
    struct { uint64_t selector, mask, output, reserved[3]; } a;   /* 0x30 bytes */
    unsigned char out[0x100];
    if (fd < 0 && (fd = open("/dev/dce", O_RDWR)) < 0) return -1;
    for (int t = 0; t < 2; t++) {
        memset(&a, 0, sizeof a);
        memset(out, 0, sizeof out);
        a.selector = 0x10000000AULL;
        a.mask = 0x8000000000ULL;
        a.output = (uint64_t)(uintptr_t)out;
        if (ioctl(fd, sign ? 0xFFFFFFFF80308217UL : 0x80308217UL, &a) >= 0) { memcpy(w, out, CFX_WORDS * 8u); return 0; }
        if (errno != EINVAL || sign) break;
        sign = 1;
    }
    close(fd);
    fd = -1;
    return -1;
}
static int ps5_temps(int *cpu, int *soc) {
    if (sceKernelGetCpuTemperature) (void)sceKernelGetCpuTemperature(cpu);
    if (sceKernelGetSocSensorTemperature) (void)sceKernelGetSocSensorTemperature(0, soc);
    return 0;
}
static int fan_io(unsigned long req, uint8_t *r) {
    uint8_t b[64] = {0};
    const int fd = open("/dev/icc_fan", O_RDWR | O_DIRECT);
    if (fd < 0) return -1;
    memcpy(b, r, CFX_FAN_BYTES);
    const int rc = ioctl(fd, req, b);
    close(fd);
    memcpy(r, b, CFX_FAN_BYTES);
    return rc < 0 ? -1 : 0;
}
static int ps5_fan_get(uint8_t r[CFX_FAN_BYTES]) { memset(r, 0, CFX_FAN_BYTES); return fan_io(0xC01C8F08UL, r); }
static int ps5_fan_set(const uint8_t r[CFX_FAN_BYTES]) { uint8_t t[CFX_FAN_BYTES]; memcpy(t, r, sizeof t); return fan_io(0xC01C8F07UL, t); }
static void ps5_log(const char *m) { opti_core_logf(OPTI_LOG_INFO, "console", "%s", m); }
static void ps5_say(const char *m) { ps5_log(m); opti_loader_notify("CrimsonFX: %s", cfx_tr(m)); }
const CfxHwOps *cfx_hw_ps5_ops(void) {
    static const CfxHwOps o = {ps5_flips, ps5_temps, ps5_fan_get, ps5_fan_set, ps5_log, ps5_say};
    return &o;
}
#endif
