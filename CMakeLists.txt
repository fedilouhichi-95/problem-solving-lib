cmake_minimum_required(VERSION 3.14)
project(psl VERSION 0.1.0 LANGUAGES CXX DESCRIPTION "Header-only C++17 Problem Solving Library")

# C++17 Standard Enforcement
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(BUILD_TESTS "Build psl test suite" ON)
option(BUILD_EXAMPLES "Build psl code examples" OFF)

# Define header-only INTERFACE library
add_library(psl INTERFACE)
add_library(psl::psl ALIAS psl)

target_include_directories(psl
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(psl
    INTERFACE
        cxx_std_17
)

if(MSVC)
    target_compile_options(psl INTERFACE /W4 /WX)
else()
    target_compile_options(psl INTERFACE -Wall -Wextra -Werror)
endif()

# Subdirectories conditional inclusion
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
