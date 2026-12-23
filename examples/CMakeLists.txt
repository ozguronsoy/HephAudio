cmake_minimum_required(VERSION 3.28)

project(hephaudio_examples)

file(GLOB EXAMPLE_FILES RELATIVE ${CMAKE_CURRENT_LIST_DIR} ${CMAKE_CURRENT_LIST_DIR}/*.cpp)
list(
    TRANSFORM EXAMPLE_FILES
    REPLACE
        "\\.cpp$"
        ""
)

if(NOT EXAMPLE_NAME IN_LIST EXAMPLE_FILES)
    list(JOIN EXAMPLE_FILES ", " EXAMPLE_LIST)
    message(FATAL_ERROR "Set EXAMPLE_NAME to one of: ${EXAMPLE_LIST}")
endif()

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX ${CMAKE_BINARY_DIR} CACHE PATH "" FORCE)
endif()
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH On)

set(HEPHAUDIO_ENABLE_STATIC On)
add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/.. HephAudio)

add_executable(${EXAMPLE_NAME} ${EXAMPLE_NAME}.cpp)
target_link_libraries(${EXAMPLE_NAME} PRIVATE HephAudio)
target_compile_definitions(
    ${EXAMPLE_NAME}
    PRIVATE
        HEPHAUDIO_ASSETS_DIR="${CMAKE_CURRENT_LIST_DIR}/../assets"
)

install(TARGETS ${EXAMPLE_NAME})
