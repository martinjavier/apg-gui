# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.19)
project(apg-gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)          # necesario para Q_OBJECT

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(apg-gui
    src/main.cpp
    src/MainWindow.cpp
    src/apg.cpp
)

target_include_directories(apg-gui PRIVATE include)
target_link_libraries(apg-gui PRIVATE Qt6::Widgets)

# Símbolos y depuración
target_compile_options(apg-gui PRIVATE -Wall -Wextra -Wpedantic)
