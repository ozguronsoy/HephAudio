#!/usr/bin/env python3
"""Builds FFmpeg as shared libraries and installs them into dependencies/ffmpeg/build,
where dependencies/ffmpeg/CMakeLists.txt finds them.

Requires git, and nasm when building for x86_64.
Android: also requires the NDK. Can be built on Linux, macOS, and Windows.
Linux and macOS: also require make and a C compiler. Builds for the architecture of the computer.
"""

import argparse
import os
import platform
import shlex
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parent.parent
ANDROID_ARCHS = {"arm64-v8a": "aarch64", "x86_64": "x86_64"}
HOSTS = {"linux": "Linux", "macos": "Darwin"}

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--platform", choices=["android", "linux", "macos"], required=True)
    parser.add_argument("--tag", default="n8.1.4", help="FFmpeg git tag to build (default: %(default)s)")
    parser.add_argument(
        "--disable-x86asm", action="store_true", help="build for x86_64 without nasm (slower, no SIMD)"
    )
    parser.add_argument("--abi", choices=ANDROID_ARCHS, default="arm64-v8a", help="Android ABI (default: %(default)s)")
    parser.add_argument("--api", type=int, default=23, help="minimum Android API level (default: %(default)s)")
    parser.add_argument(
        "--ndk",
        type=Path,
        default=os.environ.get("ANDROID_NDK_HOME") or os.environ.get("ANDROID_NDK_ROOT"),
        help="path to the Android NDK (default: ANDROID_NDK_HOME or ANDROID_NDK_ROOT)",
    )
    parser.add_argument("--min-macos", default="11.0", help="minimum macOS version (default: %(default)s)")
    args = parser.parse_args()

    bash = "bash"
    env = os.environ.copy()
    arch = platform.machine()
    install_dir = ROOT_DIR / "dependencies" / "ffmpeg" / "build" / args.platform
    configure = [
        "./configure",
        "--prefix=/",
        "--enable-shared",
        "--disable-static",
        "--disable-programs",
        "--disable-doc",
        "--disable-debug",
        "--disable-avdevice",
        "--disable-avfilter",
        "--disable-swscale",
        "--disable-vulkan",
    ]

    if args.platform == "android":
        if not args.ndk or not args.ndk.is_dir():
            sys.exit("Android NDK not found. Pass its path with --ndk, or set ANDROID_NDK_HOME.")

        # The NDK also comes with make.
        for pattern in ("prebuilt/*/bin", "toolchains/llvm/prebuilt/*/bin"):
            bin_dir = next(args.ndk.resolve().glob(pattern), None)
            if not bin_dir:
                sys.exit(f"{pattern} not found in the NDK: {args.ndk}")
            env["PATH"] = f"{bin_dir}{os.pathsep}{env['PATH']}"

        arch = ANDROID_ARCHS[args.abi]
        install_dir = install_dir.with_name(f"android-{args.abi}")
        cc = f"clang --target={arch}-linux-android{args.api}"
        configure += [
            "--enable-cross-compile",
            "--target-os=android",
            f"--arch={arch}",
            f"--cc={cc}",
            # Required by configure, but this build has no host tools.
            f"--host-cc={cc}",
            "--cross-prefix=llvm-",
            "--enable-small",
            # Android 15 and later can use 16 KB pages.
            "--extra-ldflags=-Wl,-z,max-page-size=16384",
        ]
    elif platform.system() != HOSTS[args.platform]:
        sys.exit(f"FFmpeg for {args.platform} can only be built on {args.platform}.")
    elif args.platform == "macos":
        configure += [
            "--cc=clang",
            "--install-name-dir=@rpath",
            f"--extra-cflags=-mmacosx-version-min={args.min_macos}",
            f"--extra-ldflags=-mmacosx-version-min={args.min_macos}",
        ]

    if args.disable_x86asm:
        configure.append("--disable-x86asm")
    elif arch == "x86_64" and not shutil.which("nasm"):
        sys.exit("Required tool not found: nasm. Install it, or pass --disable-x86asm.")

    for tool in ("git", "make"):
        if not shutil.which(tool, path=env["PATH"]):
            sys.exit(f"Required tool not found: {tool}")

    if os.name == "nt":
        # "bash" may start WSL on Windows, so use the one that comes with Git.
        exec_path = subprocess.run(["git", "--exec-path"], check=True, capture_output=True, text=True).stdout.strip()
        bash = str(Path(exec_path).parents[2] / "bin" / "bash.exe")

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

        print(f"Building FFmpeg for {args.platform} ({arch})", flush=True)
        for command in (configure, ["make", f"-j{os.cpu_count()}"], ["make", "install", "DESTDIR=install"]):
            subprocess.run([bash, "-c", shlex.join(command)], cwd=src_dir, env=env, check=True)

        shutil.rmtree(install_dir, ignore_errors=True)
        shutil.copytree(src_dir / "install", install_dir, symlinks=True)
        shutil.copy(src_dir / "COPYING.LGPLv2.1", install_dir / "LICENSE.txt")

    print(f"Done. FFmpeg is installed to {install_dir}")
