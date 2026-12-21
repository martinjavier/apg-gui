# Advanced Password Generator (apg-gui)

**English** | [Español](README.es.md)

Desktop application for generating secure passwords, written in C++20 with Qt 6.

![Main window with three generated passwords](docs/screenshot-en.png)

## Features

- Length from 4 to 128 characters.
- 1 to 15 passwords at a time.
- Four character groups: uppercase, lowercase, digits and symbols.
- At least one character from each selected group.
- Entropy estimate and strength indicator.
- Copy to clipboard, either manually or automatically when generating.
- Interface in Spanish, English, German and French: switch instantly using the flags in the top right corner. Your choice is remembered.

## Security

- Random numbers come from the operating system: `getrandom` on Linux, `BCryptGenRandom` on Windows, and `arc4random_buf` on macOS and BSD.
- Rejection sampling avoids modulo bias, and a Fisher-Yates shuffle uses the same random source.
- Automatic copying is enabled by default. The clipboard is not cleared automatically, and other applications can read it.

## Download

For 64-bit (x86_64) Linux systems from 2022 or later, download the AppImage from the [releases page](https://github.com/martinjavier/apg-gui/releases/latest). Nothing needs to be installed:

```sh
chmod +x apg-gui-*-x86_64.AppImage
./apg-gui-*-x86_64.AppImage
```

## Build requirements

- CMake 3.19 or later
- A C++20 compiler
- Qt 6 (Widgets module and the Qt Linguist Tools)

## Building

Tested on Linux with GCC:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/apg-gui
```

To build the AppImage, which only requires Docker:

```sh
./packaging/build-appimage.sh
```

## Translations

The interface texts are in `translations/*.ts` and are embedded in the executable at build time. The source language is Spanish. If you change any interface text, update the catalogs and translate the new entries:

```sh
cmake --build build --target update_translations
```

## Author

Martín Javier Del Percio Santamaria — <martinjavierd@gmail.com>

## License

Copyright 2026 Martín Javier Del Percio Santamaria.

Licensed under the Apache License 2.0. See the [LICENSE](LICENSE) file.
