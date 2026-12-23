cmake_minimum_required(VERSION 3.28)

set(LIBMYSOFA_VERSION_MAJOR 1)
set(LIBMYSOFA_VERSION_MINOR 3)
set(LIBMYSOFA_VERSION_PATCH 5)

project(hephaudio_libmysofa LANGUAGES C)

set(HEPHAUDIO_DEFAULT_SOFA ${CMAKE_CURRENT_LIST_DIR}/default.sofa)
set(HEPHAUDIO_DEFAULT_SOFA_SRC ${CMAKE_CURRENT_BINARY_DIR}/default_sofa.c)
set_property(
    DIRECTORY
    APPEND
    PROPERTY
        CMAKE_CONFIGURE_DEPENDS
            ${HEPHAUDIO_DEFAULT_SOFA}
)
if(${HEPHAUDIO_DEFAULT_SOFA} IS_NEWER_THAN ${HEPHAUDIO_DEFAULT_SOFA_SRC})
    file(READ ${HEPHAUDIO_DEFAULT_SOFA} HEPHAUDIO_DEFAULT_SOFA_HEX HEX)
    string(
        REGEX REPLACE "([0-9a-f][0-9a-f])"
        "0x\\1,"
        HEPHAUDIO_DEFAULT_SOFA_HEX
        "${HEPHAUDIO_DEFAULT_SOFA_HEX}"
    )
    file(
        WRITE ${HEPHAUDIO_DEFAULT_SOFA_SRC}
        "#include <stddef.h>\n"
        "const unsigned char hephaudioDefaultSofa[] = { ${HEPHAUDIO_DEFAULT_SOFA_HEX} };\n"
        "const size_t hephaudioDefaultSofaSize = sizeof(hephaudioDefaultSofa);\n"
    )
endif()
add_library(hephaudio_default_sofa OBJECT ${HEPHAUDIO_DEFAULT_SOFA_SRC})
set_target_properties(
    hephaudio_default_sofa
    PROPERTIES
        POSITION_INDEPENDENT_CODE
            ON
)

find_package(mysofa CONFIG QUIET GLOBAL)
if(mysofa_FOUND)
    message(STATUS "Using the libmysofa found by find_package: ${mysofa_DIR}")
    set(HEPHAUDIO_SYSTEM_MYSOFA On PARENT_SCOPE)
    add_library(HephAudio::mysofa INTERFACE IMPORTED GLOBAL)
    target_link_libraries(
        HephAudio::mysofa
        INTERFACE
            $<IF:$<TARGET_EXISTS:mysofa::mysofa-shared>,mysofa::mysofa-shared,mysofa::mysofa-static>
    )
    return()
endif()
set(HEPHAUDIO_SYSTEM_MYSOFA Off PARENT_SCOPE)

include(FetchContent)
include(GenerateExportHeader)
find_package(Git REQUIRED)

# The libraries are linked into HephAudio, which may be a shared library.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_C_VISIBILITY_PRESET hidden)

set(ZLIB_BUILD_TESTING OFF)
set(ZLIB_BUILD_SHARED OFF)
set(ZLIB_BUILD_STATIC ON)
set(ZLIB_INSTALL OFF)

FetchContent_Declare(
    zlib
    URL
        https://github.com/madler/zlib/releases/download/v1.4/zlib-1.4.tar.gz
    URL_HASH SHA256=02dd159783677a749c04adbdd02b55b8a2bcc7e054f51b76b549199a916ad584
    EXCLUDE_FROM_ALL
)

# The libmysofa repo contains more than 400 MB of test data, hence only the "src" folder is fetched.
#
# SOURCE_SUBDIR is set to a folder without a CMakeLists.txt so that FetchContent doesn't use the one
# provided by libmysofa, since it requires NuGet to find zlib when using MSVC.
# gersemi: off
FetchContent_Declare(
    libmysofa
    DOWNLOAD_COMMAND ${GIT_EXECUTABLE} init --quiet <SOURCE_DIR>
    COMMAND ${GIT_EXECUTABLE} -C <SOURCE_DIR> config remote.origin.url
        https://github.com/hoene/libmysofa.git
    COMMAND ${GIT_EXECUTABLE} -C <SOURCE_DIR> sparse-checkout set src
    COMMAND ${GIT_EXECUTABLE} -C <SOURCE_DIR> fetch --quiet --depth 1 --filter=blob:none origin
        refs/tags/v${LIBMYSOFA_VERSION_MAJOR}.${LIBMYSOFA_VERSION_MINOR}.${LIBMYSOFA_VERSION_PATCH}
    COMMAND ${GIT_EXECUTABLE} -C <SOURCE_DIR> -c advice.detachedHead=false
        checkout --quiet FETCH_HEAD
    SOURCE_SUBDIR src/hrtf
)
# gersemi: on

FetchContent_MakeAvailable(
    zlib
    libmysofa
)

add_library(
    hephaudio_mysofa
    STATIC
    ${libmysofa_SOURCE_DIR}/src/hdf/btree.c
    ${libmysofa_SOURCE_DIR}/src/hdf/dataobject.c
    ${libmysofa_SOURCE_DIR}/src/hdf/fractalhead.c
    ${libmysofa_SOURCE_DIR}/src/hdf/gcol.c
    ${libmysofa_SOURCE_DIR}/src/hdf/gunzip.c
    ${libmysofa_SOURCE_DIR}/src/hdf/superblock.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/cache.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/check.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/easy.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/interpolate.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/kdtree.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/lookup.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/loudness.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/minphase.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/neighbors.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/reader.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/resample.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/spherical.c
    ${libmysofa_SOURCE_DIR}/src/hrtf/tools.c
    ${libmysofa_SOURCE_DIR}/src/resampler/speex_resampler.c
)

set(LIBMYSOFA_INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/include)
configure_file(${libmysofa_SOURCE_DIR}/src/hrtf/mysofa.h ${LIBMYSOFA_INCLUDE_DIR}/mysofa.h COPYONLY)
generate_export_header(
    hephaudio_mysofa
    BASE_NAME mysofa
    EXPORT_FILE_NAME ${LIBMYSOFA_INCLUDE_DIR}/mysofa_export.h
)

# used by config.h.in
set(CPACK_PACKAGE_VERSION_MAJOR ${LIBMYSOFA_VERSION_MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${LIBMYSOFA_VERSION_MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${LIBMYSOFA_VERSION_PATCH})
configure_file(${libmysofa_SOURCE_DIR}/src/config.h.in ${CMAKE_CURRENT_BINARY_DIR}/private/config.h)

target_include_directories(
    hephaudio_mysofa
    PUBLIC
        $<BUILD_INTERFACE:${LIBMYSOFA_INCLUDE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/libmysofa>
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/private
)
set_target_properties(
    hephaudio_mysofa
    PROPERTIES
        OUTPUT_NAME
            mysofa
        EXPORT_NAME
            mysofa
        C_STANDARD
            99
)

target_link_libraries(hephaudio_mysofa PRIVATE zlibstatic)
if(UNIX)
    target_link_libraries(hephaudio_mysofa PRIVATE m)
endif()

add_library(HephAudio::mysofa ALIAS hephaudio_mysofa)

# HephAudio doesn't need the zlib headers.
set_target_properties(
    zlibstatic
    PROPERTIES
        PUBLIC_HEADER
            ""
)

if(HEPHAUDIO_ENABLE_STATIC OR HEPHAUDIO_ENABLE_SHARED)
    install(
        TARGETS
            hephaudio_mysofa
            zlibstatic
        EXPORT HephAudioTargets
        ARCHIVE
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/libmysofa
    )
    install(DIRECTORY ${LIBMYSOFA_INCLUDE_DIR}/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/libmysofa)
    install(
        FILES
            ${libmysofa_SOURCE_DIR}/LICENSE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/HephAudio/libmysofa
    )
endif()
