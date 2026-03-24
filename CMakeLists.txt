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
    include/dispersion_function.hpp
    include/doble_dispersion.hpp
    include/dynamic_sequence.hpp
    include/exploracion_cuadratica.hpp
    include/exploracion_lineal.hpp
    include/exploration_function.hpp
    include/hash_table.hpp
    include/modulo.hpp
    include/nif.hpp
    include/pseudoaleatoria.hpp
    include/redispersion.hpp
    include/sequence.hpp
    include/static_sequence.hpp
    include/suma.hpp
    include/persona.hpp
)

# Create executable
add_executable(hash ${SOURCES})

# Optional: compiler warnings
target_compile_options(hash PRIVATE -Wall -Wextra -Wpedantic)