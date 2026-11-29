# SPDX-FileCopyrightText: 2026 Pascal Klose
# SPDX-License-Identifier: MIT

# What the top-level CMakeLists.txt of every Istarlabs KDE application starts with, right after project():
#
#     project(name VERSION 0.2 LANGUAGES CXX)
#     include(external/istar-common/cmake/IstarProject.cmake)
#     istar_git_version()
#     istar_kde_defaults(${KF_MIN_VERSION})

# The third number of the version is the git height: the commits since the project() line last changed, as
# Nerdbank.GitVersioning counts it for the .NET projects. devscripts' rpm.py counts the same way, so the package and
# the binary agree. project() names two numbers; a new minor or major is a change of that line, and the count starts
# at 0 again. Sets PROJECT_VERSION, PROJECT_VERSION_PATCH and <name>_VERSION.
function(istar_git_version)
    find_package(Git QUIET)
    set(height 0)

    if(GIT_FOUND AND EXISTS "${PROJECT_SOURCE_DIR}/.git")
        execute_process(COMMAND "${GIT_EXECUTABLE}" log -1 --format=%H -G "project\\(.*VERSION" -- CMakeLists.txt
                        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" OUTPUT_VARIABLE commit OUTPUT_STRIP_TRAILING_WHITESPACE)

        if(commit)
            set(range "${commit}..HEAD")
        else()
            set(range HEAD)
        endif()

        execute_process(COMMAND "${GIT_EXECUTABLE}" rev-list --count ${range}
                        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" OUTPUT_VARIABLE height OUTPUT_STRIP_TRAILING_WHITESPACE)

        # Every commit writes HEAD's reflog, so a build after one configures again and carries the new number.
        execute_process(COMMAND "${GIT_EXECUTABLE}" rev-parse --path-format=absolute --git-path logs/HEAD
                        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" OUTPUT_VARIABLE head_log OUTPUT_STRIP_TRAILING_WHITESPACE)

        if(EXISTS "${head_log}")
            set_property(DIRECTORY "${PROJECT_SOURCE_DIR}" APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${head_log}")
        endif()
    endif()

    set(version "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${height}")
    set(PROJECT_VERSION_PATCH ${height} PARENT_SCOPE)
    set(PROJECT_VERSION "${version}" PARENT_SCOPE)
    set(${PROJECT_NAME}_VERSION "${version}" PARENT_SCOPE)
    message(STATUS "Version ${version}")
endfunction()

# ECM and the KDE settings, then C++26 - after KDECompilerSettings, which pins the standard to 17. Deliberately without
# KDEClangFormat: it rewrites .clang-format at every configure with ECM's copy, and the Istarlabs style differs from
# it. A macro, so the includes and variables land in the calling project.
macro(istar_kde_defaults ecm_version)
    find_package(ECM ${ecm_version} REQUIRED NO_MODULE)
    set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH} ${CMAKE_MODULE_PATH})

    include(KDEInstallDirs)
    include(KDECMakeSettings)
    include(KDECompilerSettings NO_POLICY_SCOPE)
    include(FeatureSummary)

    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
endmacro()
