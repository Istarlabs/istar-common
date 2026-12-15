# SPDX-FileCopyrightText: 2026 Pascal Klose
# SPDX-License-Identifier: MIT

find_package(Qt6 REQUIRED COMPONENTS Test)

foreach(test bytereadertest byteunitconvertertest)
    add_executable(${test} ${test}.cpp)
    set_target_properties(${test} PROPERTIES AUTOMOC ON)
    target_link_libraries(${test} PRIVATE Istar::Core Qt6::Test)
    add_test(NAME ${test} COMMAND ${test})
endforeach()

if(TARGET Istar::Kirigami AND NOT ANDROID)
    add_executable(kirigamitest kirigamitest.cpp)
    set_target_properties(kirigamitest PROPERTIES AUTOMOC ON)
    target_link_libraries(kirigamitest PRIVATE Istar::Kirigami Qt6::Test)
    add_test(NAME kirigamitest COMMAND kirigamitest)
endif()
