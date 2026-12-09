#!/usr/bin/env bash
# Builds FFmpeg as shared libraries for macOS and installs them into
# dependencies/ffmpeg, where CMakeLists.txt expects them.
#
# Usage: scripts/build_ffmpeg_macos.sh
# Optional environment variables:
#   FFMPEG_TAG  FFmpeg git tag to build (default: n7.1)
#   ARCH        target architecture: arm64 or x86_64 (default: uname -m)
#   MIN_MACOS   minimum macOS version (default: 11.0)
#   WORK_DIR    scratch directory for the build (default: a new temp dir)
#   DISABLE_X86ASM  set to 1 to build without nasm/yasm (slower, no SIMD)

set -euo pipefail

FFMPEG_TAG="${FFMPEG_TAG:-n7.1}"
ARCH="${ARCH:-$(uname -m)}"
MIN_MACOS="${MIN_MACOS:-11.0}"
DISABLE_X86ASM="${DISABLE_X86ASM:-0}"
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT_DIR="${ROOT_DIR}/dependencies/ffmpeg"
WORK_DIR="${WORK_DIR:-$(mktemp -d)}"

if [[ "$(uname -s)" != "Darwin" ]]; then
    echo "This script must be run on macOS." >&2
    exit 1
fi

for tool in git make clang; do
    if ! command -v "${tool}" >/dev/null 2>&1; then
        echo "Required tool not found: ${tool}" >&2
        exit 1
    fi
done

SRC_DIR="${WORK_DIR}/ffmpeg"
PREFIX_DIR="${WORK_DIR}/install"

echo "Cloning FFmpeg ${FFMPEG_TAG} into ${SRC_DIR}"
git clone --depth 1 --branch "${FFMPEG_TAG}" https://git.ffmpeg.org/ffmpeg.git "${SRC_DIR}"

cd "${SRC_DIR}"
ASM_FLAGS=()
if [[ "${DISABLE_X86ASM}" == "1" ]]; then
    ASM_FLAGS+=(--disable-x86asm)
fi

echo "Configuring FFmpeg for ${ARCH}, macOS ${MIN_MACOS}+"
./configure \
    --prefix="${PREFIX_DIR}" \
    --arch="${ARCH}" \
    --cc=clang \
    ${ASM_FLAGS[@]+"${ASM_FLAGS[@]}"} \
    --enable-shared \
    --disable-static \
    --enable-pic \
    --disable-programs \
    --disable-doc \
    --disable-debug \
    --install-name-dir='@rpath' \
    --extra-cflags="-mmacosx-version-min=${MIN_MACOS}" \
    --extra-ldflags="-mmacosx-version-min=${MIN_MACOS}"

echo "Building FFmpeg"
make -j"$(sysctl -n hw.ncpu)"
make install

echo "Copying libraries into ${OUT_DIR}/lib/macos"
rm -rf "${OUT_DIR}/lib/macos"
mkdir -p "${OUT_DIR}/lib/macos"
cp -P "${PREFIX_DIR}/lib/"libav*.dylib "${PREFIX_DIR}/lib/"libsw*.dylib "${OUT_DIR}/lib/macos/"

# CMakeLists.txt links the macOS libraries under .so names, so add those as
# symlinks to the .dylib files.
for lib in "${OUT_DIR}/lib/macos/"*.dylib; do
    base="$(basename "${lib}" .dylib)"
    ln -sf "$(basename "${lib}")" "${OUT_DIR}/lib/macos/${base}.so"
done

# Headers in dependencies/ffmpeg/include are tracked in git and are left unchanged.
echo "Done. Libraries are in ${OUT_DIR}/lib/macos"
