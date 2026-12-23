cmake_minimum_required(VERSION 3.28)

set(GTEST_VERSION 1.18.0)

project(
    hephaudio_googletest
    LANGUAGES
        C
        CXX
)

include(FetchContent)

set(BUILD_GMOCK OFF)
set(INSTALL_GTEST OFF)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v${GTEST_VERSION}
    GIT_SHALLOW TRUE
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(googletest)
