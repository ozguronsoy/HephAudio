#!/usr/bin/env python3
"""Builds FFmpeg as shared libraries for Android and installs them into
dependencies/ffmpeg/build/android-<abi>, where dependencies/ffmpeg/CMakeLists.txt finds them.

Requires git and the Android NDK. Works on Linux, macOS, and Windows.
"""

import argparse
import os
import shlex
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ARCHS = {"arm64-v8a": "aarch64", "x86_64": "x86_64"}
ROOT_DIR = Path(__file__).resolve().parent.parent


def find_ndk_bin(ndk, pattern):
    matches = sorted(ndk.glob(pattern))
    if not matches:
        sys.exit(f"{pattern} not found in the NDK: {ndk}")
    return str(matches[0])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--abi", choices=ARCHS, default="arm64-v8a", help="target ABI (default: %(default)s)")
    parser.add_argument("--api", type=int, default=23, help="minimum Android API level (default: %(default)s)")
    parser.add_argument("--tag", default="n8.1.4", help="FFmpeg git tag to build (default: %(default)s)")
    parser.add_argument(
        "--ndk",
        type=Path,
        default=os.environ.get("ANDROID_NDK_HOME") or os.environ.get("ANDROID_NDK_ROOT"),
        help="path to the Android NDK (default: ANDROID_NDK_HOME or ANDROID_NDK_ROOT)",
    )
    parser.add_argument(
        "--disable-x86asm", action="store_true", help="build for x86_64 without nasm (slower, no SIMD)"
    )
    args = parser.parse_args()

    if not args.ndk or not args.ndk.is_dir():
        sys.exit("Android NDK not found. Pass its path with --ndk, or set ANDROID_NDK_HOME.")
    if not shutil.which("git"):
        sys.exit("Required tool not found: git")
    if args.abi == "x86_64" and not args.disable_x86asm and not shutil.which("nasm"):
        sys.exit("Required tool not found: nasm. Install it, or pass --disable-x86asm.")

    bash = "bash"
    if os.name == "nt":
        # "bash" may start WSL on Windows, so use the one that comes with Git.
        exec_path = subprocess.run(["git", "--exec-path"], check=True, capture_output=True, text=True).stdout.strip()
        bash = str(Path(exec_path).parents[2] / "bin" / "bash.exe")

    ndk = args.ndk.resolve()
    arch = ARCHS[args.abi]
    install_dir = ROOT_DIR / "dependencies" / "ffmpeg" / "build" / f"android-{args.abi}"

    # The NDK also comes with make.
    env = os.environ.copy()
    env["PATH"] = os.pathsep.join(
        [
            find_ndk_bin(ndk, "toolchains/llvm/prebuilt/*/bin"),
            find_ndk_bin(ndk, "prebuilt/*/bin"),
            env["PATH"],
        ]
    )

    cc = f"clang --target={arch}-linux-android{args.api}"
    configure = [
        "./configure",
        "--prefix=/",
        "--enable-cross-compile",
        "--target-os=android",
        f"--arch={arch}",
        f"--cc={cc}",
        # Required by configure, but this build has no host tools.
        f"--host-cc={cc}",
        "--cross-prefix=llvm-",
        "--enable-shared",
        "--disable-static",
        "--enable-small",
        "--disable-programs",
        "--disable-doc",
        "--disable-debug",
        "--disable-avdevice",
        "--disable-avfilter",
        "--disable-swscale",
        "--disable-vulkan",
        # Android 15 and later can use 16 KB pages.
        "--extra-ldflags=-Wl,-z,max-page-size=16384",
    ]
    if args.disable_x86asm:
        configure.append("--disable-x86asm")

    with tempfile.TemporaryDirectory(prefix="ffmpeg-", ignore_cleanup_errors=True) as work_dir:
        src_dir = Path(work_dir) / "ffmpeg"

        print(f"Cloning FFmpeg {args.tag} into {src_dir}", flush=True)
        subprocess.run(
            ["git", "clone", "--quiet", "--depth", "1", "--branch", args.tag]
            + ["-c", "core.autocrlf=false", "-c", "advice.detachedHead=false"]
            + ["https://git.ffmpeg.org/ffmpeg.git", str(src_dir)],
            check=True,
        )

        if os.name == "nt":
            # The object list is too long for a command line on Windows, so let make write it to the file.
            library_mak = src_dir / "ffbuild" / "library.mak"
            rules = library_mak.read_text()
            rules = rules.replace("$(Q)echo $$(filter %.o,$$^) > $$@.objs", "$$(file >$$@.objs,$$(filter %.o,$$^))")
            library_mak.write_text(rules, newline="\n")

        print(f"Building FFmpeg for {args.abi}, API level {args.api}+", flush=True)
        for command in (configure, ["make", f"-j{os.cpu_count()}"], ["make", "install", "DESTDIR=install"]):
            subprocess.run([bash, "-c", shlex.join(command)], cwd=src_dir, env=env, check=True)

        shutil.rmtree(install_dir, ignore_errors=True)
        shutil.copytree(src_dir / "install", install_dir)

    print(f"Done. FFmpeg is installed to {install_dir}")
