cmake_minimum_required(VERSION 3.28)

option(ENABLE_SYSTEM_FFMPEG "Use the FFmpeg installed in the system if there is one." On)

set(FFMPEG_LIBS avformat avcodec swresample avutil)

add_library(ffmpeg INTERFACE)

if (ENABLE_SYSTEM_FFMPEG)

    include(CheckCXXSourceCompiles)

    set(FFMPEG_HINTS ${FFMPEG_ROOT} $ENV{FFMPEG_ROOT})

    # The scripts that build FFmpeg install to these folders.
    if (CMAKE_SYSTEM_NAME STREQUAL "Android")
        list(APPEND FFMPEG_HINTS ${CMAKE_CURRENT_LIST_DIR}/build/android-${CMAKE_ANDROID_ARCH_ABI})
    elseif (CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        list(APPEND FFMPEG_HINTS ${CMAKE_CURRENT_LIST_DIR}/build/macos)
    endif()

    # Toolchain files usually limit the search to the sysroot.
    if (CMAKE_CROSSCOMPILING)
        list(APPEND CMAKE_FIND_ROOT_PATH ${FFMPEG_HINTS})
    endif()

    find_path(FFMPEG_INCLUDE_DIR libavformat/avformat.h HINTS ${FFMPEG_HINTS} PATH_SUFFIXES include ffmpeg include/ffmpeg)
    set(FFMPEG_FOUND ${FFMPEG_INCLUDE_DIR})
    set(FFMPEG_LIBRARIES "")
    foreach (LIB ${FFMPEG_LIBS})
        find_library(FFMPEG_${LIB}_LIBRARY ${LIB} HINTS ${FFMPEG_HINTS} PATH_SUFFIXES lib)
        list(APPEND FFMPEG_LIBRARIES ${FFMPEG_${LIB}_LIBRARY})
        if (NOT FFMPEG_${LIB}_LIBRARY)
            set(FFMPEG_FOUND Off)
        endif()
    endforeach()

    if (FFMPEG_FOUND)
        # Make sure that the version is supported, and the libraries can be linked.
        set(CMAKE_REQUIRED_INCLUDES ${FFMPEG_INCLUDE_DIR})
        set(CMAKE_REQUIRED_LIBRARIES ${FFMPEG_LIBRARIES})
        unset(FFMPEG_USABLE CACHE)
        check_cxx_source_compiles("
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
            int main() { return (avformat_version() + avcodec_version() + swresample_version() + avutil_version()) == 0; }"
            FFMPEG_USABLE
        )

        if (FFMPEG_USABLE)
            message(STATUS "Using the FFmpeg installed in the system: ${FFMPEG_LIBRARIES}")
            target_include_directories(ffmpeg SYSTEM INTERFACE ${FFMPEG_INCLUDE_DIR})
            target_link_libraries(ffmpeg INTERFACE ${FFMPEG_LIBRARIES})
            return()
        endif()

        message(STATUS "The FFmpeg installed in the system can't be used, FFmpeg 6.0 or higher is required.")
    endif()

endif()

# Prebuilt by https://github.com/BtbN/FFmpeg-Builds
set(FFMPEG_VERSION n8.1.3-1018-g945159fc5b)
set(FFMPEG_URL https://github.com/BtbN/FFmpeg-Builds/releases/download/autobuild-2026-11-30-12-45)

set(FFMPEG_PLATFORM ${CMAKE_SYSTEM_NAME}-${TARGET_ARCH})
if (FFMPEG_PLATFORM STREQUAL "Windows-x86_64")
    set(FFMPEG_ARCHIVE win64-lgpl-shared-8.1.zip)
    set(FFMPEG_HASH ee25bbe9f737686b2184ff119cada3f3db3371e73d9a5839c63feaee84537d4e)
elseif (FFMPEG_PLATFORM STREQUAL "Windows-arm64-v8a")
    set(FFMPEG_ARCHIVE winarm64-lgpl-shared-8.1.zip)
    set(FFMPEG_HASH dde12c5d3b03a9c1d6aa1084fd792f3071da7009b4b518e51c34e5cddaaee503)
elseif (FFMPEG_PLATFORM STREQUAL "Linux-x86_64")
    set(FFMPEG_ARCHIVE linux64-lgpl-shared-8.1.tar.xz)
    set(FFMPEG_HASH 179ac9ed630bb93420b17fd21a4c790cf32e10e6a171ea40decff096d103f727)
elseif (FFMPEG_PLATFORM STREQUAL "Linux-arm64-v8a")
    set(FFMPEG_ARCHIVE linuxarm64-lgpl-shared-8.1.tar.xz)
    set(FFMPEG_HASH beee96a1bfa055d68367d582e1d260b81c74ae3b9cdc2685d97f47df89e50cc9)
else()
    message(FATAL_ERROR
        "FFmpeg 6.0 or higher is not found, and there are no prebuilt FFmpeg libraries for ${FFMPEG_PLATFORM}. "
        "Build it with scripts/build_ffmpeg_android.py for Android, or scripts/build_ffmpeg_macos.sh for macOS "
        "(\"brew install ffmpeg\" also works). To use another build, set FFMPEG_ROOT to its install folder."
    )
endif()

include(FetchContent)
FetchContent_Declare(
    ffmpeg
    URL ${FFMPEG_URL}/ffmpeg-${FFMPEG_VERSION}-${FFMPEG_ARCHIVE}
    URL_HASH SHA256=${FFMPEG_HASH}
)
FetchContent_MakeAvailable(ffmpeg)

message(STATUS "Using the prebuilt FFmpeg ${FFMPEG_VERSION}: ${ffmpeg_SOURCE_DIR}")

target_include_directories(ffmpeg SYSTEM INTERFACE ${ffmpeg_SOURCE_DIR}/include)
foreach (LIB ${FFMPEG_LIBS})

    if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
        target_link_libraries(ffmpeg INTERFACE ${ffmpeg_SOURCE_DIR}/lib/${LIB}.lib)
        install(
            DIRECTORY ${ffmpeg_SOURCE_DIR}/bin/
            DESTINATION ${HEPHAUDIO_BUILD_DIR}
            FILES_MATCHING PATTERN "${LIB}-*.dll"
        )
    else()
        target_link_libraries(ffmpeg INTERFACE ${ffmpeg_SOURCE_DIR}/lib/lib${LIB}.so)
    endif()

    if (ENABLE_STATIC OR ENABLE_SHARED)
        install(
            DIRECTORY ${ffmpeg_SOURCE_DIR}/lib/
            DESTINATION ${HEPHAUDIO_BUILD_DIR}/lib/ffmpeg
            FILES_MATCHING
            PATTERN "${LIB}.lib"
            PATTERN "lib${LIB}.so*"
            PATTERN "pkgconfig" EXCLUDE
        )
        install(
            DIRECTORY ${ffmpeg_SOURCE_DIR}/include/lib${LIB}
            DESTINATION ${HEPHAUDIO_BUILD_DIR}/include/ffmpeg
        )
    endif()

endforeach()

if (ENABLE_STATIC OR ENABLE_SHARED)
    install(
        FILES ${ffmpeg_SOURCE_DIR}/LICENSE.txt
        DESTINATION ${HEPHAUDIO_BUILD_DIR}/licenses/ffmpeg
    )
endif()
