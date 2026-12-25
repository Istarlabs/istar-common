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

# Header only: a handful of templates and short functions.
add_library(istar-core INTERFACE)
add_library(Istar::Core ALIAS istar-core)

target_sources(istar-core INTERFACE FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src FILES
    src/istar/core/bytereader.h
    src/istar/core/byteunitconverter.h
    src/istar/core/calendardifference.h
    src/istar/core/writefile.h
)
# Concepts.
target_compile_features(istar-core INTERFACE cxx_std_20)
target_link_libraries(istar-core INTERFACE Qt6::Core)

# What the Kirigami applications set up alike. Off unless asked for, so a data library that adds istar-common does
# not need KDE Frameworks: an application sets ISTAR_COMMON_KIRIGAMI before it adds this directory - and before any
# library that adds it too, since only the first add counts.
option(ISTAR_COMMON_KIRIGAMI "Build Istar::Kirigami" ${PROJECT_IS_TOP_LEVEL})

if(ISTAR_COMMON_KIRIGAMI)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Gui Quick QuickControls2)
    find_package(KF6CoreAddons 6.0 REQUIRED)

    add_library(istar-kirigami STATIC
        src/istar/kirigami/aboutdata.cpp
        src/istar/kirigami/aboutdata.h
        src/istar/kirigami/application.cpp
        src/istar/kirigami/application.h
    )
    add_library(Istar::Kirigami ALIAS istar-kirigami)

    target_include_directories(istar-kirigami PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(istar-kirigami PUBLIC Qt6::Gui KF6::CoreAddons PRIVATE Qt6::Quick Qt6::QuickControls2)
    set_target_properties(istar-kirigami PROPERTIES POSITION_INDEPENDENT_CODE ON AUTOMOC ON)

    # The session bus and the window manager's activation do not exist on Android.
    if(NOT ANDROID)
        find_package(Qt6 6.8 REQUIRED COMPONENTS DBus)
        find_package(KF6WindowSystem 6.0 REQUIRED)

        target_sources(istar-kirigami PRIVATE
            src/istar/kirigami/sessionbus.cpp
            src/istar/kirigami/sessionbus.h
            src/istar/kirigami/taskprogress.cpp
            src/istar/kirigami/taskprogress.h
        )
        target_link_libraries(istar-kirigami PUBLIC Qt6::DBus PRIVATE KF6::WindowSystem)
    endif()

    # The QML module. Kirigami is only loaded at run time, but a program without it would open no window.
    find_package(Qt6 6.8 REQUIRED COMPONENTS Qml)
    find_package(KF6Kirigami 6.0 REQUIRED)
    add_subdirectory(src/istar/quick)
endif()

# The tests come with the library on its own, not when a project adds it with add_subdirectory().
option(ISTAR_COMMON_TESTS "Build the tests of istar-common" ${PROJECT_IS_TOP_LEVEL})

if(ISTAR_COMMON_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
