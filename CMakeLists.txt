cmake_minimum_required(VERSION 3.16)
project(pong-sdl)

set(CMAKE_CXX_FLAGS "-O3 -std=c++23")

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# Create your game executable target as usual
add_executable(program)
target_sources(program
    PRIVATE
        source/main.cc
        source/random.cc
        source/ball.cc
)

target_include_directories(program
    PRIVATE
        source/
)

# Link to the actual SDL3 library.
target_link_libraries(program PRIVATE SDL3::SDL3)
