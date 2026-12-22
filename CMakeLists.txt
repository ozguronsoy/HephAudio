cmake_minimum_required(VERSION 3.28)

set(HEPHAUDIO_VERSION_MAJOR 3)
set(HEPHAUDIO_VERSION_MINOR 1)
set(HEPHAUDIO_VERSION_PATCH 0)
set(HEPHAUDIO_VERSION
    ${HEPHAUDIO_VERSION_MAJOR}.${HEPHAUDIO_VERSION_MINOR}.${HEPHAUDIO_VERSION_PATCH}
)

option(HEPHAUDIO_ENABLE_STATIC "HEPHAUDIO_ENABLE_STATIC" Off)
option(HEPHAUDIO_ENABLE_SHARED "HEPHAUDIO_ENABLE_SHARED" Off)
option(HEPHAUDIO_ENABLE_TESTS "HEPHAUDIO_ENABLE_TESTS" Off)

set(HEPHAUDIO_BUILD_DIR ${CMAKE_CURRENT_SOURCE_DIR} CACHE PATH "Folder to install to.")

# audio files for the tests and examples
set(HEPHAUDIO_ASSETS_DIR ${CMAKE_CURRENT_LIST_DIR}/assets)

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 26)
endif()

if(CMAKE_CXX_STANDARD LESS 17)
    message(FATAL_ERROR "the minimum required C++ standard is 17.")
endif()

if(NOT DEFINED CMAKE_SIZEOF_VOID_P)
    project(
        "HephAudio"
        VERSION ${HEPHAUDIO_VERSION}
        LANGUAGES
            C
            CXX
    )
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "CMAKE_SIZEOF_VOID_P is set to 4, 32-bit is not supported.")
endif()

if((CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64") OR (CMAKE_SYSTEM_PROCESSOR STREQUAL "AMD64"))
    set(TARGET_ARCH "x86_64")
elseif((CMAKE_SYSTEM_PROCESSOR STREQUAL "aarch64") OR (CMAKE_SYSTEM_PROCESSOR STREQUAL "ARM64"))
    set(TARGET_ARCH "arm64-v8a")
else()
    message(FATAL_ERROR "unsupported arch.")
endif()

# Fix behavior of CMAKE_CXX_STANDARD when targeting macOS.
if(POLICY CMP0025)
    cmake_policy(SET CMP0025 NEW)
endif()

include_directories(
    ${CMAKE_CURRENT_LIST_DIR}/HephCommon/include
    ${CMAKE_CURRENT_LIST_DIR}/HephAudio/include
)

add_subdirectory(
    ${CMAKE_CURRENT_LIST_DIR}/dependencies/ffmpeg
    ${CMAKE_CURRENT_BINARY_DIR}/_deps/hephaudio-ffmpeg
)
add_subdirectory(
    ${CMAKE_CURRENT_LIST_DIR}/dependencies/libmysofa
    ${CMAKE_CURRENT_BINARY_DIR}/_deps/hephaudio-libmysofa
)
add_subdirectory(
    ${CMAKE_CURRENT_LIST_DIR}/dependencies/pocketfft
    ${CMAKE_CURRENT_BINARY_DIR}/_deps/hephaudio-pocketfft
)

file(
    GLOB_RECURSE HEPHAUDIO_SRC
    ${CMAKE_CURRENT_LIST_DIR}/HephCommon/src/*.cpp
    ${CMAKE_CURRENT_LIST_DIR}/HephAudio/src/*.cpp
)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(CMAKE_IMPORT_LIBRARY_PREFIX "")
    set(CMAKE_IMPORT_LIBRARY_SUFFIX ".lib")
    set(CMAKE_STATIC_LIBRARY_PREFIX "")
    set(CMAKE_STATIC_LIBRARY_SUFFIX ".lib")
    set(CMAKE_SHARED_LIBRARY_PREFIX "")

    set(HEPHAUDIO_LINK_LIBS
        Dsound
        Winmm
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Android")
    set(HEPHAUDIO_LINK_LIBS
        m
        log
        OpenSLES
    )

    if((CMAKE_SYSTEM_VERSION GREATER_EQUAL 26) OR (ANDROID_NATIVE_API_LEVEL GREATER_EQUAL 26))
        set(HEPHAUDIO_LINK_LIBS
            ${HEPHAUDIO_LINK_LIBS}
            aaudio
        )
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(HEPHAUDIO_LINK_LIBS asound)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(HEPHAUDIO_LINK_LIBS
        "-framework CoreFoundation"
        "-framework CoreAudio"
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(HEPHAUDIO_LINK_LIBS
        "-framework CoreFoundation"
        "-framework CoreAudio"
    )
else()
    message(FATAL_ERROR "Unsupported platform.")
endif()

set(HEPHAUDIO_LINK_LIBS
    ${HEPHAUDIO_LINK_LIBS}
    hephaudio_ffmpeg
    hephaudio_mysofa
)

if(HEPHAUDIO_ENABLE_STATIC OR HEPHAUDIO_ENABLE_SHARED)
    if(HEPHAUDIO_ENABLE_SHARED)
        add_library(HephAudio SHARED ${HEPHAUDIO_SRC})
        target_compile_definitions(HephAudio PUBLIC HEPH_SHARED_LIB PRIVATE HEPH_EXPORTS)
    else()
        add_library(HephAudio STATIC ${HEPHAUDIO_SRC})
    endif()

    target_compile_features(HephAudio PUBLIC cxx_std_17)
    target_include_directories(
        HephAudio
        PUBLIC
            ${CMAKE_CURRENT_LIST_DIR}/HephCommon/include
            ${CMAKE_CURRENT_LIST_DIR}/HephAudio/include
    )
    target_link_libraries(HephAudio PUBLIC ${HEPHAUDIO_LINK_LIBS} PRIVATE hephaudio_pocketfft)

    set_target_properties(
        HephAudio
        PROPERTIES
            VERSION
                ${HEPHAUDIO_VERSION}
            SOVERSION
                ${HEPHAUDIO_VERSION_MAJOR}
    )

    install(TARGETS HephAudio DESTINATION ${HEPHAUDIO_BUILD_DIR})

    install(TARGETS HephAudio DESTINATION ${HEPHAUDIO_BUILD_DIR}/lib)

    install(FILES ${CMAKE_CURRENT_LIST_DIR}/LICENSE.md DESTINATION ${HEPHAUDIO_BUILD_DIR})

    install(
        DIRECTORY
            ${CMAKE_CURRENT_LIST_DIR}/HephCommon/include/
        DESTINATION ${HEPHAUDIO_BUILD_DIR}/include/HephCommon
    )
    install(
        DIRECTORY
            ${CMAKE_CURRENT_LIST_DIR}/HephAudio/include/
        DESTINATION ${HEPHAUDIO_BUILD_DIR}/include/HephAudio
    )
endif()

if(HEPHAUDIO_ENABLE_TESTS)
    set(HEPHAUDIO_TEST "hephaudio_test")

    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(googletest)

    include_directories(
        ${GTEST_INCLUDE_DIRS}
        ${CMAKE_CURRENT_LIST_DIR}/test/HephCommon
        ${CMAKE_CURRENT_LIST_DIR}/test/HephAudio
    )

    file(
        GLOB HEPHAUDIO_TEST_SRC
        ${CMAKE_CURRENT_LIST_DIR}/test/HephCommon/*.cpp
        ${CMAKE_CURRENT_LIST_DIR}/test/HephAudio/*.cpp
    )

    add_executable(
        ${HEPHAUDIO_TEST}
        ${HEPHAUDIO_SRC}
        ${HEPHAUDIO_TEST_SRC}
    )

    target_compile_definitions(
        ${HEPHAUDIO_TEST}
        PRIVATE
            HEPHAUDIO_ASSETS_DIR="${HEPHAUDIO_ASSETS_DIR}"
    )

    target_link_libraries(
        ${HEPHAUDIO_TEST}
        ${HEPHAUDIO_LINK_LIBS}
        hephaudio_pocketfft
        gtest
        gtest_main
    )

    enable_testing()
    include(GoogleTest)
    gtest_discover_tests(
        ${HEPHAUDIO_TEST}
        WORKING_DIRECTORY ${HEPHAUDIO_BUILD_DIR}
        DISCOVERY_MODE PRE_TEST
    )
endif()
