cmake_minimum_required(VERSION 3.28)

set(POCKETFFT_COMMIT 2b80f5e8f323e5c5f5aa8f4f579265d9c364728d)

project(hephaudio_pocketfft LANGUAGES CXX)

find_path(HEPHAUDIO_POCKETFFT_INCLUDE_DIR pocketfft_hdronly.h)
if(HEPHAUDIO_POCKETFFT_INCLUDE_DIR)
    message(
        STATUS
        "Using the pocketfft installed in the system: ${HEPHAUDIO_POCKETFFT_INCLUDE_DIR}"
    )
else()
    include(FetchContent)
    FetchContent_Declare(
        pocketfft
        URL
            https://github.com/mreineck/pocketfft/archive/${POCKETFFT_COMMIT}.tar.gz
        URL_HASH SHA256=32c7add122bd69bfa6d748e324a6fd4c011742c2b79cc07cb7ac27c3d8ae2e16
    )
    FetchContent_MakeAvailable(pocketfft)
    set(HEPHAUDIO_POCKETFFT_INCLUDE_DIR ${pocketfft_SOURCE_DIR})
endif()

add_library(hephaudio_pocketfft INTERFACE)
target_include_directories(hephaudio_pocketfft INTERFACE ${HEPHAUDIO_POCKETFFT_INCLUDE_DIR})
target_compile_definitions(hephaudio_pocketfft INTERFACE POCKETFFT_NO_MULTITHREADING)
