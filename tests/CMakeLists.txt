# SPDX-FileCopyrightText: 2026 Pascal Klose
# SPDX-License-Identifier: MIT

find_package(Qt6 REQUIRED COMPONENTS Test)

foreach(test bytereadertest byteunitconvertertest calendardifferencetest writefiletest)
    add_executable(${test} ${test}.cpp)
    set_target_properties(${test} PROPERTIES AUTOMOC ON)
    target_link_libraries(${test} PRIVATE Istar::Core Qt6::Test)
    add_test(NAME ${test} COMMAND ${test})
endforeach()

if(TARGET Istar::Quick AND NOT ANDROID)
    find_package(Qt6 REQUIRED COMPONENTS QuickTest)

    # Loads the module as an application does: linked, and imported by its name.
    add_executable(quicktest quick/quicktest.cpp)
    target_link_libraries(quicktest PRIVATE Istar::Quick Qt6::QuickTest)
    target_compile_definitions(quicktest PRIVATE QUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/quick")
    add_test(NAME quicktest COMMAND quicktest)
    set_tests_properties(quicktest PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_CONTROLS_STYLE=Basic")
endif()

if(TARGET Istar::Kirigami AND NOT ANDROID)
    add_executable(kirigamitest kirigamitest.cpp)
    set_target_properties(kirigamitest PROPERTIES AUTOMOC ON)
    target_link_libraries(kirigamitest PRIVATE Istar::Kirigami Qt6::Test)
    add_test(NAME kirigamitest COMMAND kirigamitest)

    # It stands in for the tray, whose name is taken on the user's own bus.
    find_program(DBUS_RUN_SESSION dbus-run-session)

    if(DBUS_RUN_SESSION)
        add_executable(sessionbustest sessionbustest.cpp)
        set_target_properties(sessionbustest PROPERTIES AUTOMOC ON)
        target_link_libraries(sessionbustest PRIVATE Istar::Kirigami Qt6::Test)
        add_test(NAME sessionbustest COMMAND ${DBUS_RUN_SESSION} -- $<TARGET_FILE:sessionbustest>)
        set_tests_properties(sessionbustest PROPERTIES ENVIRONMENT ISTAR_TEST_PRIVATE_BUS=1)
    endif()
endif()
