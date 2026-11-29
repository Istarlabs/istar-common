# SPDX-FileCopyrightText: 2026 Pascal Klose
# SPDX-License-Identifier: MIT

find_package(Qt6 REQUIRED COMPONENTS Test)

foreach(test bytereadertest)
    add_executable(${test} ${test}.cpp)
    set_target_properties(${test} PROPERTIES AUTOMOC ON)
    target_link_libraries(${test} PRIVATE Istar::Core Qt6::Test)
    add_test(NAME ${test} COMMAND ${test})
endforeach()
