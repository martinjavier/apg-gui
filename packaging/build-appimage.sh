#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria
# SPDX-License-Identifier: Apache-2.0

# Genera dist/apg-gui-<versión>-x86_64.AppImage. Solo requiere Docker.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
version="$(sed -n 's/.*VERSION = "\(.*\)";.*/\1/p' "$root/include/apg.hpp")"
name="apg-gui-${version:?no se encontró VERSION en include/apg.hpp}-x86_64.AppImage"

mkdir -p "$root/dist"
docker build -t apg-gui-appimage - < "$root/packaging/Dockerfile"

# El código se monta en solo lectura; únicamente se escribe en dist/.
docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp \
    -e LINUXDEPLOY_OUTPUT_VERSION="$version" -e LDAI_OUTPUT="$name" \
    --mount "type=bind,source=$root,target=/src,readonly" \
    --mount "type=bind,source=$root/dist,target=/dist" \
    -w /tmp apg-gui-appimage bash -euc '
        cmake -S /src -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
        cmake --build build -j"$(nproc)"
        DESTDIR=/tmp/AppDir cmake --install build --strip
        # Qt la necesita y linuxdeploy la omite, pero muchas distribuciones no la
        # instalan por defecto.
        install -Dm755 /usr/lib/x86_64-linux-gnu/libOpenGL.so.0 -t AppDir/usr/lib
        linuxdeploy --appdir AppDir --plugin qt --output appimage \
            --desktop-file AppDir/usr/share/applications/apg-gui.desktop
        cp "$LDAI_OUTPUT" /dist/
    '

(cd "$root/dist" && sha256sum "$name" > "$name.sha256")
echo "Listo: $root/dist/$name"
