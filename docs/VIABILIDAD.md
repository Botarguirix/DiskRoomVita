# Viabilidad: Disc Room en PS Vita

| Dato | Valor |
|---|---|
| Tienda, App ID, build | Steam · 1229580 · 21422241 |
| Archivo principal, tamaño, SHA-256 | `data.win`, 145 739 290 bytes, `E5F248545DB714413592076AA050A62EFF46113127CD6623669CFA3A7B2301F1` |
| Motor y versión | GameMaker Studio 2.3 (2020), bytecode 17, sin YYC |
| Tamaño del código / funciones usadas | 1547 códigos, 650 scripts, 248 objetos, 1 sala (`romGame`), 699 funciones del motor |
| Texturas (sin comprimir / comprimidas) frente a 112 MiB | 82 páginas de 2048×2048: 1304 MiB sin comprimir; a la mitad y en DXT5, **81 MiB** (medido en PC y Vita3K) |
| Audio y vídeo | 371 sonidos: 300 dentro de `data.win` y unos 70 `.ogg` sueltos. Sin vídeo |
| Resolución original → 960×544 | 1920×1080 → mitad exacta. El juego sigue creyendo que son 1920×1080 |
| Shaders, DLL, extensiones | 5 shaders (los 5 compilan en Vita3K). Sin extensiones; Steam se responde con valores neutros |

## Caminos posibles
| Camino | Trabajo | Riesgo | fps esperados |
|---|---|---|---|
| **Motor propio que lee los archivos originales** (elegido) | Medio: base de Rusted Moss adaptada | Medio: velocidad de la CPU | 60, sin medir en consola |

## Recomendación

Motor propio (`runner/`). El VPK no lleva nada del juego: el usuario copia `data.win`, los `.ogg` y `localisation.csv` a `ux0:data/diskroom/`. La consola reduce y comprime las texturas la primera vez y las guarda en `cache/`.
