cmake_minimum_required(VERSION 3.24)
project(MemoryGame LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_GRAPHICAL_GAME "Build the Raylib application" ON)

if(BUILD_GRAPHICAL_GAME)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(raylib)
    add_executable(MemoryGame main.cpp game.cpp ui.cpp)
    target_link_libraries(MemoryGame PRIVATE raylib)
endif()

add_executable(MemoryGameTests tests.cpp game.cpp)
enable_testing()
add_test(NAME GameRules COMMAND MemoryGameTests)
