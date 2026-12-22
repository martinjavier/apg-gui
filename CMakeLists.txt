# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.19)

# macOS mínimo que admite la versión de Qt usada para el .dmg. Debe definirse
# antes de project() y se ignora en otros sistemas.
set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0" CACHE STRING "Versión mínima de macOS")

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

# Paquete .app de macOS
if(APPLE)
    file(STRINGS include/apg.hpp version_line REGEX "VERSION = \"")
    string(REGEX REPLACE ".*\"(.*)\".*" "\\1" apg_version "${version_line}")
    set(icns "${CMAKE_CURRENT_SOURCE_DIR}/packaging/apg-gui.icns")
    target_sources(apg-gui PRIVATE "${icns}")
    set_source_files_properties("${icns}" PROPERTIES
        MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(apg-gui PROPERTIES
        MACOSX_BUNDLE ON
        INSTALL_RPATH "@executable_path/../Frameworks"
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/packaging/Info.plist.in"
        MACOSX_BUNDLE_BUNDLE_NAME "apg-gui"
        MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.martinjavier.apg-gui"
        MACOSX_BUNDLE_ICON_FILE "apg-gui.icns"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${apg_version}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${apg_version}"
        MACOSX_BUNDLE_COPYRIGHT "Copyright 2026 Martín Javier Del Percio Santamaria")
endif()

# Windows: sin ventana de consola, con BCryptGenRandom y sin las macros min/max
# de windows.h, que chocan con std::numeric_limits
if(WIN32)
    set_target_properties(apg-gui PROPERTIES WIN32_EXECUTABLE ON)
    target_link_libraries(apg-gui PRIVATE bcrypt)
    target_compile_definitions(apg-gui PRIVATE NOMINMAX)
endif()

# Advertencias del compilador
if(MSVC)
    target_compile_options(apg-gui PRIVATE /W4)
else()
    target_compile_options(apg-gui PRIVATE -Wall -Wextra -Wpedantic)
endif()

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
install(TARGETS apg-gui BUNDLE DESTINATION .)
if(NOT APPLE)
    install(FILES packaging/apg-gui.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES packaging/apg-gui.svg
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
endif()
