# Generador Avanzado de Contraseñas (apg-gui)

[English](README.md) | **Español**

<p align="center">
  <img src="docs/cover.jpg" width="800" alt="Carátula: un candado sonriente con gafas que sostiene una llave. Sin complicaciones, gratis hoy y siempre, código abierto (Apache 2.0), indicador de fuerza de las contraseñas, para macOS, Linux y Windows">
</p>

Aplicación de escritorio para generar contraseñas seguras, escrita en C++20 con Qt 6.

![Ventana principal con tres contraseñas generadas](docs/screenshot-es.png)

## Características

- Longitud de 4 a 128 caracteres.
- De 1 a 15 contraseñas por generación.
- Cuatro grupos de caracteres: mayúsculas, minúsculas, dígitos y símbolos.
- Al menos un carácter de cada grupo seleccionado.
- Estimación de la entropía e indicador de fuerza.
- Copia al portapapeles, manual o automática al generar.
- Interfaz en español, inglés, alemán y francés: se cambia al instante con las banderas de la esquina superior derecha, y la elección se recuerda.

## Seguridad

- Los números aleatorios provienen del sistema operativo: `getrandom` en Linux, `BCryptGenRandom` en Windows y `arc4random_buf` en macOS y BSD.
- Se usa muestreo por rechazo para evitar el sesgo de módulo, y una mezcla Fisher-Yates con la misma fuente aleatoria.
- La copia automática está activada por defecto. El portapapeles no se borra solo, y otras aplicaciones pueden leerlo.

## Descarga

### Linux

Para sistemas de 64 bits (x86_64) de 2022 o posteriores, descarga el AppImage desde la [página de releases](https://github.com/martinjavier/apg-gui/releases/latest). No hay que instalar nada:

```sh
chmod +x apg-gui-*-x86_64.AppImage
./apg-gui-*-x86_64.AppImage
```

### macOS

Para macOS 13 o posterior, en Apple Silicon e Intel, descarga el `.dmg` desde la [página de releases](https://github.com/martinjavier/apg-gui/releases/latest), ábrelo y arrastra `apg-gui` a la carpeta Aplicaciones.

La aplicación no está notarizada por Apple, así que macOS la bloquea la primera vez. Después de intentar abrirla, ve a **Ajustes del Sistema → Privacidad y seguridad** y pulsa **Abrir igualmente**.

### Windows

Para Windows de 64 bits (x86_64), descarga el `.zip` desde la [página de releases](https://github.com/martinjavier/apg-gui/releases/latest), extrae la carpeta completa y abre `apg-gui.exe`. No hay que instalar nada. Probado en Windows 11.

La aplicación no está firmada digitalmente, así que Windows puede mostrar un aviso antes de abrirla. Si el Control inteligente de aplicaciones está activado, Windows puede bloquearla, y no permite excepciones para aplicaciones concretas.

## Requisitos de compilación

- CMake 3.19 o superior
- Un compilador compatible con C++20
- Qt 6 (módulo Widgets y herramientas de traducción, Qt Linguist Tools)

## Compilación

Probado en Linux con GCC, en macOS con Apple Clang y en Windows con GCC (MSYS2):

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/apg-gui    # en macOS: open build/apg-gui.app
```

Para generar el AppImage, que solo requiere Docker:

```sh
./packaging/build-appimage.sh
```

Para generar el `.dmg` en macOS, con las herramientas de Xcode, CMake y el Qt 6.11 oficial (el de Homebrew no es universal):

```sh
QT_DIR=~/Qt/6.11.3/macos ./packaging/build-dmg.sh
```

En Windows, instala [MSYS2](https://www.msys2.org/) y ejecuta estos comandos en su terminal UCRT64. El script genera el `.zip`:

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,qt6-base,qt6-tools,qt6-translations}
./packaging/build-zip.sh
```

## Traducciones

Los textos de la interfaz están en `translations/*.ts` y se incrustan en el ejecutable al compilar. El idioma original es el español. Si cambias algún texto de la interfaz, actualiza los catálogos y traduce las entradas nuevas:

```sh
cmake --build build --target update_translations
```

## Autor

Martín Javier Del Percio Santamaria — <martinjavierd@gmail.com>

## Licencia

Copyright 2026 Martín Javier Del Percio Santamaria.

Distribuido bajo la licencia Apache 2.0. Consulta el archivo [LICENSE](LICENSE).
