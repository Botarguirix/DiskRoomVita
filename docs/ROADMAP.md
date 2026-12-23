# Disc Room PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ sin probar · ⚠️ estimación.

**De momento solo Vita3K** (decisión del usuario, 23-12-2026): no reservar ni usar consolas hasta que lo diga.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Jugar enteros desafíos y finales, como un jugador (solo probados por partes: ver «Comprobado») | Dar permiso para usar una consola y encenderla | ¿60 fps en consola? Sin medir |
| — | Aceptar en la consola el permiso de `ux0:data/diskroom` si lo pide | ¿Se nota el guardado? Escribe 2 archivos de 1 MiB, ya en un hilo aparte |
| — | Icono y arte propios (opcional) | Las 4 letras del sistema: sin ver (Vita3K no trae esos archivos; ahí se queda la original) |

## Comprobado (23-12-2026)
| Qué | PC | Vita3K | Vita |
|---|---|---|---|
| 108 salas, unos segundos cada una, sin fallos | 🖥️ | 🖥️ | ⬜ |
| Los 5 jefes: aparecen, y mueren al quitarles la vida (el 2, al aguantar el tiempo) | 🖥️ | ⬜ | ⬜ |
| Créditos enteros y, al acabar, modo difícil desbloqueado (creando el objeto a mano, no ganando la partida) | 🖥️ | ⬜ | ⬜ |
| Menú de los 8 desafíos | 🖥️ | ⬜ | ⬜ |
| Guardado en segundo plano: morir y guardar (en PC, también salir y continuar) | 🖥️ | 🖥️ | ⬜ |
| Menú MODS con el juego detrás | 🖥️ | 🖥️ | ⬜ |
| 227 objetos del juego creados uno a uno: no falta ninguna función del motor | 🖥️ | ⬜ | ⬜ |
| 15 letras libres en MODS, para todo el juego | 🖥️ | 🖥️ (una: Jersey 10) | ⬜ |
| 35 logros con su nombre oficial (en inglés: Steam no los trae en español) | 🖥️ | 🖥️ | ⬜ |

En juego normal hay 55-104 dibujos por imagen y ninguno fuera de pantalla.
No es un fallo: en la sala inicial, con la primera puerta recién abierta, X no reinicia; el juego obliga a pasar a la sala siguiente.

Tiempos en Vita3K (no valen para la consola): lógica 1-2,5 ms, dibujo 9-17 ms. Hubo un parón de 5,9 s en la sala 29,7 con el PC cargado; al repetir con el PC libre no salió. Vigilarlo en la consola.

**Sin aclarar qué cuesta en el dibujo.** Las 400 estrellas del menú gastaban 44 000 de 54 000 instrucciones por imagen: ahora van por un atajo nativo (`estrella`, en `runner/atajos.cpp`; 192 800 llamadas comparadas, todas iguales). Pero en Vita3K el tiempo de la parte «sala» no bajó (5,2 → 5,6 ms, la segunda con el PC ocupado): el coste puede estar en otro sitio. `--mide 1` da el tiempo por parte, por objeto y de las llamadas gráficas caras; falta pasarlo en Vita3K con el PC libre.

## Objetivo de rendimiento
**60 fps** (pedido del usuario, 23-12-2026), con la lógica siempre a 60 pasos por segundo. Si hay que recortar: efectos y partículas; nunca controles, daño, choques ni ritmo. Sin medir todavía.

## Hitos
| # | Hito | Estado |
|---|---|---|
| H0 | Viabilidad y camino elegido | 🖥️ motor propio |
| H1 | Arnés de PC: arranca y llega al menú | 🖥️ menú, cómic, sala inicial, discos, muerte, guardar y continuar |
| H2 | VPK arranca en la Vita | 🖥️ arranca y se mueve en Vita3K; ⬜ en consola |
| H3 | Partida completa jugable | ⬜ |
| H4 | 60 fps medidos en las zonas pesadas | ⬜ |
| H5 | Publicación (VPK público solo con el motor) | ⬜ |

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `e26cf0d0…3c9cbb` (sin los medidores por objeto añadidos después) | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (menú, sala inicial, morir y guardar, MODS) |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB (con 15 letras libres), `651a9a95…3795f1` | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (8 salas; las 108, con la compilación anterior, que solo cambia en opciones de prueba) |
| 23-12-2026 | `build/vita/disco.vpk`, 1,4 MB, `e724b30a…6af3a0` | sin medir | 81 MiB solo de texturas | sin medir en consola | — | 🖥️ solo Vita3K |

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
