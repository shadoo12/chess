cmake_minimum_required(VERSION 3.14)
project(chess CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(WITH_GUI "Build with the raylib GUI" ON)

add_executable(chess chess.cpp)
target_compile_options(chess PRIVATE -Wall)

if(WITH_GUI)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW ON
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib)
    target_link_libraries(chess PRIVATE raylib)
else()
    target_compile_definitions(chess PRIVATE NO_GUI)
endif()