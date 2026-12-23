cmake_minimum_required(VERSION 3.28)

option(HEPHAUDIO_ENABLE_STATIC "HEPHAUDIO_ENABLE_STATIC" Off)
option(HEPHAUDIO_ENABLE_SHARED "HEPHAUDIO_ENABLE_SHARED" Off)
option(HEPHAUDIO_ENABLE_TESTS "HEPHAUDIO_ENABLE_TESTS" Off)

if(NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 26)
endif()

if(CMAKE_CXX_STANDARD LESS 17)
    message(FATAL_ERROR "the minimum required C++ standard is 17.")
endif()

project(
    HephAudio
    VERSION 3.1.0
    LANGUAGES
        C
        CXX
)

if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "CMAKE_SIZEOF_VOID_P is set to 4, 32-bit is not supported.")
endif()

if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64)$")
    set(TARGET_ARCH "x86_64")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|ARM64|arm64)$")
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

include(GNUInstallDirs)

# The tests link the library, so build the static one if neither is on.
if(HEPHAUDIO_ENABLE_TESTS AND NOT HEPHAUDIO_ENABLE_SHARED)
    set(HEPHAUDIO_ENABLE_STATIC On)
endif()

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
    find_package(ALSA REQUIRED)
    set(HEPHAUDIO_LINK_LIBS ALSA::ALSA)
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
    HephAudio::FFmpeg
    HephAudio::mysofa
)

if(HEPHAUDIO_ENABLE_STATIC OR HEPHAUDIO_ENABLE_SHARED)
    if(HEPHAUDIO_ENABLE_SHARED)
        add_library(HephAudio SHARED ${HEPHAUDIO_SRC})
        target_compile_definitions(HephAudio PUBLIC HEPH_SHARED_LIB PRIVATE HEPH_EXPORTS)
    else()
        add_library(HephAudio STATIC ${HEPHAUDIO_SRC})
    endif()

    add_library(HephAudio::HephAudio ALIAS HephAudio)
    target_sources(HephAudio PRIVATE $<TARGET_OBJECTS:hephaudio_default_sofa>)

    target_compile_features(HephAudio PUBLIC cxx_std_17)
    target_include_directories(
        HephAudio
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/HephCommon/include>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/HephAudio/include>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/HephCommon>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/HephAudio>
    )
    target_link_libraries(
        HephAudio
        PUBLIC
            ${HEPHAUDIO_LINK_LIBS}
        PRIVATE
            $<BUILD_INTERFACE:hephaudio_pocketfft>
    )

    set_target_properties(
        HephAudio
        PROPERTIES
            VERSION
                ${PROJECT_VERSION}
            SOVERSION
                ${PROJECT_VERSION_MAJOR}
    )

    set(HEPHAUDIO_CMAKE_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/HephAudio)

    install(TARGETS HephAudio EXPORT HephAudioTargets)
    install(EXPORT HephAudioTargets NAMESPACE HephAudio:: DESTINATION ${HEPHAUDIO_CMAKE_DIR})

    include(CMakePackageConfigHelpers)
    configure_package_config_file(
        ${CMAKE_CURRENT_LIST_DIR}/cmake/HephAudioConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/HephAudioConfig.cmake
        INSTALL_DESTINATION ${HEPHAUDIO_CMAKE_DIR}
    )
    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/HephAudioConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )
    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/HephAudioConfig.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/HephAudioConfigVersion.cmake
            ${CMAKE_CURRENT_LIST_DIR}/cmake/HephAudioFFmpeg.cmake
        DESTINATION ${HEPHAUDIO_CMAKE_DIR}
    )

    install(
        FILES
            ${CMAKE_CURRENT_LIST_DIR}/LICENSE.md
        DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/HephAudio
    )
    install(
        DIRECTORY
            ${CMAKE_CURRENT_LIST_DIR}/HephCommon/include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/HephCommon
    )
    install(
        DIRECTORY
            ${CMAKE_CURRENT_LIST_DIR}/HephAudio/include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/HephAudio
    )
endif()

if(HEPHAUDIO_ENABLE_TESTS)
    add_subdirectory(
        ${CMAKE_CURRENT_LIST_DIR}/dependencies/googletest
        ${CMAKE_CURRENT_BINARY_DIR}/_deps/hephaudio-googletest
    )

    file(GLOB_RECURSE HEPHAUDIO_TEST_SRC ${CMAKE_CURRENT_LIST_DIR}/test/*.cpp)
    add_executable(hephaudio_test ${HEPHAUDIO_TEST_SRC})
    target_compile_definitions(
        hephaudio_test
        PRIVATE
            HEPHAUDIO_ASSETS_DIR="${CMAKE_CURRENT_LIST_DIR}/assets"
    )
    target_link_libraries(
        hephaudio_test
        PRIVATE
            HephAudio
            GTest::gtest_main
    )

    enable_testing()
    include(GoogleTest)
    if(WIN32)
        add_custom_command(
            TARGET hephaudio_test
            POST_BUILD
            COMMAND
                ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:hephaudio_test>
                $<TARGET_FILE:hephaudio_test> $<TARGET_FILE_DIR:hephaudio_test>
            COMMAND_EXPAND_LISTS
        )
    endif()

    gtest_discover_tests(hephaudio_test DISCOVERY_MODE PRE_TEST)
endif()
