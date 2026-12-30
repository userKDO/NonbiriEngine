cmake_minimum_required(VERSION 3.20)

project(NonbiriEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
    flecs
    GIT_REPOSITORY https://github.com/SanderMertens/flecs.git
    GIT_TAG v4.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(flecs)

find_package(SDL3 CONFIG REQUIRED COMPONENTS SDL3-shared)

FetchContent_Declare(
    dear_imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG docking
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(dear_imgui)

add_library(dear_imgui STATIC
    ${dear_imgui_SOURCE_DIR}/imgui.cpp
    ${dear_imgui_SOURCE_DIR}/imgui_demo.cpp
    ${dear_imgui_SOURCE_DIR}/imgui_draw.cpp
    ${dear_imgui_SOURCE_DIR}/imgui_tables.cpp
    ${dear_imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${dear_imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${dear_imgui_SOURCE_DIR}/backends/imgui_impl_sdlgpu3.cpp
)

target_include_directories(dear_imgui PUBLIC
    ${dear_imgui_SOURCE_DIR}
    ${dear_imgui_SOURCE_DIR}/backends
)

target_link_libraries(dear_imgui PUBLIC SDL3::SDL3)

# Shaders
find_program(GLSLC glslc REQUIRED)

set(SHADER_OUT_DIR "${CMAKE_BINARY_DIR}/Shaders")
file(MAKE_DIRECTORY ${SHADER_OUT_DIR})

add_custom_command(
    OUTPUT "${SHADER_OUT_DIR}/rect.vert.spv"
    COMMAND ${GLSLC} -x glsl -fshader-stage=vert -fentry-point=main "${CMAKE_CURRENT_SOURCE_DIR}/Core/include/Shaders/rect.vert.hlsl" -o "${SHADER_OUT_DIR}/rect.vert.spv"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Core/include/Shaders/rect.vert.hlsl"
)

add_custom_command(
    OUTPUT "${SHADER_OUT_DIR}/rect.frag.spv"
    COMMAND ${GLSLC} -x glsl -fshader-stage=frag -fentry-point=main "${CMAKE_CURRENT_SOURCE_DIR}/Core/include/Shaders/rect.frag.hlsl" -o "${SHADER_OUT_DIR}/rect.frag.spv"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Core/include/Shaders/rect.frag.hlsl"
)

add_custom_target(CompileShaders DEPENDS
    "${SHADER_OUT_DIR}/rect.vert.spv"
    "${SHADER_OUT_DIR}/rect.frag.spv"
)

# NonbiriCore library
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "Core/src/*.cpp")

add_library(NonbiriCore STATIC ${CORE_SOURCES})

add_dependencies(NonbiriCore CompileShaders)
target_compile_definitions(NonbiriCore PRIVATE SHADER_DIR="${SHADER_OUT_DIR}")

target_include_directories(NonbiriCore
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Core/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Core/src"
)

target_link_libraries(NonbiriCore
    PUBLIC
        SDL3::SDL3
        flecs::flecs_static
        dear_imgui
)

add_executable(NonbiriApp main.cpp)

target_link_libraries(NonbiriApp PRIVATE NonbiriCore)
