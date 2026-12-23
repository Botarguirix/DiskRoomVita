# Disc Room PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ sin probar · ⚠️ estimación.

Consola: permitida desde el 23-12-2026 (antes, solo Vita3K). Primera prueba en una PCH-1000 (444/222 MHz que fija el juego).

## Visto en la consola (23-12-2026)
| Qué | Estado |
|---|---|
| Instala y arranca; intro, menú, cómic, sala inicial, sala de discos | ✅ |
| Muerte, récord, guardar, cerrar, «Continuar» con lo guardado | ✅ |
| Menú MODS (SELECT+START) y volver al juego | ✅ |
| 60 fps en menú y en la primera sala de discos | ✅ (solo esas zonas) |
| Sonido | ⬜ no se puede oír a distancia |
| Resto de salas, jefes, desafíos, créditos | ⬜ |

- Primer arranque: unos 140 s (117 s convirtiendo 82 páginas de textura). Siguientes: unos 20 s (8,3 s en texturas).
- En partida: lógica 2-6 ms y dibujo 4-9 ms de media cada 5 s; la peor suma vista, 17,1 ms (mirar el recorrido de salas). Menú con estrellas: dibujo ~9 ms (6 ms son las estrellas).
- Memoria en la primera sala de discos: VRAM 95,4 MiB (límite 112); RAM: montón 29 MiB + vitaGL 48 MiB.

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Jugar enteros desafíos y finales, como un jugador (solo probados por partes: ver «Comprobado») | Probar el sonido y jugar en la consola | ¿60 fps en consola? Sin medir |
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

Dos parones sueltos en Vita3K, ninguno repetido al volver a probar: 5,9 s en la sala 29,7 (PC cargado) y 3,7 s en la sala inicial (a la altura de la foto que saca `v3k.sh`). Causa sin demostrar; vigilarlo en la consola.

### Qué cuesta en el dibujo (medido en Vita3K con el PC libre)
- Lo gráfico apenas cuesta: enviar 0,35 ms; superficies y borrados, 0,2 ms. Lo caro es el código del juego.
- **Partida:** más de la mitad es el marcador (`PauseCont`). El texto de los objetivos, que el juego parte y mide letra a letra dos veces por imagen, va ahora por un atajo nativo: 16 800 → 12 800 instrucciones por imagen; marcador 1,6 → 1,25 ms; dibujo entero 2,8 → 2,4 ms. Ojo: el «antes» se midió con la compilación rápida y el «después» con la optimizada, así que parte de la mejora puede venir de ahí.
- Total por imagen en la sala inicial: unos 3,4 ms de los 16,7 disponibles, a 60 fps estables en Vita3K durante 55 s. No dice cuánto tardará la consola.
- **Menú:** las 400 estrellas gastaban 44 000 de 54 000 instrucciones por imagen. También van por atajo.
- Con otra compilación en marcha en el PC, las mismas escenas daban 6-8,5 ms. Medir siempre con el PC libre. Los 9-17 ms del recorrido de 108 salas no se han vuelto a medir así.
- Los atajos dan lo mismo que el original: `RM_COMPARA=1` compara resultado, estado y, desde hoy, **todo lo que se pinta**. 80 salas, en inglés y español, sin diferencias.

## Objetivo de rendimiento
**60 fps** (pedido del usuario, 23-12-2026), con la lógica siempre a 60 pasos por segundo. Si hay que recortar: efectos y partículas; nunca controles, daño, choques ni ritmo. Sin medir todavía.

## Hitos
| # | Hito | Estado |
|---|---|---|
| H0 | Viabilidad y camino elegido | 🖥️ motor propio |
| H1 | Arnés de PC: arranca y llega al menú | 🖥️ menú, cómic, sala inicial, discos, muerte, guardar y continuar |
| H2 | VPK arranca en la Vita | ✅ |
| H3 | Partida completa jugable | ⬜ |
| H4 | 60 fps medidos en las zonas pesadas | ⬜ |
| H5 | Publicación (VPK público solo con el motor) | ⬜ |

## Última build
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | fps | Relojes | Estado |
|---|---|---|---|---|---|---|
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `d7f8034f…dd72` (añade el registro de memoria) | montón 29 + vitaGL 48 MiB | 95,4 MiB | 60 en menú y primera sala | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `1027e8be…0fde` | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (menú y sala inicial, 55 s a 60 fps) |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `e26cf0d0…3c9cbb` (sin los medidores por objeto añadidos después) | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (menú, sala inicial, morir y guardar, MODS) |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB (con 15 letras libres), `651a9a95…3795f1` | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (8 salas; las 108, con la compilación anterior, que solo cambia en opciones de prueba) |
| 23-12-2026 | `build/vita/disco.vpk`, 1,4 MB, `e724b30a…6af3a0` | sin medir | 81 MiB solo de texturas | sin medir en consola | — | 🖥️ solo Vita3K |

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
