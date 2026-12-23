if(TARGET HephAudio::FFmpeg)
    return()
endif()

set(HEPHAUDIO_FFMPEG_LIBS
    avformat
    avcodec
    swresample
    avutil
)

if(HEPHAUDIO_FFMPEG_LIB_DIR)
    add_library(HephAudio::FFmpeg INTERFACE IMPORTED GLOBAL)
    target_include_directories(HephAudio::FFmpeg INTERFACE ${HEPHAUDIO_FFMPEG_INCLUDE_DIR})
    foreach(LIB ${HEPHAUDIO_FFMPEG_LIBS})
        add_library(HephAudio::${LIB} SHARED IMPORTED GLOBAL)
        if(WIN32)
            file(GLOB HEPHAUDIO_FFMPEG_DLL ${HEPHAUDIO_FFMPEG_BIN_DIR}/${LIB}-*.dll)
            set_target_properties(
                HephAudio::${LIB}
                PROPERTIES
                    IMPORTED_IMPLIB
                        ${HEPHAUDIO_FFMPEG_LIB_DIR}/${LIB}.lib
                    IMPORTED_LOCATION
                        "${HEPHAUDIO_FFMPEG_DLL}"
            )
        else()
            set_target_properties(
                HephAudio::${LIB}
                PROPERTIES
                    IMPORTED_LOCATION
                        ${HEPHAUDIO_FFMPEG_LIB_DIR}/lib${LIB}${CMAKE_SHARED_LIBRARY_SUFFIX}
            )
        endif()
        target_link_libraries(HephAudio::FFmpeg INTERFACE HephAudio::${LIB})
    endforeach()
    return()
endif()

# vcpkg's FFmpeg comes with a find module, which also links what FFmpeg itself depends on.
find_package(FFMPEG QUIET)
if(FFMPEG_FOUND)
    add_library(HephAudio::FFmpeg INTERFACE IMPORTED GLOBAL)
    target_include_directories(HephAudio::FFmpeg INTERFACE ${FFMPEG_INCLUDE_DIRS})
    target_link_directories(HephAudio::FFmpeg INTERFACE ${FFMPEG_LIBRARY_DIRS})
    target_link_libraries(HephAudio::FFmpeg INTERFACE ${FFMPEG_LIBRARIES})
    if(NOT HephAudio_FIND_QUIETLY)
        message(STATUS "Using the FFmpeg found by find_package: ${FFMPEG_LIBRARIES}")
    endif()
    return()
endif()

set(HEPHAUDIO_FFMPEG_HINTS
    ${FFMPEG_ROOT}
    $ENV{FFMPEG_ROOT}
)
find_path(
    HEPHAUDIO_SYSTEM_FFMPEG_INCLUDE_DIR
    libavformat/avformat.h
    HINTS
        ${HEPHAUDIO_FFMPEG_HINTS}
    PATH_SUFFIXES
        include
        ffmpeg
        include/ffmpeg
)
set(HEPHAUDIO_SYSTEM_FFMPEG_LIBRARIES "")
foreach(LIB ${HEPHAUDIO_FFMPEG_LIBS})
    find_library(
        HEPHAUDIO_SYSTEM_FFMPEG_${LIB}_LIBRARY
        ${LIB}
        HINTS
            ${HEPHAUDIO_FFMPEG_HINTS}
        PATH_SUFFIXES
            lib
    )
    list(APPEND HEPHAUDIO_SYSTEM_FFMPEG_LIBRARIES ${HEPHAUDIO_SYSTEM_FFMPEG_${LIB}_LIBRARY})
endforeach()

if(NOT HEPHAUDIO_SYSTEM_FFMPEG_INCLUDE_DIR OR HEPHAUDIO_SYSTEM_FFMPEG_LIBRARIES MATCHES "NOTFOUND")
    return()
endif()

# Make sure that the version is supported, and the libraries can be linked.
include(CheckCXXSourceCompiles)
include(CMakePushCheckState)
cmake_push_check_state(RESET)
set(CMAKE_REQUIRED_INCLUDES ${HEPHAUDIO_SYSTEM_FFMPEG_INCLUDE_DIR})
set(CMAKE_REQUIRED_LIBRARIES ${HEPHAUDIO_SYSTEM_FFMPEG_LIBRARIES})
set(CMAKE_REQUIRED_QUIET ${HephAudio_FIND_QUIETLY})
unset(HEPHAUDIO_FFMPEG_USABLE CACHE)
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
    HEPHAUDIO_FFMPEG_USABLE
)
cmake_pop_check_state()

if(NOT HEPHAUDIO_FFMPEG_USABLE)
    if(NOT HephAudio_FIND_QUIETLY)
        message(
            STATUS
            "The FFmpeg installed in the system can't be used, FFmpeg 6.0 or higher is required."
        )
    endif()
    return()
endif()

add_library(HephAudio::FFmpeg INTERFACE IMPORTED GLOBAL)
target_include_directories(HephAudio::FFmpeg INTERFACE ${HEPHAUDIO_SYSTEM_FFMPEG_INCLUDE_DIR})
target_link_libraries(HephAudio::FFmpeg INTERFACE ${HEPHAUDIO_SYSTEM_FFMPEG_LIBRARIES})
if(NOT HephAudio_FIND_QUIETLY)
    message(STATUS "Using the FFmpeg installed in the system: ${HEPHAUDIO_SYSTEM_FFMPEG_LIBRARIES}")
endif()
