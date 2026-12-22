#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria
# SPDX-License-Identifier: Apache-2.0

# Genera dist/apg-gui-<versión>-windows-x86_64.zip. Se ejecuta en la terminal
# UCRT64 de MSYS2, con los paquetes indicados en el README.
set -euo pipefail

[[ "${MSYSTEM:-}" == UCRT64 ]] || { echo "Ejecuta este script en la terminal UCRT64 de MSYS2" >&2; exit 1; }

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
version="$(sed -n 's/.*VERSION = "\(.*\)";.*/\1/p' "$root/include/apg.hpp")"
folder="apg-gui-${version:?no se encontró VERSION en include/apg.hpp}-windows-x86_64"
name="$folder.zip"

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
app="$work/$folder"
mkdir -p "$root/dist" "$app/translations" "$app/licenses"

cmake -S "$root" -B "$work/build" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$work/build"
cp "$work/build/apg-gui.exe" "$app/"
strip "$app/apg-gui.exe"

# La aplicación solo usa Widgets: sobran los complementos de red, imagen y táctil.
windeployqt6 --release --no-translations --no-opengl-sw --no-system-d3d-compiler \
    --skip-plugin-types generic,imageformats,networkinformation,tls "$app/apg-gui.exe"

# windeployqt une las traducciones de Qt en qt_*.qm, pero la aplicación carga qtbase_*.qm.
for lang in es en de fr; do
    cp "$MINGW_PREFIX/share/qt6/translations/qtbase_$lang.qm" "$app/translations/"
done
printf '[Paths]\nPrefix = .\nPlugins = .\nTranslations = translations\n' > "$app/qt.conf"

# windeployqt tampoco copia todas las bibliotecas de MSYS2 de las que depende Qt.
find "$app" \( -name '*.exe' -o -name '*.dll' \) -exec ldd {} + \
    | grep -oE "$MINGW_PREFIX/bin/[^ ]+" | sort -u > "$work/dlls"
while read -r dll; do
    cp -n "$dll" "$app/"
done < "$work/dlls"

# Licencias de las bibliotecas incluidas. ICU guarda la suya en share/icu.
cp "$root/LICENSE" "$app/"
xargs pacman -Qqo < "$work/dlls" | sort -u > "$work/packages"
xargs pacman -Q < "$work/packages" > "$app/licenses/packages.txt"
xargs pacman -Qlq < "$work/packages" \
    | grep -E "^$MINGW_PREFIX/share/(licenses/.*[^/]|icu/.*/LICENSE)$" > "$work/licenses"
while read -r file; do
    target="${file#"$MINGW_PREFIX/share/"}"
    target="$app/licenses/${target#licenses/}"
    mkdir -p "${target%/*}"
    cp "$file" "$target"
done < "$work/licenses"

rm -f "$root/dist/$name"
(cd "$work" && cmake -E tar cf "$(cygpath -m "$root/dist/$name")" --format=zip "$folder")

(cd "$root/dist" && sha256sum "$name" > "$name.sha256")
echo "Listo: $root/dist/$name"
