# HephAudio [![Static Badge](https://img.shields.io/badge/License-LGPL%20v2.1-blue)](https://github.com/ozguronsoy/HephAudio/blob/master/LICENSE.md) [![GitHub Release](https://img.shields.io/github/v/release/ozguronsoy/HephAudio)](https://github.com/ozguronsoy/HephAudio/releases/)

[![GitHub Pages](https://github.com/ozguronsoy/HephAudio/actions/workflows/github_pages.yml/badge.svg)](https://github.com/ozguronsoy/HephAudio/actions/workflows/github_pages.yml)
[![Test](https://github.com/ozguronsoy/HephAudio/actions/workflows/test.yml/badge.svg?branch=master)](https://github.com/ozguronsoy/HephAudio/actions/workflows/test.yml)

- [Setup](#setup)
	- [Install Dependencies](#install-dependencies)
	- [Library Defines](#library-defines)
	- [CMake](#cmake)
- Getting Started
	- [Playing Files](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/PlayingFiles.md)
	- [Recording](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/Recording.md)
	- [Device Enumeration](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/DeviceEnumeration.md)
	- [Audio Effects](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/Effects.md)
	- [Handling Exceptions](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/HandlingExceptions.md)
- [Documentation](https://ozguronsoy.github.io/HephAudio/)
- [Examples](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples)
- [Contributing](#contributing)

## Introduction
HephAudio is a cross-platform audio library that provides:
- Playing and recording audio in Windows, Linux, Android, iOS, and macOS.
- Audio device enumeration and selection.
- Encoding, decoding, and transcoding audio files via [FFmpeg](https://ffmpeg.org/).
- FFT for frequency analysis of the audio signals.
- Spatialization via HRTF.
- Easy to use sound effects and filters.

```c++
#include <Audio.h>
#include <iostream>

using namespace Heph;
using namespace HephAudio;

int main() {
	Audio audio;
	audio.InitializeRender();
	audio.Play("path/to/file.mp3");

	// the file plays in the background, press enter to exit
	std::cin.get();

	return 0;
}
```

See [Playing Files](https://github.com/ozguronsoy/HephAudio/tree/master/docs/examples/PlayingFiles.md) for more.

## Setup

### Install Dependencies

- Install [CMake](https://cmake.org/download/) 3.28.0 or higher.
- Install **ALSA** development library for **Linux**.

CMake gets [FFmpeg](https://github.com/FFmpeg/FFmpeg) and [libmysofa](https://github.com/hoene/libmysofa) for you while configuring:
- **FFmpeg:** uses the one installed in your system if it's 6.0 or higher, otherwise downloads a [prebuilt](https://github.com/BtbN/FFmpeg-Builds) one for **Windows** and **Linux**. There is no prebuilt one for **macOS** and **Android**; install it yourself or build it with ``scripts/build_ffmpeg.py``.
- **libmysofa:** downloaded and built together with HephAudio.

### Library Defines

Set these before adding HephAudio, so that both the library and your project use them. For example: ``add_compile_definitions(HEPHAUDIO_INFO_LOGGING)``

- ``HEPHAUDIO_INFO_LOGGING``: prints logs to the console.
- ``HEPH_CL_DISABLE_COLORED_OUTPUT``: disables the colors in the console output.
- ``HEPH_AUDIO_SAMPLE_TYPE_FLT``: uses 32-bit float audio samples. This is the default.
- ``HEPH_AUDIO_SAMPLE_TYPE_DBL``: uses 64-bit float audio samples.
- ``HEPH_AUDIO_SAMPLE_TYPE_S16``: uses 16-bit signed integer audio samples.
- ``HEPH_AUDIO_SAMPLE_TYPE_S32``: uses 32-bit signed integer audio samples.
- ``HEPH_AUDIO_SAMPLE_TYPE_S64``: uses 64-bit signed integer audio samples.

### CMake

#### Options

- ``ENABLE_STATIC``: creates the static library. Default: ``Off``.
- ``ENABLE_SHARED``: creates the shared library, used instead of the static one if both are on. Default: ``Off``.
- ``ENABLE_TESTS``: builds the tests. Default: ``Off``.
- ``HEPHAUDIO_BUILD_DIR``: folder that ``cmake --install`` copies the libraries, headers, and DLLs to.
- ``ENABLE_SYSTEM_FFMPEG``: uses the FFmpeg installed in the system if there is one. Default: ``On``.
- ``FFMPEG_ROOT``: folder of the FFmpeg to use, if it's not in one of the default locations.
- ``BUILD_FFMPEG``: builds FFmpeg if it's not found and there is no prebuilt one (**macOS** and **Android**). Requires Python 3.10 or higher. Default: ``Off``.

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
