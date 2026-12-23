# DiskRoomVita

![Disc Room](docs/portada.png)

Port del Juego DiskRoom para PSVITA

> **En desarrollo.** De momento solo se ha probado en PC y en el emulador Vita3K; **todavía no en una PS Vita real**. No hay VPK para descargar.
>
> **Work in progress.** So far tested only on PC and in the Vita3K emulator, **not yet on a real PS Vita**. There is no VPK to download.

## Español
Motor propio en C++ (vitaGL) que lee los archivos originales de **Disc Room** (GameMaker Studio 2.3). Aquí no hay nada del juego: hace falta tu propia copia legal de Steam.

- **Va:** menú, partida, muerte, guardar y continuar; las 108 salas se abren sin fallos; los 5 jefes y los créditos, probados por partes.
- **Añadidos (menú MODS, SELECT + START):** lista de logros, gatillos táctiles, contador de FPS, partículas y 15 letras libres.
- **Falta:** probarlo en la consola, medir los 60 fps, la RAM y la VRAM, y jugarlo entero de principio a fin.

Estado detallado: [docs/ROADMAP.md](docs/ROADMAP.md) · Pruebas y archivos a copiar: [docs/TESTING.md](docs/TESTING.md) · Viabilidad: [docs/VIABILIDAD.md](docs/VIABILIDAD.md)

Compilar para la Vita (con VitaSDK y vitaGL instalados): `bash tools/vita.sh`

## English
Custom C++ engine (vitaGL) that reads the original **Disc Room** files (GameMaker Studio 2.3). No game data is included: you need your own legal Steam copy.

- **Working:** menu, gameplay, death, saving and continuing; all 108 rooms open without errors; the 5 bosses and the credits, tested piece by piece.
- **Extras (MODS menu, SELECT + START):** achievement list, touch triggers, FPS counter, particles and 15 free fonts.
- **To do:** test on real hardware, measure 60 fps, RAM and VRAM, and play it from start to finish.

Build for the Vita (VitaSDK and vitaGL required): `bash tools/vita.sh`

## Créditos / Credits
Disc Room es de sus autores y de Devolver Digital; este proyecto no es oficial. / Disc Room belongs to its authors and Devolver Digital; this is an unofficial project.
La imagen de portada es arte oficial del juego y pertenece a sus autores. / The cover image is official game art and belongs to its authors.
Fuentes / Fonts: SIL OFL, licencias en / licenses in [vita/fuentes/licencias](vita/fuentes/licencias).
