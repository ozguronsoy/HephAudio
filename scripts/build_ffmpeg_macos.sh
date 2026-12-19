#!/usr/bin/env bash
# Builds FFmpeg as shared libraries for macOS and installs them into
# dependencies/ffmpeg/build/macos, where dependencies/ffmpeg/CMakeLists.txt finds them.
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
PREFIX_DIR="${ROOT_DIR}/dependencies/ffmpeg/build/macos"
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
rm -rf "${PREFIX_DIR}"
make install

echo "Done. FFmpeg is installed to ${PREFIX_DIR}"
