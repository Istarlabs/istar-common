# SPDX-FileCopyrightText: 2026 Pascal Klose
# SPDX-License-Identifier: MIT

qt_policy(SET QTP0001 NEW)
set(CMAKE_AUTOMOC ON)

qt_add_library(istar-quick STATIC)
qt_add_qml_module(istar-quick
    URI net.kurokyuu.istar
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/net/kurokyuu/istar
    SOURCES
        contrast.cpp
        contrast.h
    QML_FILES
        ConfirmDialog.qml
        FilterField.qml
)

# Bytecode only: the C++ that qmlcachegen generates otherwise uses Qt's private API, which ties an application's
# package to one Qt minor version.
set_target_properties(istar-quick PROPERTIES QT_QMLCACHEGEN_ARGUMENTS "--only-bytecode")

# qmltyperegistrar includes a registered class's header by its bare file name.
target_include_directories(istar-quick PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(istar-quick PUBLIC Qt6::Gui Qt6::Qml PRIVATE Qt6::Quick)

# A static module is only there when its plugin is linked and named in the program: plugin.cpp names it, compiled into
# whatever links Istar::Quick.
add_library(istar-quick-module INTERFACE)
add_library(Istar::Quick ALIAS istar-quick-module)
target_sources(istar-quick-module INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/plugin.cpp)
target_link_libraries(istar-quick-module INTERFACE istar-quick istar-quickplugin Qt6::Qml)
