# HephAudio [![Static Badge](https://img.shields.io/badge/License-BSD%203--Clause-blue)](https://github.com/ozguronsoy/HephAudio/blob/master/LICENSE) [![GitHub Release](https://img.shields.io/github/v/release/ozguronsoy/HephAudio)](https://github.com/ozguronsoy/HephAudio/releases/)

[![GitHub Pages](https://github.com/ozguronsoy/HephAudio/actions/workflows/github_pages.yml/badge.svg)](https://github.com/ozguronsoy/HephAudio/actions/workflows/github_pages.yml)
[![Test](https://github.com/ozguronsoy/HephAudio/actions/workflows/test.yml/badge.svg?branch=master)](https://github.com/ozguronsoy/HephAudio/actions/workflows/test.yml)
[![Examples](https://github.com/ozguronsoy/HephAudio/actions/workflows/examples.yml/badge.svg?branch=master)](https://github.com/ozguronsoy/HephAudio/actions/workflows/examples.yml)

- [Setup](#setup)
	- [Install Dependencies](#install-dependencies)
	- [Library Defines](#library-defines)
	- [CMake](#cmake)
- [Usage](#usage)
	- [Playing](#playing)
	- [Recording](#recording)
	- [Applying Effects](#applying-effects)
	- [Events](#events)
	- [Handling Exceptions](#handling-exceptions)
- [Examples](https://github.com/ozguronsoy/HephAudio/tree/master/examples)
- [Documentation](https://ozguronsoy.github.io/HephAudio/)
- [Contributing](#contributing)
- [License](#license)

## Introduction
HephAudio is a cross-platform audio library that provides:
- Playing and recording audio in Windows, Linux, Android, and macOS.
- Audio device enumeration and selection.
- Encoding, decoding, and transcoding audio files via [FFmpeg](https://ffmpeg.org/).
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

	// The file plays in the background, press enter to exit.
	std::cin.get();

	return 0;
}
```

## Setup

### Install Dependencies

- Install [CMake](https://cmake.org/download/) 3.28.0 or higher.
- Install **ALSA** development library for **Linux**.

CMake gets [FFmpeg](https://github.com/FFmpeg/FFmpeg), [libmysofa](https://github.com/hoene/libmysofa), and [pocketfft](https://github.com/mreineck/pocketfft) for you while configuring. Each one installed in your system, or by a package manager such as vcpkg, is used if CMake finds it:
- **FFmpeg:** uses the installed one if it's 6.0 or higher, otherwise downloads a [prebuilt](https://github.com/BtbN/FFmpeg-Builds) one for **Windows** and **Linux**. There is no prebuilt one for **macOS** and **Android**; install it yourself or build it with ``scripts/build_ffmpeg.py``.
- **libmysofa:** otherwise downloaded and built together with HephAudio.
- **pocketfft:** otherwise downloaded, it's a single header.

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

- ``HEPHAUDIO_ENABLE_STATIC``: creates the static library. Default: ``Off``.
- ``HEPHAUDIO_ENABLE_SHARED``: creates the shared library, used instead of the static one if both are on. Default: ``Off``.
- ``HEPHAUDIO_ENABLE_TESTS``: builds the tests, and the static library if neither library is on. Default: ``Off``.
- ``HEPHAUDIO_ENABLE_SYSTEM_FFMPEG``: uses the FFmpeg installed in the system if there is one. Default: ``On``.
- ``FFMPEG_ROOT``: folder of the FFmpeg to use, if it's not in one of the default locations.
- ``HEPHAUDIO_BUILD_FFMPEG``: builds FFmpeg if it's not found and there is no prebuilt one (**macOS** and **Android**). Requires Python 3.10 or higher. Default: ``Off``.

#### Add via vcpkg

Install HephAudio with ``vcpkg install hephaudio``, or add ``hephaudio`` to the dependencies in your ``vcpkg.json``. Then use the vcpkg toolchain file and find the package:

```cmake
cmake_minimum_required(VERSION 3.28)

project(my_application)

find_package(HephAudio CONFIG REQUIRED)

add_executable(my_application main.cpp)
target_link_libraries(my_application PRIVATE HephAudio::HephAudio)
```

#### Add an Installed HephAudio

Build and install HephAudio, for example to ``path/to/install``:

```
cmake -S . -B build -DHEPHAUDIO_ENABLE_SHARED=On
cmake --build build --config Release
cmake --install build --config Release --prefix path/to/install
```

Then add the install folder to ``CMAKE_PREFIX_PATH`` while configuring your project, and find the package the same way as with vcpkg.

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

set(HEPHAUDIO_ENABLE_STATIC On) # or HEPHAUDIO_ENABLE_SHARED
FetchContent_MakeAvailable(HephAudio)

add_executable(my_application main.cpp)
target_link_libraries(my_application PRIVATE HephAudio::HephAudio)
```

#### Add via Subdirectory

Add the repo into your project, for example to ``dependencies/HephAudio``, then add that folder.

```cmake
cmake_minimum_required(VERSION 3.28)

project(my_application)

set(HEPHAUDIO_ENABLE_STATIC On) # or HEPHAUDIO_ENABLE_SHARED
add_subdirectory(dependencies/HephAudio)

add_executable(my_application main.cpp)
target_link_libraries(my_application PRIVATE HephAudio::HephAudio)
```

> [!NOTE]
> On **Windows**, the DLLs must be in the same folder as your executable. vcpkg copies them for you; otherwise copy them after building:
> ```cmake
> add_custom_command(
>     TARGET my_application
>     POST_BUILD
>     COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:my_application> $<TARGET_FILE_DIR:my_application>
>     COMMAND_EXPAND_LISTS
> )
> ```

## Usage

- ``Audio`` manages the audio devices and everything that is being played or recorded.
- ``AudioObject`` is an object that can be played, such as a file, recorded audio, or generated samples. It holds the audio data (``buffer``) and the playback state, such as the volume and the position.
- ``AudioBuffer`` holds the audio samples, accessed with ``buffer[frame][channel]``.

### Playing

``Play`` decodes the file and starts playing it. ``Load`` only decodes it, so that you can change things before starting.

```c++
Audio audio;
audio.InitializeRender(); // use the default output device

audio.Play("path/to/file.mp3");

AudioObject* pObject = audio.Load("path/to/another_file.wav");
pObject->volume = 0.5;
pObject->playCount = 3; // or HEPHAUDIO_INFINITE_LOOP
pObject->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT; // convert to the output device's format
pObject->Resume();
```

> [!NOTE]
> Audio objects are destroyed after they finish playing.

### Recording

``OnCapture`` is raised every time some audio is recorded.

```c++
void HandleCapture(const EventParams& params) {
	AudioCaptureEventArgs* pArgs = (AudioCaptureEventArgs*)params.pArgs;
	AudioObject* pRecording = (AudioObject*)params.userEventArgs["recording"];
	pRecording->buffer.Append(pArgs->captureBuffer);
}
```

```c++
audio.InitializeCapture(); // use the default input device

// an empty audio object to store the recorded audio
const AudioFormatInfo& format = audio.GetCaptureFormat();
AudioObject* pRecording = audio.CreateAudioObject("recording", 0, format.channelLayout, format.sampleRate);

audio.OnCapture.userEventArgs.Add("recording", pRecording);
audio.OnCapture = &HandleCapture;

std::this_thread::sleep_for(std::chrono::seconds(5));
audio.StopCapturing();

// play the recorded audio
pRecording->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT;
pRecording->Resume();
```

### Applying Effects

Create an effect, then call ``Process`` to apply it to a buffer. All effects are in the ``AudioEffects`` folder.

```c++
AudioObject* pObject = audio.Load("path/to/file.mp3");

// change the volume 5 times per second
SineWaveOscillator oscillator(1.0, 5.0, pObject->buffer.FormatInfo().sampleRate, 0.0);
Tremolo tremolo(0.5, oscillator);
tremolo.Process(pObject->buffer);

pObject->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT;
pObject->Resume();
```

To apply an effect while playing, process the ``renderBuffer`` in an ``OnRender`` handler instead.

### Events

Events call your functions when something happens. Use ``=`` to replace the handlers, and ``+=`` to add one.

- ``pArgs``: information about the event.
- ``pResult``: what the handler returns, if the event needs a result.
- ``userEventArgs``: pointers to your own data.

```c++
void ApplyTremolo(const EventParams& params) {
	AudioRenderEventResult* pResult = (AudioRenderEventResult*)params.pResult;
	Tremolo* pTremolo = (Tremolo*)params.userEventArgs["tremolo"];
	pTremolo->Process(pResult->renderBuffer);
}
```

```c++
pObject->OnRender = HEPHAUDIO_RENDER_HANDLER_MATCH_FORMAT; // fills the render buffer
pObject->OnRender += &ApplyTremolo; // called after the first handler
pObject->OnRender.userEventArgs.Add("tremolo", &tremolo); // must exist while playing
```

### Handling Exceptions

Every error raises the ``Exception::OnException`` event. Most of them are also thrown.

```c++
Exception::OnException = HEPH_EXCEPTION_DEFAULT_HANDLER; // print all errors to the console

try {
	audio.Play("path/to/missing_file.mp3");
} catch (const Exception& ex) {
	std::cout << ex.GetName() << ": " << ex.what() << std::endl;
}
```

## Contributing

### Build

```
cmake -S . -B build -DHEPHAUDIO_ENABLE_TESTS=On
cmake --build build --config Release
```

### Run the Tests

Build first, then run:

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
cmake -S . -B build/clang-tidy -DHEPHAUDIO_ENABLE_STATIC=On -DCMAKE_EXPORT_COMPILE_COMMANDS=On
run-clang-tidy -quiet -p build/clang-tidy "(HephAudio|HephCommon).src."
```

> [!NOTE]
> On **Windows**, run these in the ``x64 Native Tools Command Prompt``, and add ``-G Ninja -DCMAKE_CXX_SCAN_FOR_MODULES=Off`` to the first command.

## License

HephAudio is licensed under the [BSD 3-Clause License](https://github.com/ozguronsoy/HephAudio/blob/master/LICENSE).

Its dependencies have their own licenses:
- [FFmpeg](https://ffmpeg.org/legal.html): GNU Lesser General Public License 2.1 or later.
- [libmysofa](https://github.com/hoene/libmysofa/blob/main/LICENSE): BSD 3-Clause.
- [zlib](https://zlib.net/zlib_license.html), used by libmysofa: zlib License.
- [pocketfft](https://github.com/mreineck/pocketfft/blob/cpp/LICENSE.md): BSD 3-Clause.
