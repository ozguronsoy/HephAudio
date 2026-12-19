cmake_minimum_required(VERSION 3.28)

option(HEPHAUDIO_ENABLE_SYSTEM_FFMPEG "Use the FFmpeg installed in the system if there is one." On)
option(HEPHAUDIO_BUILD_FFMPEG "Build FFmpeg if it is not found, and there is no prebuilt one." Off)

set(FFMPEG_LIBS
    avformat
    avcodec
    swresample
    avutil
)

add_library(hephaudio_ffmpeg INTERFACE)

if(HEPHAUDIO_ENABLE_SYSTEM_FFMPEG)
    include(CheckCXXSourceCompiles)

    set(FFMPEG_HINTS
        ${FFMPEG_ROOT}
        $ENV{FFMPEG_ROOT}
    )

    # Toolchain files usually limit the search to the sysroot.
    if(CMAKE_CROSSCOMPILING)
        list(APPEND CMAKE_FIND_ROOT_PATH ${FFMPEG_HINTS})
    endif()

    find_path(
        FFMPEG_INCLUDE_DIR
        libavformat/avformat.h
        HINTS
            ${FFMPEG_HINTS}
        PATH_SUFFIXES
            include
            ffmpeg
            include/ffmpeg
    )
    set(FFMPEG_FOUND ${FFMPEG_INCLUDE_DIR})
    set(FFMPEG_LIBRARIES "")
    foreach(LIB ${FFMPEG_LIBS})
        find_library(FFMPEG_${LIB}_LIBRARY ${LIB} HINTS ${FFMPEG_HINTS} PATH_SUFFIXES lib)
        list(APPEND FFMPEG_LIBRARIES ${FFMPEG_${LIB}_LIBRARY})
        if(NOT FFMPEG_${LIB}_LIBRARY)
            set(FFMPEG_FOUND Off)
        endif()
    endforeach()

    if(FFMPEG_FOUND)
        # Make sure that the version is supported, and the libraries can be linked.
        set(CMAKE_REQUIRED_INCLUDES ${FFMPEG_INCLUDE_DIR})
        set(CMAKE_REQUIRED_LIBRARIES ${FFMPEG_LIBRARIES})
        unset(FFMPEG_USABLE CACHE)
        check_cxx_source_compiles(
            "
            extern \"C\"
            {
            #include <libavcodec/avcodec.h>
            #include <libavformat/avformat.h>
            #include <libavutil/avutil.h>
            #include <libswresample/swresample.h>
            }
            #if LIBAVFORMAT_VERSION_MAJOR < 60
            #error FFmpeg 6.0 or higher is required.
            #endif
            int main()
            {
                return (avformat_version() + avcodec_version() +
                    swresample_version() + avutil_version()) == 0;
            }"
            FFMPEG_USABLE
        )

        if(FFMPEG_USABLE)
            message(STATUS "Using the FFmpeg installed in the system: ${FFMPEG_LIBRARIES}")
            target_include_directories(hephaudio_ffmpeg SYSTEM INTERFACE ${FFMPEG_INCLUDE_DIR})
            target_link_libraries(hephaudio_ffmpeg INTERFACE ${FFMPEG_LIBRARIES})
            return()
        endif()

        message(
            STATUS
            "The FFmpeg installed in the system can't be used, FFmpeg 6.0 or higher is required."
        )
    endif()
endif()

# Prebuilt by https://github.com/BtbN/FFmpeg-Builds
set(FFMPEG_VERSION n8.1.3-1018-g945159fc5b)
set(FFMPEG_URL https://github.com/BtbN/FFmpeg-Builds/releases/download/autobuild-2026-11-30-12-45)

set(FFMPEG_PLATFORM ${CMAKE_SYSTEM_NAME}-${TARGET_ARCH})
if(FFMPEG_PLATFORM STREQUAL "Windows-x86_64")
    set(FFMPEG_ARCHIVE win64-lgpl-shared-8.1.zip)
    set(FFMPEG_HASH ee25bbe9f737686b2184ff119cada3f3db3371e73d9a5839c63feaee84537d4e)
elseif(FFMPEG_PLATFORM STREQUAL "Windows-arm64-v8a")
    set(FFMPEG_ARCHIVE winarm64-lgpl-shared-8.1.zip)
    set(FFMPEG_HASH dde12c5d3b03a9c1d6aa1084fd792f3071da7009b4b518e51c34e5cddaaee503)
elseif(FFMPEG_PLATFORM STREQUAL "Linux-x86_64")
    set(FFMPEG_ARCHIVE linux64-lgpl-shared-8.1.tar.xz)
    set(FFMPEG_HASH 179ac9ed630bb93420b17fd21a4c790cf32e10e6a171ea40decff096d103f727)
elseif(FFMPEG_PLATFORM STREQUAL "Linux-arm64-v8a")
    set(FFMPEG_ARCHIVE linuxarm64-lgpl-shared-8.1.tar.xz)
    set(FFMPEG_HASH beee96a1bfa055d68367d582e1d260b81c74ae3b9cdc2685d97f47df89e50cc9)
endif()

# scripts/build_ffmpeg.py installs to the build folder.
if(CMAKE_SYSTEM_NAME STREQUAL "Android")
    set(FFMPEG_DIR ${CMAKE_CURRENT_LIST_DIR}/build/android-${CMAKE_ANDROID_ARCH_ABI})
    set(FFMPEG_BUILD_ARGS
        --platform
        android
        --abi
        ${CMAKE_ANDROID_ARCH_ABI}
    )
    list(
        APPEND FFMPEG_BUILD_ARGS
        --ndk
        ${CMAKE_ANDROID_NDK}
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(FFMPEG_DIR ${CMAKE_CURRENT_LIST_DIR}/build/macos)
    set(FFMPEG_BUILD_ARGS
        --platform
        macos
    )
else()
    string(TOLOWER ${CMAKE_SYSTEM_NAME} FFMPEG_BUILD_PLATFORM)
    set(FFMPEG_DIR ${CMAKE_CURRENT_LIST_DIR}/build/${FFMPEG_BUILD_PLATFORM})
    set(FFMPEG_BUILD_ARGS
        --platform
        ${FFMPEG_BUILD_PLATFORM}
    )
endif()

if(EXISTS ${FFMPEG_DIR}/LICENSE.txt)
    message(STATUS "Using the FFmpeg built before: ${FFMPEG_DIR}")
elseif(DEFINED FFMPEG_ARCHIVE)
    include(FetchContent)
    FetchContent_Declare(
        ffmpeg
        URL
            ${FFMPEG_URL}/ffmpeg-${FFMPEG_VERSION}-${FFMPEG_ARCHIVE}
        URL_HASH SHA256=${FFMPEG_HASH}
    )
    FetchContent_MakeAvailable(ffmpeg)

    set(FFMPEG_DIR ${ffmpeg_SOURCE_DIR})
    message(STATUS "Using the prebuilt FFmpeg ${FFMPEG_VERSION}: ${FFMPEG_DIR}")
elseif(HEPHAUDIO_BUILD_FFMPEG)
    message(STATUS "Building FFmpeg, this may take a while.")
    find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter)
    execute_process(
        COMMAND
            ${Python3_EXECUTABLE} ${CMAKE_CURRENT_LIST_DIR}/../../scripts/build_ffmpeg.py
            ${FFMPEG_BUILD_ARGS}
        COMMAND_ERROR_IS_FATAL ANY
    )
else()
    message(
        FATAL_ERROR
        "FFmpeg 6.0 or higher is not found, "
        "and there is no prebuilt one to download for ${FFMPEG_PLATFORM}. "
        "You can do one of these:\n"
        "  1. Install FFmpeg (\"brew install ffmpeg\" on macOS), "
        "or get a prebuilt one and set FFMPEG_ROOT to its folder.\n"
        "  2. Configure again with -DHEPHAUDIO_BUILD_FFMPEG=On to build it.\n"
        "  3. Build it yourself with scripts/build_ffmpeg.py, and configure again.\n"
    )
endif()

target_include_directories(hephaudio_ffmpeg SYSTEM INTERFACE ${FFMPEG_DIR}/include)
foreach(LIB ${FFMPEG_LIBS})
    if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
        target_link_libraries(hephaudio_ffmpeg INTERFACE ${FFMPEG_DIR}/lib/${LIB}.lib)
        install(
            DIRECTORY
                ${FFMPEG_DIR}/bin/
            DESTINATION ${HEPHAUDIO_BUILD_DIR}
            FILES_MATCHING
            PATTERN "${LIB}-*.dll"
        )
    else()
        target_link_libraries(
            hephaudio_ffmpeg
            INTERFACE
                ${FFMPEG_DIR}/lib/lib${LIB}${CMAKE_SHARED_LIBRARY_SUFFIX}
        )
    endif()

    if(HEPHAUDIO_ENABLE_STATIC OR HEPHAUDIO_ENABLE_SHARED)
        install(
            DIRECTORY
                ${FFMPEG_DIR}/lib/
            DESTINATION ${HEPHAUDIO_BUILD_DIR}/lib/ffmpeg
            FILES_MATCHING
            PATTERN "${LIB}.lib"
            PATTERN "lib${LIB}.so*"
            PATTERN "lib${LIB}.*dylib"
            PATTERN "pkgconfig"
                EXCLUDE
        )
        install(
            DIRECTORY
                ${FFMPEG_DIR}/include/lib${LIB}
            DESTINATION ${HEPHAUDIO_BUILD_DIR}/include/ffmpeg
        )
    endif()
endforeach()

if(HEPHAUDIO_ENABLE_STATIC OR HEPHAUDIO_ENABLE_SHARED)
    install(FILES ${FFMPEG_DIR}/LICENSE.txt DESTINATION ${HEPHAUDIO_BUILD_DIR}/licenses/ffmpeg)
endif()
