# Generador Avanzado de Contraseñas (apg-gui)

Aplicación de escritorio para generar contraseñas seguras, escrita en C++20 con Qt 6.

## Características

- Longitud de 4 a 128 caracteres.
- De 1 a 15 contraseñas por generación.
- Cuatro grupos de caracteres: mayúsculas, minúsculas, dígitos y símbolos.
- Al menos un carácter de cada grupo utilizado.
- Estimación de la entropía e indicador de fuerza.
- Copia al portapapeles, manual o automática al generar.

## Seguridad

- Los números aleatorios provienen del sistema operativo: `getrandom` en Linux, `BCryptGenRandom` en Windows y `arc4random_buf` en macOS y BSD.
- Se usa muestreo por rechazo para evitar el sesgo de módulo, y una mezcla Fisher-Yates con la misma fuente aleatoria.
- La copia automática está activada por defecto. El portapapeles no se borra solo, y otras aplicaciones pueden leerlo.

## Requisitos

- CMake 3.19 o superior
- Un compilador compatible con C++20
- Qt 6 (módulo Widgets)

## Compilación

Probado en Linux con GCC:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/apg-gui
```

## Problemas conocidos

- Desmarcar un grupo de caracteres no tiene efecto: siempre se usan los cuatro.

## Autor

Martín Javier Del Percio Santamaria — <martinjavierd@gmail.com>

## Licencia

Copyright 2026 Martín Javier Del Percio Santamaria.

Distribuido bajo la licencia Apache 2.0. Consulta el archivo [LICENSE](LICENSE).
