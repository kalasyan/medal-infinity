<div align="center">

<img src="launcher/icon.png" alt="Medal Infinity" width="128">

# Medal Infinity

Versión nativa para Android del juego de GameCube *Medabots Infinity*, en inglés y en español

[![Disponible en Recompa](https://recompa.app/badge.svg)](https://recompa.app/port/medal-infinity/)

[English](README.md)

</div>

**El juego no está incluido.** Necesitas tu propio disco de EE. UU. Es un proyecto de aficionados, no oficial. No tiene relación con los dueños del juego ni su respaldo.

## Basado en el port de Nimbus

Es una versión modificada de **[Bionicle-GC-Recomp](https://github.com/thebabyhippo303/Bionicle-GC-Recomp)**, de
**[thebabyhippo303 y Nimbus Recomp Project](https://nimbusrecomp.org)**, a través de nuestra
[versión para el disco europeo](https://github.com/kalasyan/bionicle-gc-recomp-eu). Ellos hicieron el port del que parte, sus launchers y todas las herramientas en las que se apoya:

- [Nimbus Lifter](https://github.com/thebabyhippo303/Nimbus-Lifter), que traduce a C el código PowerPC del juego
- [Kami-No-Shinden](https://github.com/thebabyhippo303/Kami-No-Shinden), que hace de GameCube
- [Eye of Providence](https://github.com/thebabyhippo303/eye-of-providence), que dibuja con Vulkan

Ellos no han hecho ni respaldan esta versión: cuenta aquí sus problemas, no a ellos.

## Jugar en Android

Necesitas Android 11 o posterior en un aparato ARM de 64 bits con Vulkan 1.1, y tu propio disco: el de **EE. UU.**, con código **`GM6EE9`**. No funciona ninguna otra versión.

1. Descarga la APK de la [última release](https://github.com/kalasyan/medal-infinity/releases/latest) e instálala. También puedes [compilarla](#compilación).
2. Ábrela, toca **Elegir disco…** y elige tu disco: ISO, GCM, NKit, RVZ, WIA, CISO o GCZ, o un ZIP, 7z o RAR con uno dentro. La app lo comprueba.
3. Toca **Jugar**. **Idioma**, en la misma pantalla, elige entre inglés y español.

La app no necesita acceso a todos tus archivos. Solo lo pide si usas **Buscar archivos**, que busca el disco por su cuenta.

## Estado

**Jugable en Android** (versión 0.1.3. La parte del juego es la de la 0.1.2, probada jugando en una AYN Thor y una AYANEO KONKR Pocket FIT).

| | |
| :--- | :--- |
| Velocidad | 60 fps en las dos |
| Imagen, música y efectos | Funcionan |
| Juego entero | Aún no se ha jugado hasta el final |
| Linux y Windows | Sin probar |

## El texto en español

El disco no trae español. En `text/es` está nuestra propia traducción, mensaje a mensaje, y en `text/letters.json` cómo se montan las letras que les faltan a las
fuentes del juego. La app la pone encima del disco en memoria y nunca escribe en tu archivo. Unas pocas palabras son imágenes del juego y siguen en inglés, como TIME y
los rótulos de la pantalla de resultados.

## Qué cambia esta versión

Además del propio juego y del texto en español, respecto al port de Nimbus (cambios desde el 30-12-2026; todos en [`patches/`](patches) y en el historial):

- Las canciones se leen a la velocidad del lector, así que la música sigue después de una pausa.
- En las GPU de Qualcomm se repiten los ajustes de dibujo tras cada cambio de pipeline; sin eso faltaban partes de la imagen.
- El disco que eliges se lee con el permiso que da Android para ese archivo.
- El primer mando que usas es el jugador 1.
- Las pantallas de la app también están en español.

## Compilación

    python3 build.py package --disc DISC --platform android --as-released

En [`docs/BUILDING.md`](docs/BUILDING.md) (en inglés) está lo que hace falta.

## Sin datos del juego

En este repositorio no hay código ni gráficos del juego. La app de las releases lleva el programa del juego traducido a código nativo, pero no el disco ni sus
gráficos, sonido o vídeos: sin un disco no funciona.

## Licencia

**GPL-3.0-only** ([`LICENSE`](LICENSE)), la misma que el original. Las partes de terceros están en [`PROVENANCE.md`](PROVENANCE.md), con sus licencias en `LICENSES/`.
El juego y su nombre son de sus dueños.

Los juegos de Game Boy Advance de la serie están en [Medal Core](https://github.com/kalasyan/medal-core).
