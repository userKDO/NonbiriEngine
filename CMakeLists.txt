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

# NonbiriCore library
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "Core/src/*.cpp")

add_library(NonbiriCore STATIC ${CORE_SOURCES})

# PUBLIC: headers from Core/include visible to core and main.cpp
# PRIVATE: header from Core/src available only inside the core
target_include_directories(NonbiriCore
	PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Core/include"
	PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Core/src"
)

target_link_libraries(NonbiriCore
	PUBLIC
		SDL3::SDL3
		flecs::flecs_static
)

add_executable(NonbiriApp main.cpp)

target_link_libraries(NonbiriApp PRIVATE NonbiriCore)

option(NONBIRI_BUILD_TESTS "Build Nonbiri engine tests" OFF)
if(NONBIRI_BUILD_TESTS)
    enable_testing()
    add_executable(NonbiriAudioTests tests/AudioTests.cpp)
    target_include_directories(NonbiriAudioTests PRIVATE "Core/src")
    target_link_libraries(NonbiriAudioTests PRIVATE NonbiriCore)

    add_test(NAME Audio.Playback COMMAND NonbiriAudioTests)
    add_test(NAME Audio.Unavailable COMMAND NonbiriAudioTests unavailable)
    set_tests_properties(Audio.Playback PROPERTIES
        ENVIRONMENT "SDL_AUDIO_DRIVER=dummy;SDL_VIDEO_DRIVER=dummy;SDL_RENDER_DRIVER=software")
    set_tests_properties(Audio.Unavailable PROPERTIES
        ENVIRONMENT "SDL_AUDIO_DRIVER=nonbiri-missing;SDL_VIDEO_DRIVER=dummy;SDL_RENDER_DRIVER=software")
endif()
