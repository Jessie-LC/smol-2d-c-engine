cmake_MINIMUM_required(VERSION 3.30)
project(SMOL2DCENGINE)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_definitions(UNICODE _UNICODE _CRT_SECURE_NO_WARNINGS)

add_executable(S2DCE)
target_compile_features(S2DCE PUBLIC c_std_23)

include_directories(
    AFTER 
    "${CMAKE_SOURCE_DIR}/../external/khronos"
    "${CMAKE_SOURCE_DIR}/../external/stb"
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(S2DCE PRIVATE -O3 -mavx2 -mfma -fno-fast-math -march=x86-64-v3)
    target_link_libraries(
        S2DCE PUBLIC
        kernel32.lib
        gdi32.lib
        user32.lib
        opengl32.lib
    )
else()
    target_compile_options(S2DCE PRIVATE -O3 -g -mavx2 -mfma -march=x86-64-v3)
    target_link_libraries(
        S2DCE PUBLIC
        kernel32.lib
        user32.lib
        opengl32.lib
    )
endif()

target_sources(
    S2DCE PRIVATE
    main.c
    softgl/state.c
    softgl/texture.c
    softgl/sprite.c
)

target_link_directories(
    S2DCE PRIVATE
)

target_include_directories(
    S2DCE PRIVATE
    "../include"
)
