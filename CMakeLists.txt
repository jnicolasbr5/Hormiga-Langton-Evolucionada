cmake_minimum_required(VERSION 3.20)

# Project name and language
project(langton VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include folder
include_directories(include)

# List all source files
set(SOURCES
    src/main.cpp
    src/tape.cpp
    src/simulator.cpp
    src/ant.cpp
    src/ant_c_ddii.cpp
    src/ant_c_idid.cpp
    src/ant_h_ddii.cpp
    src/ant_h_idid.cpp
    src/tape_periodic.cpp
    src/tape_reflective.cpp
    src/tape_sliding.cpp
    include/sliding_vector.hpp
    src/svexception.cpp
)

# Create executable
add_executable(langton3 ${SOURCES})

# Optional: compiler warnings
target_compile_options(langton3 PRIVATE -Wall -Wextra -Wpedantic)