# SPDX-FileCopyrightText: 2026 Pascal Klose
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.25)

project(istar-common VERSION 0.1.0 LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)

    # At least as strict as the projects that add the library, so a warning shows up here first. A project brings
    # its own flags; these are not forced on it.
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-Wall -Wextra -Wpedantic)
    endif()
endif()

find_package(Qt6 6.8 REQUIRED COMPONENTS Core)

# Header only: Istar::ByteReader is a handful of templates.
add_library(istar-core INTERFACE)
add_library(Istar::Core ALIAS istar-core)

target_sources(istar-core INTERFACE FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src FILES
    src/istar/core/bytereader.h
)
# Concepts.
target_compile_features(istar-core INTERFACE cxx_std_20)
target_link_libraries(istar-core INTERFACE Qt6::Core)

# The tests come with the library on its own, not when a project adds it with add_subdirectory().
option(ISTAR_COMMON_TESTS "Build the tests of istar-common" ${PROJECT_IS_TOP_LEVEL})

if(ISTAR_COMMON_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
