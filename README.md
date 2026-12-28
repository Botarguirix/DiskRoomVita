# DiskRoomVita

![Disc Room](docs/portada.png)

Port del Juego DiskRoom para PSVITA

> **En desarrollo (versión de prueba).** Arranca y se juega en una PS Vita real, sin haberlo jugado entero. El VPK público está en [Releases](../../releases); en las salas pesadas va a unas 25-30 imágenes por segundo.
>
> **Work in progress (test build).** It boots and plays on a real PS Vita; not yet played from start to finish. The public VPK is in [Releases](../../releases); heavy rooms run at about 25-30 fps.

## Español
Motor propio en C++ (vitaGL) que lee los archivos originales de **Disc Room** (GameMaker Studio 2.3). Aquí no hay nada del juego: hace falta tu propia copia legal de Steam.

- **Va:** menú, partida, muerte, guardar y continuar; las 108 salas se abren sin fallos; los 5 jefes y los créditos, probados por partes.
- **Añadidos (menú MODS, SELECT + START):** lista de logros, gatillos táctiles, contador de FPS, partículas y 15 letras libres.
- **En la consola (versión pública):** unas 25-30 imágenes por segundo en las salas pesadas, 96 MiB de VRAM; la primera carga tarda un par de minutos.
- **Falta:** comprobar el sonido, las demás salas y jefes en la consola, y jugarlo entero de principio a fin.

Estado detallado: [docs/ROADMAP.md](docs/ROADMAP.md) · Pruebas y archivos a copiar: [docs/TESTING.md](docs/TESTING.md) · Viabilidad: [docs/VIABILIDAD.md](docs/VIABILIDAD.md)

Compilar para la Vita (con VitaSDK y vitaGL instalados): `bash tools/vita.sh`

## English
Custom C++ engine (vitaGL) that reads the original **Disc Room** files (GameMaker Studio 2.3). No game data is included: you need your own legal Steam copy.

- **Working:** menu, gameplay, death, saving and continuing; all 108 rooms open without errors; the 5 bosses and the credits, tested piece by piece.
- **Extras (MODS menu, SELECT + START):** achievement list, touch triggers, FPS counter, particles and 15 free fonts.
- **On hardware (public build):** about 25-30 fps in heavy rooms, 96 MiB VRAM; the first boot takes a couple of minutes.
- **To do:** check sound, the remaining rooms and bosses on hardware, and play it from start to finish.

Build for the Vita (VitaSDK and vitaGL required): `bash tools/vita.sh`

## Instalar la versión pública / Installing the public build
El VPK público no lleva nada del juego ni las funciones del juego reescritas, así que va **más lento** que la versión de desarrollo. / The public build contains no game data and no rewritten game functions, so it runs **slower**.

1. Windows: doble clic en `PREPARAR.bat` (busca tu Disc Room de Steam, build 21422241, y copia sus archivos a `para_la_vita/diskroom`, sin convertirlos). / Double-click `PREPARAR.bat`.
2. Copia `diskroom` a `ux0:data/` y instala el VPK. / Copy `diskroom` to `ux0:data/` and install the VPK.

Compilarlo / Build it: `bash tools/vita.sh publico` · Paquete completo / Full package: `bash tools/paquete_publico.sh` (`dist/DiscRoomVita.zip`)

## Tu VPK personal / Your personal VPK
La herramienta compila el VPK en tu PC a partir del código de este repositorio. No convierte ni copia datos del juego. Va en el repositorio y como `DiscRoomVita_VPKpersonal.zip` en [Releases](../../releases). / The tool builds the VPK on your PC from this repository's source. It does not convert or copy game data. It is also attached to Releases as `DiscRoomVita_VPKpersonal.zip`.

| | Público / Public | Personal |
|---|---|---|
| Datos del juego dentro / Game data inside | no | no |
| Funciones del juego reescritas / Rewritten game functions | no | solo si tienes `runner/atajos.cpp` (no se publica) / only if you have it (not published) |
| LiveArea | dibujo propio / original drawing | tus imágenes / your images |

**Aviso:** sin esos archivos privados, tu VPK personal va igual de rápido que el público; solo cambia que puede llevar tus imágenes. / **Note:** without those private files, your personal VPK is just as fast as the public one; it can only add your own images.

Necesitas / You need: [VitaSDK](https://vitasdk.org) con/with vitaGL, CMake, Ninja, Python 3 (Pillow para las imágenes / for images).

Versión admitida / Supported version: Steam App 1229580, build 21422241, `data.win` SHA-256 `E5F248545DB714413592076AA050A62EFF46113127CD6623669CFA3A7B2301F1`

```
python tools/vpk_personal.py
python tools/vpk_personal.py "D:\...\Disc Room" --imagenes mis_imagenes
```
En Windows también vale `VPK_PERSONAL.bat`. El VPK sale en `build/personal/`. Imágenes opcionales (PNG): `icono.png`, `arranque.png`, `fondo.png`, `logo.png`; las que falten quedan con el dibujo libre. Después copia tus archivos con `PREPARAR.bat`, como con el público. / On Windows you can use `VPK_PERSONAL.bat`. Output goes to `build/personal/`. Then prepare your files with `PREPARAR.bat`.

## Créditos / Credits
Disc Room es de sus autores y de Devolver Digital; este proyecto no es oficial. / Disc Room belongs to its authors and Devolver Digital; this is an unofficial project.
La portada, el icono y el LiveArea públicos son dibujos propios. / Cover, icon and LiveArea are original drawings.
Fuentes / Fonts: SIL OFL, licencias en / licenses in [vita/fuentes/licencias](vita/fuentes/licencias).
