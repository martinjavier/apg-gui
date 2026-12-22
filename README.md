# Advanced Password Generator (apg-gui)

**English** | [Español](README.es.md)

<p align="center">
  <img src="docs/cover-en.jpg" width="800" alt="Cover: a smiling padlock with glasses holding a key. Hassle-free, free today and forever, open source (Apache 2.0), password strength indicator, for macOS, Linux and Windows">
</p>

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

### Linux

For 64-bit (x86_64) systems from 2022 or later, download the AppImage from the [releases page](https://github.com/martinjavier/apg-gui/releases/latest). Nothing needs to be installed:

```sh
chmod +x apg-gui-*-x86_64.AppImage
./apg-gui-*-x86_64.AppImage
```

### macOS

For macOS 13 or later, on Apple Silicon and Intel, download the `.dmg` from the [releases page](https://github.com/martinjavier/apg-gui/releases/latest), open it and drag `apg-gui` to the Applications folder.

The application is not notarized by Apple, so macOS blocks it the first time. After trying to open it, go to **System Settings → Privacy & Security** and click **Open Anyway**.

### Windows

For 64-bit (x86_64) Windows, download the `.zip` from the [releases page](https://github.com/martinjavier/apg-gui/releases/latest), extract the whole folder and open `apg-gui.exe`. Nothing needs to be installed. Tested on Windows 11.

The application is not digitally signed, so Windows may show a warning before opening it. If Smart App Control is turned on, Windows may block it, and exceptions for individual applications are not possible.

## Build requirements

- CMake 3.19 or later
- A C++20 compiler
- Qt 6 (Widgets module and the Qt Linguist Tools)

## Building

Tested on Linux with GCC, on macOS with Apple Clang and on Windows with GCC (MSYS2):

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/apg-gui    # on macOS: open build/apg-gui.app
```

To build the AppImage, which only requires Docker:

```sh
./packaging/build-appimage.sh
```

To build the `.dmg` on macOS, with the Xcode tools, CMake and the official Qt 6.11 (Homebrew's is not universal):

```sh
QT_DIR=~/Qt/6.11.3/macos ./packaging/build-dmg.sh
```

On Windows, install [MSYS2](https://www.msys2.org/) and run these commands in its UCRT64 terminal. The script builds the `.zip`:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,qt6-base,qt6-tools,qt6-translations}
./packaging/build-zip.sh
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
