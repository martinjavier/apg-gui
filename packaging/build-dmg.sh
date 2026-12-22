#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria
# SPDX-License-Identifier: Apache-2.0

# Genera dist/apg-gui-<versión>-macos-universal.dmg. Requiere las herramientas
# de Xcode, CMake y el Qt 6 oficial, que es universal (el de Homebrew no).
# Uso: QT_DIR=~/Qt/6.11.3/macos ./packaging/build-dmg.sh
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
qt="${QT_DIR:?define QT_DIR con la ruta de Qt para macOS}"
version="$(sed -n 's/.*VERSION = "\(.*\)";.*/\1/p' "$root/include/apg.hpp")"
name="apg-gui-${version:?no se encontró VERSION en include/apg.hpp}-macos-universal.dmg"

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
mkdir -p "$root/dist"

cmake -S "$root" -B "$work/build" -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$qt" "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64"
cmake --build "$work/build" -j"$(sysctl -n hw.ncpu)"
cmake --install "$work/build" --prefix "$work/dmg" --strip

app="$work/dmg/apg-gui.app"
"$qt/bin/macdeployqt" "$app" "-libpath=$qt/lib" -no-codesign

# macdeployqt no copia las traducciones de Qt (menú de la aplicación y diálogos).
mkdir -p "$app/Contents/Resources/translations"
for lang in es en de fr; do
    cp "$qt/translations/qtbase_$lang.qm" "$app/Contents/Resources/translations/"
done
printf '[Paths]\nPlugins = PlugIns\nTranslations = Resources/translations\n' \
    > "$app/Contents/Resources/qt.conf"

# Firma ad hoc: obligatoria en Apple Silicon, pero no equivale a la
# notarización de Apple, que exige una cuenta de desarrollador de pago.
codesign --force --deep --sign - "$app"
codesign --verify --deep --strict "$app"

cp "$root/LICENSE" "$work/dmg/"
ln -s /Applications "$work/dmg/Applications"
hdiutil create -volname "apg-gui $version" -srcfolder "$work/dmg" \
    -fs HFS+ -format UDZO -ov "$root/dist/$name"

(cd "$root/dist" && shasum -a 256 "$name" > "$name.sha256")
echo "Listo: $root/dist/$name"
