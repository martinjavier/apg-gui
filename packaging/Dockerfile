# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria
# SPDX-License-Identifier: Apache-2.0

# Se compila en una distribución antigua a propósito: un AppImage solo funciona
# en sistemas con una glibc igual o más reciente que la del entorno de compilación.
FROM ubuntu:22.04

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential ca-certificates cmake curl desktop-file-utils file \
        libgl1-mesa-dev qmake6 qt6-base-dev qt6-l10n-tools qt6-tools-dev \
        qt6-tools-dev-tools qt6-translations-l10n \
    && rm -rf /var/lib/apt/lists/*

RUN cd /usr/local/bin \
    && curl -fsSL -o linuxdeploy https://github.com/linuxdeploy/linuxdeploy/releases/download/1-alpha-20251107-1/linuxdeploy-x86_64.AppImage \
    && curl -fsSL -o linuxdeploy-plugin-qt https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/1-alpha-20250213-1/linuxdeploy-plugin-qt-x86_64.AppImage \
    && echo "c20cd71e3a4e3b80c3483cef793cda3f4e990aca14014d23c544ca3ce1270b4d  linuxdeploy" | sha256sum -c \
    && echo "15106be885c1c48a021198e7e1e9a48ce9d02a86dd0a1848f00bdbf3c1c92724  linuxdeploy-plugin-qt" | sha256sum -c \
    && chmod +x linuxdeploy linuxdeploy-plugin-qt

# Los contenedores no tienen FUSE: las herramientas se extraen para ejecutarse.
ENV APPIMAGE_EXTRACT_AND_RUN=1 QMAKE=/usr/bin/qmake6
