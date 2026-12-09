cmake_minimum_required(VERSION 3.16)
project(BlackjackDemo)

set(CMAKE_CXX_STANDARD 20)

# Include path for header files
include_directories(include)

# Build the C++ demo executable
add_executable(demo
    src/BlackJack.cpp
    examples/demo.cpp
)

# Pybind11: required for the Python module
find_package(pybind11 REQUIRED)

# Build the Python module using pybind11
pybind11_add_module(blackjack_module
    bindings/blackjack_bindings.cpp
    src/BlackJack.cpp
)

# Make sure the include/ path is visible for both
target_include_directories(blackjack_module PRIVATE include)

# Set output directory für das Python-Modul auf den 'server'-Ordner
set_target_properties(blackjack_module PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/server
)