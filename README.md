# HephAudio [![Static Badge](https://img.shields.io/badge/License-LGPL%20v2.1-blue)](https://github.com/ozguronsoy/HephAudio/blob/master/LICENSE.md) [![GitHub Release](https://img.shields.io/github/v/release/ozguronsoy/HephAudio)](https://github.com/ozguronsoy/HephAudio/releases/)

[![GitHub Pages](https://github.com/ozguronsoy/HephAudio/actions/workflows/github_pages.yml/badge.svg)](https://github.com/ozguronsoy/HephAudio/actions/workflows/github_pages.yml)
[![Test](https://github.com/ozguronsoy/HephAudio/actions/workflows/test.yml/badge.svg?branch=master)](https://github.com/ozguronsoy/HephAudio/actions/workflows/test.yml)

- [Setup](#setup)<br>
	- [Install Dependencies](#install-dependencies)<br>
	- [CMake](#cmake)<br>
- Getting Started<br>
	- [Playing Files](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/PlayingFiles.md)<br>
	- [Recording](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/Recording.md)<br>
	- [Device Enumeration](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/DeviceEnumeration.md)<br>
	- [Audio Effects](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/Effects.md)<br>
	- [Handling Exceptions](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/HandlingExceptions.md)<br>
- [Documentation](https://ozguronsoy.github.io/HephAudio/)<br>
- [Examples](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples)<br>
- [Contributing](#contributing)<br>

## Introduction
HephAudio is a cross-platform audio library that provides:<br>
- Playing and recording audio in Windows, Linux, Android, iOS, and macOS.<br>
- Audio device enumeration and selection.<br>
- Encoding, decoding, and transcoding audio files via [FFmpeg](https://ffmpeg.org/).<br>
- FFT for frequency analysis of the audio signals.<br>
- Spatialization via HRTF.<br>
- Easy to use sound effects and filters.<br>

## Setup

### Install Dependencies

- Install [CMake](https://cmake.org/download/) 3.28.0 or higher.<br>
- Install **ALSA** development library for **Linux**.<br>

CMake gets [FFmpeg](https://github.com/FFmpeg/FFmpeg) and [libmysofa](https://github.com/hoene/libmysofa) for you while configuring:<br>
- **FFmpeg:** uses the one installed in your system if it's 6.0 or higher, otherwise downloads a [prebuilt](https://github.com/BtbN/FFmpeg-Builds) one for **Windows** and **Linux**. There is no prebuilt one for **macOS** and **Android**; install it yourself or build it with ``scripts/build_ffmpeg.py``.<br>
- **libmysofa:** downloaded and built together with HephAudio.<br>

### CMake

#### Options

- ``-DENABLE_STATIC=On``: creates the static library.<br>
- ``-DENABLE_SHARED=On``: creates the shared library. Used instead of the static one if both are on.<br>
- ``-DENABLE_TESTS=On``: builds the tests.<br>
- ``-DHEPHAUDIO_BUILD_DIR=<path>``: folder that ``cmake --install`` copies the libraries, headers, and DLLs to. HephAudio's own folder by default.<br>
- ``-DENABLE_SYSTEM_FFMPEG=Off``: ignores the FFmpeg installed in the system.<br>
- ``-DFFMPEG_ROOT=<path>``: folder of the FFmpeg to use, if it's not in one of the default locations.<br>
- ``-DBUILD_FFMPEG=On``: builds FFmpeg if it's not found and there is no prebuilt one (**macOS** and **Android**). Requires Python 3.10 or higher.<br>

#### Add via FetchContent

CMake downloads HephAudio while configuring your project.

```cmake
cmake_minimum_required(VERSION 3.28)

project(my_application)

include(FetchContent)
FetchContent_Declare(
    HephAudio
    GIT_REPOSITORY https://github.com/ozguronsoy/HephAudio.git
    GIT_TAG v4.0.0
)

set(ENABLE_STATIC On) # or ENABLE_SHARED
FetchContent_MakeAvailable(HephAudio)

add_executable(my_application main.cpp)
target_link_libraries(my_application PRIVATE HephAudio)
```

#### Add via Subdirectory

Add the repo into your project, for example to ``dependencies/HephAudio``, then add that folder.

```cmake
cmake_minimum_required(VERSION 3.28)

project(my_application)

set(ENABLE_STATIC On) # or ENABLE_SHARED
add_subdirectory(dependencies/HephAudio)

add_executable(my_application main.cpp)
target_link_libraries(my_application PRIVATE HephAudio)
```

> [!NOTE]
> On **Windows**, the DLLs must be in the same folder as your executable. Set ``HEPHAUDIO_BUILD_DIR`` to that folder, and run ``cmake --install`` after building to copy them.

> [!TIP]
> To print HephAudio's logs to the console, add ``add_compile_definitions(HEPHAUDIO_INFO_LOGGING)`` before adding HephAudio.

## Contributing

### Build

```
cmake -S . -B build -DENABLE_STATIC=On -DENABLE_TESTS=On -DHEPHAUDIO_BUILD_DIR=build
cmake --build build --config Release
cmake --install build --config Release
```

### Run the Tests

Build and install first, then run:

```
ctest --test-dir build -C Release --output-on-failure
```

### Format the Code

[prek](https://github.com/j178/prek) formats the C++ and CMake files. ``prek install`` makes it run on every commit; to run it yourself:

```
prek run --all-files
```

### Check the Names

[clang-tidy](https://clang.llvm.org/extra/clang-tidy/) checks the names of the classes, functions, variables, etc.

```
cmake -S . -B build/clang-tidy -DENABLE_STATIC=On -DCMAKE_EXPORT_COMPILE_COMMANDS=On
run-clang-tidy -quiet -p build/clang-tidy "(HephAudio|HephCommon).src."
```

> [!NOTE]
> On **Windows**, run these in the ``x64 Native Tools Command Prompt``, and add ``-G Ninja -DCMAKE_CXX_SCAN_FOR_MODULES=Off`` to the first command.
