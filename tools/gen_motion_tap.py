#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Gera src/loader/cfx_tap.h a partir de tools/motion_tap.c (clang). Uso: gen_motion_tap.py <8 bytes do jogo na chamada>
import os, struct, subprocess, sys, tempfile
CALL, ORIG, CAVE, END, DATA = 0x77F0E3B, 0x20AAE0, 0x87E7C00, 0x87E8000, 0xBB87200
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def build():
    cc = os.environ.get("TAP_CC", "clang-18"); oc = os.environ.get("TAP_OBJCOPY", "/usr/lib/llvm-18/bin/llvm-objcopy")
    with tempfile.TemporaryDirectory() as d:
        subprocess.check_call([cc, "--target=x86_64-unknown-linux-gnu", "-c", "-Os", "-std=c11", "-Wall", "-Wextra", "-Werror", "-ffreestanding", "-fno-builtin", "-fno-pic",
            "-fno-stack-protector", "-fcf-protection=none", "-fno-asynchronous-unwind-tables", "-fno-vectorize", "-fno-slp-vectorize", "-mno-red-zone",
            "-mno-sse", "-I" + R + "/include", "-I" + R + "/src", "-o", d + "/t.o", R + "/tools/motion_tap.c"])
        rel = subprocess.check_output(["readelf", "-rW", d + "/t.o"], text=True)
        assert "There are no relocations" in rel, rel
        syms = subprocess.check_output(["readelf", "-sW", d + "/t.o"], text=True)
        assert any(l.split()[-1] == "tap" and int(l.split()[1], 16) == 0 for l in syms.splitlines() if l.strip().endswith("tap")), syms
        subprocess.check_call([oc, "-O", "binary", "-j", ".text", d + "/t.o", d + "/t.bin"])
        body = open(d + "/t.bin", "rb").read()
    # rdx = dados, rcx = funcao original (a chamada do jogo so usa rdi e rsi); segue direto para tap()
    head = b"\x48\x8d\x15" + struct.pack("<i", DATA - (CAVE + 7)) + b"\x48\x8d\x0d" + struct.pack("<i", ORIG - (CAVE + 14)) + b"\x66\x90"
    b = head + body
    b += b"\xcc" * (-len(b) % 8)
    assert CAVE + len(b) <= END
    return b
if __name__ == "__main__":
    b = build(); at = CALL & ~7
    was = bytes.fromhex(sys.argv[1]); o = CALL - at
    assert len(was) == 8 and was[o] == 0xE8 and struct.unpack_from("<i", was, o + 1)[0] == ORIG - CALL - 5
    now = was[:o + 1] + struct.pack("<i", CAVE - CALL - 5) + was[o + 5:]
    h = lambda x: ",".join("0x%02x" % c for c in x)
    print("/* gerado por tools/gen_motion_tap.py - SPDX-License-Identifier: GPL-3.0-or-later */")
    print("#define TAP_CALL 0x%xu\n#define TAP_CAVE 0x%xu\n#define TAP_DATA 0x%xu\n#define TAP_LEN %du" % (at, CAVE, DATA, len(b)))
    print("static const uint8_t tap_was[8] = {%s};\nstatic const uint8_t tap_now[8] = {%s};" % (h(was), h(now)))
    print("static const uint8_t tap_code[TAP_LEN] = {")
    for i in range(0, len(b), 16): print("    " + h(b[i:i + 16]) + ",")
    print("};")
