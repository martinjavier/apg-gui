# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.19)
project(apg-gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)          # necesario para Q_OBJECT

find_package(Qt6 REQUIRED COMPONENTS Widgets LinguistTools)

add_executable(apg-gui
    src/main.cpp
    src/MainWindow.cpp
    src/apg.cpp
)

target_include_directories(apg-gui PRIVATE include)
target_link_libraries(apg-gui PRIVATE Qt6::Widgets)

# Símbolos y depuración
target_compile_options(apg-gui PRIVATE -Wall -Wextra -Wpedantic)

# Traducciones, incrustadas en el ejecutable bajo :/i18n.
# No se usa qt_add_translations porque falla si la ruta del proyecto tiene
# espacios (comprobado con Qt 6.12.1).
# Tras cambiar textos: cmake --build build --target update_translations
set(TS_FILES)
set(QM_FILES)
foreach(lang IN ITEMS en de fr)
    set(ts "${CMAKE_CURRENT_SOURCE_DIR}/translations/apg-gui_${lang}.ts")
    set(qm "${CMAKE_CURRENT_BINARY_DIR}/apg-gui_${lang}.qm")
    add_custom_command(OUTPUT "${qm}"
        COMMAND Qt6::lrelease "${ts}" -qm "${qm}"
        DEPENDS "${ts}"
        VERBATIM)
    list(APPEND TS_FILES "${ts}")
    list(APPEND QM_FILES "${qm}")
endforeach()

qt_add_resources(apg-gui "translations"
    PREFIX "/i18n"
    BASE "${CMAKE_CURRENT_BINARY_DIR}"
    FILES ${QM_FILES})

add_custom_target(update_translations
    COMMAND Qt6::lupdate "${CMAKE_CURRENT_SOURCE_DIR}/src"
            -source-language es -locations none -no-obsolete -ts ${TS_FILES}
    VERBATIM)

# Instalación
include(GNUInstallDirs)
install(TARGETS apg-gui)
install(FILES packaging/apg-gui.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
install(FILES packaging/apg-gui.svg
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
