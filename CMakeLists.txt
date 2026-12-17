
cmake_minimum_required(VERSION 3.25)

project(FRONTIER_NEXUS_X
    VERSION 1.0.0
    DESCRIPTION "Universal Intelligent Computing and Energy Optimisation Platform"
    LANGUAGES CXX
)

# C++20 Configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build Options
option(NEXUS_BUILD_TESTS "Build project tests" ON)
option(NEXUS_ENABLE_WARNINGS "Enable compiler warnings" ON)

# Compiler Warnings
add_library(nexus_warnings INTERFACE)

if(NEXUS_ENABLE_WARNINGS)
    if(MSVC)
        target_compile_options(nexus_warnings INTERFACE /W4)
    else()
        target_compile_options(nexus_warnings INTERFACE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
        )
    endif()
endif()

# Core Include Directory
add_library(nexus_core INTERFACE)

target_include_directories(nexus_core
    INTERFACE
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(nexus_core INTERFACE cxx_std_20)

target_link_libraries(nexus_core
    INTERFACE nexus_warnings
)

# Five Strategic Intelligence Engines
set(NEXUS_ENGINES
    global_brain
    autonomous
    compatibility
    marketplace
    energy_performance
)

foreach(ENGINE IN LISTS NEXUS_ENGINES)
    set(ENGINE_DIR "${PROJECT_SOURCE_DIR}/src/${ENGINE}")

    if(EXISTS "${ENGINE_DIR}/CMakeLists.txt")
        add_subdirectory("${ENGINE_DIR}")
    endif()
endforeach()

# Testing Configuration
if(NEXUS_BUILD_TESTS AND EXISTS "${PROJECT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()

# Project Information
message(STATUS "======================================")
message(STATUS " FRONTIER NEXUS X")
message(STATUS " Version: ${PROJECT_VERSION}")
message(STATUS " C++ Standard: C++20")
message(STATUS "======================================")
