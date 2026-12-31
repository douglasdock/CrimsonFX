#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Build the PS5 payload; never substitute a host binary or stub.
set -euo pipefail
cd "$(dirname "$0")/.."
if [[ $# -gt 1 || ( $# -eq 1 && "$1" != "--setup" ) ]]; then
    echo "Usage: bash scripts/build_crimsonfx08.sh [--setup]" >&2
    exit 2
fi
export LLVM_CONFIG="${LLVM_CONFIG:-/usr/lib/llvm-18/bin/llvm-config}"
export PATH="/usr/lib/llvm-18/bin:$PATH"
export PS5_PAYLOAD_SDK="${PS5_PAYLOAD_SDK:-$PWD/.toolchain/ps5-payload-sdk}"
export GPU_DEPS_DIR="${GPU_DEPS_DIR:-$PWD/.toolchain/gpu-deps}"
if [[ "${1:-}" == "--setup" ]]; then
    bash scripts/setup_ps5_sdk.sh
    CXX=clang++-18 bash scripts/fetch_gpu_deps.sh
fi
[[ -x "$PS5_PAYLOAD_SDK/bin/prospero-clang" ]] || { echo "PS5 SDK missing. Use --setup." >&2; exit 1; }
[[ -f "$GPU_DEPS_DIR/driver/lib/libps5vk.ps5.a" ]] || { echo "GPU dependencies missing. Use --setup." >&2; exit 1; }
rm -f dist/CrimsonFX_08_1.elf dist/CrimsonFX_08_1.sha256
bash scripts/build_shaders.sh
make check-embed
make ps5 GIT_SHA=crimsonfx08.1
bash scripts/check_elf.sh dist/prism5.elf --require-gpu-module
cp dist/prism5.elf dist/CrimsonFX_08_1.elf
(cd dist && sha256sum CrimsonFX_08_1.elf > CrimsonFX_08_1.sha256)
echo "Built dist/CrimsonFX_08_1.elf"
