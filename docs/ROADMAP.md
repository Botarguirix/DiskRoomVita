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
| Las 108 salas se abren unos segundos cada una, sin fallos | ✅ |
| Los 5 jefes, creados a la fuerza: se crean y mueren sin colgar el juego | ✅ (no jugados) |
| 60 fps en todas las salas | ⚠️ no: ver «Recorrido de salas y jefes» |
| Desafíos, créditos | ⬜ |

- Primer arranque: unos 140 s (117 s convirtiendo 82 páginas de textura). Siguientes: unos 20 s (8,3 s en texturas).
- En partida: lógica 2-6 ms y dibujo 4-9 ms de media cada 5 s; la peor suma vista, 17,1 ms (mirar el recorrido de salas). Menú con estrellas: dibujo ~9 ms (6 ms son las estrellas).
- Memoria en la primera sala de discos: VRAM 95,4 MiB (límite 112); RAM: montón 29 MiB + vitaGL 48 MiB.

### Recorrido de salas y jefes (23-12-2026, consola)
Unos 3 s por sala, solo, sin jugarla. Tiempo = lógica + dibujo (para 60 fps: menos de 16,7 ms).
- Salas: 108 de 108 sin fallos. Mitad de las salas por debajo de 16,6 ms; 52 pasan de 16,8 ms; 26 de 20 ms; 2 de 33 ms. Solo 21 salas tienen menos del 10 % de cuadros lentos. Todas salen como `[CPU-bound]`.
- Peores: columnas 21-27 del mapa (salas 27,9-11, 28,10, 26,10-11, 6,10-11): dibujo 24-28 ms (unos 30-35 fps), 150-250 llamadas de dibujo.
- Parones de hasta 0,86 s (sala 6,11; otras, 0,17-0,23 s). En el peor cuadro visto, `BotDrawCont` (el fondo) gastaba 123 ms y el menú de pausa 15 ms.
- Jefes (mientras vive): 1 → 11-12 ms; 2 → 11-14 ms; 3 → 25-29 ms (no llega a 60); 4 → 10-11 ms; 5 → 11-17 ms.
- Jefe 5 forzado fuera de su sala: aviso `lectura de 'ability' en una instancia que no existe`; probablemente por forzarlo (el recorrido de salas no dio ningún aviso). Sin comprobar jugando.
- Memoria: montón hasta 48 MiB de 128, vitaGL RAM 50 MiB, VRAM 95,4 MiB (límite 112).
- Al cargar una partida guardada en la sala final «THE PATH», se ve negra salvo la interfaz. No sé si es así en el original: falta reproducirlo en PC con esa misma partida.

### Paredes que ondulan y parón al morir (23-12-2026, consola PCH-1001)
Cuadro lento = lógica + dibujo por encima de 16,6 ms. El «antes» es el recorrido de 108 salas. Los jugadores automáticos mueren en momentos distintos, así que el porcentaje varía entre pruebas.
| Qué | Antes | Ahora | Estado |
|---|---|---|---|
| Dibujo en 27,9 · 27,10 · 27,11 | 25,9 · 26,3 · 27,8 ms | 7-10 · 10,5 · 10,1-10,6 ms | ✅ |
| Dibujo en 26,10 · 26,11 | 26,0 · 26,0 ms | 8,8-10,5 · 10,2 ms | ✅ |
| Dibujo en 6,10 · 6,11 | 24,3 · 23,2 ms | 8,5 · 8,8 ms | ✅ (VPK `6b16e379`) |
| Cuadros lentos en esas salas | todos | 1-9 % en 6,10, 6,11 y 27,9; 7-35 % en 26,10, 26,11, 27,10 y 27,11 | ✅ aún no son 60 fps fijos |
| Imagen en que se muere | unos 600 ms | unos 225 ms (1 392 000 → 454 000 instrucciones) | ✅ |
| Jefe 3 forzado | 25-29 ms | 27 y 12,8 ms en dos tramos de 300 pasos (VPK `6b16e379`) | ✅ arreglado: ver «Jefe 3: el juego esperaba al sonido» |

- El parón largo es **al morir**, no al entrar en sala. Quedan unos 110 ms al preparar el guardado (`json_encode` y lo que lo rodea) y unos 80 ms en estadísticas y logros.
- Los atajos dan lo mismo que el original: 108 salas con `RM_COMPARA=1`, 0 diferencias. La partida guardada tiene los mismos datos con y sin atajos (comprobado en PC).
- La consola anterior (PCH-1101) rechaza la identidad de este PC (`unknown ca`): hay que emparejarla otra vez con OK en su pantalla. Se usa la de `tools/local.env`.

### Segundo recorrido de las 108 salas (23-12-2026, consola, VPK `6f50f6b1`)
Mismo recorrido que el primero (unos 3 s por sala, sin jugarla). Tiempo = lógica + dibujo.

| | Primer recorrido | Ahora |
|---|---|---|
| Salas sin fallos | 108 | 108 |
| Mediana | 16,6 ms | 13,0 ms |
| 9 de cada 10 salas por debajo de | 27,4 ms | 17,9 ms |
| Salas por encima de 16,6 ms · 20 ms · 33 ms | 54 · 26 · 2 | 24 · 2 · 0 |
| Imágenes lentas, en total | 34,6 % | 20,3 % |
| Salas con menos del 10 % de imágenes lentas | 21 | 36 |

- **Aún no son 60 fps fijos.** Peores: 11,6 a 11,9 (todas las imágenes lentas, dibujo 15-20 ms), 10,14 y 10,15, y el grupo 29-32 (la mitad o más).
- En 11,6 con más tiempo: fondo (`BotDrawCont`) 6,1 ms y marcador (`PauseCont`) 3,5 ms de 12,6. Candidato: `scrGetTotalRoomsOver` (13 000 instrucciones por imagen, visto en PC) y las 400 estrellas.
- Parones de unos 0,23 s en 29,6 y 29,7 (al morir).
- Memoria: montón hasta 51 MiB de 128, vitaGL RAM 50 MiB, VRAM 95,4 MiB. Relojes 444/222.

### Salas 11,6 a 11,9: contador de salas superadas en código propio (23-12-2026, consola, VPK `22d58607`)
`scrGetTotalRoomsOver` gastaba unas 13 000 instrucciones, dos veces por imagen. En PC, 108 salas con `RM_COMPARA=1`: 0 diferencias (3816 llamadas al contador). El «antes» es el segundo recorrido; el «ahora», una prueba más larga por sala.

| Sala | Dibujo antes → ahora | Imágenes lentas antes → ahora |
|---|---|---|
| 11,6 | 14,8 → 11,3 ms | todas → 7 % |
| 11,9 | 19,6 → 6,2 ms | todas → 6 % |
| 11,7 | 15,2 → 13,8 ms | todas → 68 % |
| 11,8 | 16,2 → 14,9 ms | todas → 88 % |

- ✅ 11,6 y 11,9 casi siempre a 60 fps. **11,7 y 11,8 siguen lentas**: falta medir por qué.
- Siguen sin tocar: 10,14, 10,15 y el grupo 29-32.

### Récords de la consola (23-12-2026)
Sin Steam, el recuadro de la derecha decía «NOT CONNECTED». Ahora lista tus 20 mejores intentos de cada sala y velocidad, con la fecha, y el tiempo del equipo del juego (opción «dev team times»). El último intento sale en rojo. Se guardan en `records.txt`, junto a la partida, en otro hilo.
- 🖥️ Visto en PC: aparece el recuadro, se anota cada muerte y se conserva el mejor tiempo que ya tenía la partida.
- ✅ Visto en la consola (VPK 1f31e8c5): se anota cada muerte, el último sale en rojo, los récords siguen al reabrir el juego y el marcador va a 52-60 imágenes por segundo. La partida se devolvió igual que estaba.
- No son los récords de Steam: no se sube ni se baja nada.

### Salas lentas: estrellas y tiempos (23-12-2026, consola, VPK `39a8cb57`)
Perfil por funciones en la consola (sala 11,7): pintar las 400 estrellas del fondo costaba ~3-4 ms por imagen.
- Recorte: en la partida se tratan la mitad de las estrellas (menú MODS «Estrellas», o `estrellas=1` en `mods.ini` para tener todas). En el título, todas.
- `scrTimer` con código propio. PC: 14 266 llamadas comparadas, 0 diferencias.
- ✅ El fondo (`BotDrawCont`) baja de ~6,7-7,1 a ~5,0-5,6 ms en las salas 11,x.
- **11,7 y 11,8 siguen lentas**: dibujo 14-15 ms + lógica 4 ms. El porcentaje de imágenes lentas cambia mucho de una prueba a otra (11,7: 48 % y 89 % con casi el mismo código), así que no se da por mejorado.
- Siguiente: el marcador (`PauseCont`, 3-4 ms), que ahora escribe también la lista de récords.
- ⬜ Sin medir después del cambio: 10,14, 10,15 y el grupo 29-32. `registro.txt` puede conservar al final líneas de una prueba anterior más larga.

### Salas lentas: el fondo de estrellas entero en código propio (23-12-2026, consola, VPK `cb2a3c46`)
`scrDrawAllStars` recorría las 400 estrellas con código del juego, una llamada por estrella. Ahora lo hace código propio y salta las que el recorte no pinta.
- PC, con `estrellas=1`: imagen igual a la del juego sin atajos (salvo el recuadro de récords).
- ✅ Consola, perfil en 11,7: el fondo de estrellas pasa de ~5 ms (antes de los dos cambios) a ~2-2,5 ms.

| Sala | Dibujo antes → ahora | Imágenes lentas antes → ahora |
|---|---|---|
| 11,7 (dos pruebas) | 13,4-14,4 → 12,0-13,4 ms | 48-89 % → 37-51 % |
| 11,8 (dos pruebas) | 14,7-15,0 → 13,0-13,6 ms | 90-99 % → 47-50 % |
| 29,8 | 14,0 → 11,4 ms | 56 % → 18 % |
| 31,8 | 14,0 → 11,9 ms | 59 % → 28 % |

Las cifras de 29,8 y 31,8 de «antes» son del recorrido de 108 salas (3 s por sala; ahora 10 s): comparación aproximada.
- **Todavía no llegan a 60 fijos.** Siguiente por peso: `scrGetTotalTypeKill`, `scrCheckRoomOpen` y las 25 baldosas (`FloorTile`), ~1,2 ms entre las tres.

### Tercer recorrido de las 108 salas (24-12-2026, consola PCH, VPK `32d7d537`)
Unos 10 s por sala (el segundo fue de 3 s: comparación aproximada). Tiempo = lógica + dibujo.

| | Segundo recorrido (23-12) | Ahora |
|---|---|---|
| Mediana | 13,0 ms | 12,2 ms |
| 9 de cada 10 salas por debajo de | 17,9 ms | 14,6 ms |
| Salas por encima de 16,6 ms · 20 ms | 24 · 2 | 2 · 0 |
| Imágenes lentas, en total | 20,3 % | 12,3 % |
| Salas con menos del 10 % de imágenes lentas | 36 | 59 |
| Salas con la mitad o más de imágenes lentas | 15 | 0 |

- **Aún no son 60 fps fijos.** Peores (35-39 % lentas): 33,9 · 33,11 · 10,15 · 32,10 · 10,14 · 10,13 · 11,8 · 11,13 · 33,10 · 11,7.
- Fallo visto en 6 salas: «division por cero» en `disc_Step_2` (el juego calcula `4 / 142.slow` con el tiempo parado al morir). Real entre cero ahora da infinito, como GameMaker. 🖥️ PC sin errores en las salas 4,16 a 7,8. ✅ Consola (VPK `f0ea7160`): 0 errores de la sala 4,16 a la 6,11 (la 5,16 fallaba antes). Montón 37,7 de 128 MiB, vitaGL RAM 50,2, VRAM 95,6 MiB.

### Salas vecinas en código propio: casi sin mejora (24-12-2026, consola, VPK `92b8e1a4`)
`scrDrawRoom` rehecho en código propio (`runner/atajos.cpp`, solo en este equipo). 🖥️ PC: unas 86 000 llamadas comparadas, 0 diferencias.

| Sala | Dibujo antes → ahora | Imágenes lentas antes → ahora |
|---|---|---|
| 10,13 | 7,5 → 7,8 ms | 13 % → 18 % |
| 10,14 | 8,2 → 8,0 ms | 21 % → 18 % |
| 10,15 | 8,3 → 7,7 ms | 19 % → 10 % |

- ✅ Consola: sin errores, pero la diferencia (~0,2 ms de media) está dentro de lo que varía una prueba a otra. No se cuenta como mejora.
- Lo caro de esa función no era el código del juego sino lo que pinta (envío a la gráfica).
- `scrKeyContStep` (lectura de controles) se rehízo después: ver abajo.

### Lectura de controles en código propio: la lógica baja 0,5 ms (24-12-2026, consola .76, VPK `48bc73d1`)
`scrKeyContStep` rehecho en código propio (`runner/atajos.cpp`, solo en este equipo). 🖥️ PC: 6.400 llamadas comparadas, 0 diferencias (botones y pausa; las horas guardadas se comparan con 5 ms de margen).

Dos pasadas de cada una, salas 10,13 a 10,15:

| | Antes (`92b8e1a4`) | Ahora |
|---|---|---|
| Lógica por imagen | 3,54-3,60 ms | 3,04-3,14 ms |
| Dibujo por imagen | 8,15-8,73 ms | 8,29-8,73 ms |
| Imágenes lentas | 16-29 % | 13-20 % |

- ✅ Consola: la lógica baja unos 0,46 ms en las dos pasadas, sin errores. Las imágenes lentas bajan algo, pero varían demasiado para dar una cifra.
- Memoria: montón 32,9 de 128 MiB, vitaGL RAM 50,2, VRAM 95,6 MiB.
- El mando con la mano no se ha probado: en las pruebas los botones los pulsa el propio programa.

### Repaso en PC (25-12-2026)
- 🖥️ 108 salas sin avisos, con los atajos y con la versión pública (sin atajos).
- 🖥️ Sala «THE PATH» (14,9): no es un fallo. Es una sala a oscuras cuya luz crece desde negro en cada intento; en la consola se vio justo al empezar. Con «Continuar» en PC se ve bien.
- 🖥️ Desafíos: no son modos aparte, son condiciones al terminar el juego. El menú muestra los 8 y sus comprobaciones se ejecutan sin avisos.
- 🖥️ Preparador: copia 74 archivos idénticos a los de Steam (71 de sonido). Sin probar en otro PC.
- `bash tools/paquete_publico.sh` arma `dist/DiscRoomVita.zip` sin nada del juego (VPK `e48c0ff8`). **Sin publicar.**
- Parón al morir: en la consola son 210 ms constantes (unas 443 000 instrucciones). Las medidas por función en PC cambian demasiado de una vez a otra con el PC ocupado: hay que perfilar ese instante en la consola.

### Parón al morir: la mitad de instrucciones (25-12-2026, VPK `355da209`, medido en la consola)
En consola el parón eran 210 ms. En PC, la imagen en la que mueres pasa de 438 000 a 195 000 instrucciones.
- `scrCheckRoomDiscMissing`, `scrGetTotalAreaOrbs` y `scrGetTotalAreaTime` en código propio (`runner/atajos.cpp`, solo en este equipo). `scrExtraDisc` se llama una vez por combinación y se recuerda.
- El guardado (`json_encode`) escribe los números enteros sin `snprintf` (`runner/fn.cpp`; vale también para la versión pública).
- 🖥️ PC, 108 salas con `RM_COMPARA=1`: más de 31 000 llamadas, 0 diferencias.
- ✅ Consola PCH-1101, misma partida de salida, salas 10,13 y 10,14: de la anotación del récord al final de la muerte, **210 ms antes (`48bc73d1`) y 140 ms ahora**; la imagen `[paron]` baja de 208-211 a 141-143 ms (444 000 → 199 000 instrucciones). Montón 36,4 de 128 MiB, vitaGL RAM 50,2, VRAM 95,6 MiB.
- ✅ Versión pública v0.2.0 (`aa84d7b9`) en la misma consola: arranca, 0 avisos en esas salas; dibujo 16-21 ms (la propia, 8-9) y **al morir se para unos 450 ms**. `[paron]` no lo anota porque esa imagen se salta el dibujo.

## Discos que solo iban de lado a lado (27-12-2026, VPK `c54d3c8b`)
- Fallo del motor: la dirección se calculaba a partir de la velocidad, así que la de un disco quieto se perdía y **todos salían en horizontal**. Ahora se guarda (`rumbo` en `runner/vm.h`), como hace GameMaker.
- 🖥️ PC: los discos salen en diagonal con ángulos distintos y velocidad 5; 108 salas sin avisos. ✅ Consola (PCH-1001, VPK `c54d3c8b`): un disco sale a 215° y avanza en diagonal; 0 avisos.
- El mismo fallo **impedía pasar de nivel tras el primer jefe**: la explosión frena hasta velocidad 0 y, al restar por debajo de cero, el motor le daba la vuelta; no paraba nunca. 🖥️ Reproducido con el motor de antes; arreglado: los jefes 1, 3 y 4 (forzados) terminan de morir. ✅ Consola: el jefe 1 (forzado) termina de morir. ⬜ Jefes 2 y 5, y jefe 1 ganado jugando. Las pruebas anteriores de «los jefes mueren» solo miraban que no se colgara.
- ✅ VPK público de v0.2.1 (`44f7335d`) en una PCH-1101: disco en diagonal, jefe 1 forzado termina de morir, 0 avisos. Montón 35,7 de 128 MiB, vitaGL RAM 52,5, VRAM 95,8 MiB.
- Afectaba a todas las versiones publicadas (v0.1.0 y v0.2.0). Los récords hechos antes se jugaron con los discos mal. Las medidas de rendimiento anteriores también.

## Jefes: de la muerte a la llave (27-12-2026, PC)
Cada jefe se hace aparecer en una sala normal con la partida empezada, se le quita la vida y se lleva el premio encima del jugador (`--crea`, `--mata`, `--toca`, `--vivo`).
- 🖥️ Jefes 1, 3 y 4: quedan los restos, sale la llave y se recoge. Jefe 5: sale el premio final, al recogerlo van los créditos y «gracias por jugar». 0 avisos.
- ✅ Consola .76 (PCH-1101), VPK público v0.2.2 (`cfb62e6d`), jefe 1 **en su sala de la historia** (vida quitada a la fuerza): muere, sale la llave, se recoge, logro `a0`, objetivo 1/1 y puertas abiertas; 0 avisos, 81 MiB de páginas. Ojo: `prueba.txt` corta las líneas a 1023 letras (un `--mando` largo desordena las opciones).
- 🖥️ Jefe 2: no suelta llave; el juego abre puertas en su sala. Fuera de su sala no se puede comprobar la puerta.
- ⬜ Ninguno ganado jugando ni en su sala de la historia (el recorrido de salas solo llega a las del jefe 3); tampoco en consola salvo el 1 (arriba).
- Las salas 8,7 a 8,9 son de «jefes seguidos»: al morir el 1 sale el 2. No es un fallo.
- ⬜ Visto tras los créditos: en la sala de vuelta los discos no paran de acumularse mientras el jugador está muerto. Con el jefe 5 puesto a la fuerza; no se sabe si pasa en una partida real.

## Repaso frente a VitaComun (25-12-2026)
- ✅/🖥️ Ya está: MODS con 15 letras, logros, récords locales, archivos copiados sin convertir, VPK público sin nada del juego.
- ⬜ Menú de TRUCOS (ir a una sala, invencible, desbloquear): las herramientas solo se usan con `prueba.txt`.
- ⬜ Reparto entre los 4 núcleos: la lógica va en uno (sonido, carga y guardado aparte) y no se informa la carga por núcleo.
- 🖥️ El preparador público baja los 70 iconos de los logros de Steam al PC del jugador (probado el 27-12 en PowerShell 5.1: idénticos).
- ⬜ 60 fps no fijos en salas pesadas; jugar entero, oír el sonido y probar los controles a mano.

## Reglas de publicación nuevas (VitaComun 35 y 36, 28-12-2026)
Cada release: VPK público, herramienta para sacar el VPK personal y README al día. Cada commit, push o release sigue pidiendo permiso.
- ✅ VPK público v0.2.2 sin nada del juego, probado en la consola.
- 🖥️ Herramienta del VPK personal (`tools/vpk_personal.py`, `VPK_PERSONAL.bat`), ejecutada entera en PC el 28-12: aquí, con atajos e imágenes de `work/arte` (unos 17 min); y desde el zip descomprimido, sin atajos ni imágenes. Los dos VPK salen sin archivos del juego. ⬜ Ninguno probado en una Vita; la herramienta no se ha probado en otro PC ni en Linux.
- 🖥️ Herramienta adjunta a la release v0.2.2 (`DiscRoomVita_VPKpersonal.zip`, lo arma `tools/paquete_publico.sh`).
- 🖥️ README: cómo sacar el VPK personal, qué lleva cada VPK y el SHA-256 de la versión admitida .

## Qué falta
| Lo puede hacer la IA | Solo el usuario | Abierto |
|---|---|---|
| Subir a 60 fps las salas que sigan lentas (marcador `PauseCont`, 2-8 ms; `scrDrawRoomTop`); bajar más el parón al morir; repetir el recorrido de 108 salas en la consola | Emparejar otra vez la PCH-1101 (OK en la consola), si se quiere usar | — |
| Jugar enteros desafíos y finales, como un jugador (solo probados por partes: ver «Comprobado») | Probar el sonido y jugar en la consola | ¿60 fps en todo? No: faltan las salas lentas |
| — | Aceptar en la consola el permiso de `ux0:data/diskroom` si lo pide | ¿Se nota el guardado? Escribe 2 archivos de 1 MiB, ya en un hilo aparte |
| — | Icono y arte propios (opcional) | Las 4 letras del sistema: sin ver (Vita3K no trae esos archivos; ahí se queda la original) |

## Comprobado (23-12-2026)
| Qué | PC | Vita3K | Vita |
|---|---|---|---|
| 108 salas, unos segundos cada una, sin fallos | 🖥️ | 🖥️ | ✅ |
| Los 5 jefes: aparecen, y mueren al quitarles la vida (el 2, al aguantar el tiempo) | 🖥️ | ⬜ | ✅ (forzados) |
| Créditos enteros y, al acabar, modo difícil desbloqueado (creando el objeto a mano, no ganando la partida) | 🖥️ | ⬜ | ⬜ |
| Menú de los 8 desafíos | 🖥️ | ⬜ | ⬜ |
| Guardado en segundo plano: morir y guardar (en PC, también salir y continuar) | 🖥️ | 🖥️ | ⬜ |
| Menú MODS con el juego detrás | 🖥️ | 🖥️ | ⬜ |
| 227 objetos del juego creados uno a uno: no falta ninguna función del motor | 🖥️ | ⬜ | ⬜ |
| 15 letras libres en MODS, para todo el juego | 🖥️ | 🖥️ (una: Jersey 10) | ⬜ |
| 35 logros: se desbloquean, con aviso, lista, nombres e iconos oficiales (en inglés: Steam no los trae en español). Antes del 25-12 **no se desbloqueaba ninguno**. En consola (VPK `c08199ac`): logro forzado y lista con iconos; falta ganar uno jugando | 🖥️ | ⬜ | ✅ (forzado) |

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

### Marcador más ligero (23-12-2026, consola, mismo recorrido antes y después)
El texto de los objetivos se parte y se pinta de una pasada (`textoObjetivos` en `runner/dib.cpp`), y son nativas tres consultas muy repetidas: `__view_get`, `timer_get` (parado) y `loc`. En PC, 108 salas con `RM_COMPARA=1`: 0 diferencias.

| Sala | Dibujo antes → ahora | Imágenes lentas antes → ahora |
|---|---|---|
| 27,9 | 10,4 → 9,0 ms | 27/350 → 22/352 |
| 27,10 | 10,5 → 9,2 ms | 64/321 → 43/328 |
| 27,11 | 10,6 → 9,4 ms | 112/325 → 40/341 |
| 26,10 | 10,5 → 8,8 ms | 65/290 → 6/292 |
| 26,11 | 10,2 → 9,1 ms | 80/262 → 47/267 |
| 6,10 | 8,5 → 7,2 ms | 2/329 → 1/329 |
| 6,11 | 8,8 → 7,4 ms | 29/318 → 16/325 |

El «antes» de 6,10 y 6,11 es de un VPK anterior. El marcador pasa de unos 4-6 ms a 3-4,7. Parón al morir: 205-214 ms. Jefe 3: tramos de 26, 15 y 15 ms (arreglado después, ver abajo).
**Recortes permitidos** por el usuario si hacen falta: partículas, efectos y resolución. Lo que limita hoy es la CPU, así que bajar la resolución ayudaría poco.

### Jefe 3: el juego esperaba al sonido (23-12-2026, consola, misma versión con y sin arreglo)
Lanza unos dos sonidos por imagen y se juntan 40 voces (el tope). Mezclarlas tarda 10 ms, y mientras tanto el juego se quedaba parado cada vez que tocaba un sonido. Ahora la lista de sonidos y la mezcla tienen cerrojos distintos (`runner/son.cpp`); `--sin son` vuelve a la forma vieja para comparar.

| | Antes | Ahora |
|---|---|---|
| Espera por el sonido, por paso | 4,4-9,1 ms | 0,01-0,04 ms |
| Lógica + dibujo | 14,7-29,4 ms | 12,1-12,3 ms |

- El jefe está creado a la fuerza (`--crea`) y sin jugar: en una partida real puede ser distinto.
- En PC, la música del menú sale idéntica muestra a muestra con las dos formas.
- **Falta:** mezclar sigue costando 10 ms de cada 21 en el núcleo 1 cuando hay 40 voces. No frena al juego, pero hay que bajarlo.
- Perfilador en la consola: `-DPERFIL=ON` en `build/vita_perfil`. Lo más caro del código (jefe 3): `scrCheckRoomOpen` 0,8 ms, `animFX_Step_2` 0,7, `scrKeyContStep` 0,6, paredes 0,9, `scrDrawRoom` 0,4. Las cifras van algo infladas por medir.

### Marcador, baldosas y mezcla de sonido (23-12-2026, VPK `41ce1f4e`)
- Pasan a código propio (`runner/atajos.cpp`): si una sala está abierta, tipos de muerte, dificultad, idioma y letra, baldosas del suelo y animaciones sueltas. Las estrellas miran una sola vez por imagen lo que tienen en común.
- 🖥️ PC, 108 salas comparadas con el original: 0 diferencias. Las baldosas solo salen en la sala 11,7 de la partida de prueba (2.475 pasos y 2.500 dibujos iguales).
- Mezcla de sonido con números enteros (`runner/son.cpp`). 🖥️ PC: 4.000 sonidos al azar, diferencia máxima 0,085 sobre 32.768. Excepciones: al terminar, un sonido puede repetir una muestra; los bucles de menos de 4 muestras cambian.
- Arreglado: en salas sin tiempos guardados, el recuadro de récords daba «indice 0 fuera del array» y cortaba el dibujo de la pausa.
- **Ojo al medir:** con `--mapa 60,…` las salas ya visitadas no llegan a borrarse y se siguen pintando (13,10: 167 dibujos con 60 pasos, 87 con 400). Para medir, 400 pasos o más por sala. En `--mapa P,DESDE,HASTA`, `HASTA` no se incluye.
- ✅ Consola, mezcla de sonido con 39-40 voces: 8,4-8,5 → 3,2-3,5 ms (en otro núcleo, no frena al juego).
- ✅ **Las salas lentas mejoran 1-3 ms por imagen, pero siguen sin llegar a 60 fijos.** Versión anterior (`e6dbbe11`, commit `ab8336e`) contra nueva (`6db32a70`), en la misma consola y con la misma partida, en orden A-B-B-A, dos pruebas de cada una. La mejora incluye el fondo de estrellas en código propio, que va en el mismo commit.

| Sala | Lógica + dibujo: antes → ahora | Imágenes lentas: antes → ahora |
|---|---|---|
| 11,7 | 20,2-21,0 → 17,8-17,9 ms | 100 % → 48-52 % |
| 11,8 | 20,0-20,1 → 17,8-18,2 ms | 100 % → 57-58 % |
| 29,8 | 18,1-18,5 → 17,1-17,2 ms | 97-100 % → 52-58 % |
| 31,8 | 19,7-19,8 → 17,1-17,4 ms | 100 % → 51-52 % |
| 11,9 | 12,9-13,0 → 12,6 ms | 5 % → 8 % |

- No comparar con cifras de otra consola u otra partida: con la partida de la .73 las mismas salas salían 2-4 ms más rápidas.
- A esta consola le faltaban 24 de los 71 archivos de música; ya están copiados. Sin ellos salían cifras algo mejores: no compararlas.
- Perfil en 11,7: lo siguiente por peso es `scrGetTotalRoom` (1,6 ms), los textos de tutorial (`scrDrawTutorialText` y `scrDrawTutorialTextWidth`, 1,1 ms más sus textos) y las estrellas (1,5 ms).

### Icono y LiveArea (23-12-2026, VPK `6db32a70`)
- Con las imágenes del usuario (`work/arte`), `tools/make_livearea_personal.py` crea `vita/sce_sys_personal`; las dos carpetas quedan fuera de git. CMake las mete en el VPK si existen: **ese VPK es personal, no se publica**.
- ✅ Consola: se instala sin error y el juego arranca.
- ⬜ Ver en la consola la burbuja y el LiveArea. Si sale el dibujo viejo, reiniciar la consola.

### Cuentas de salas y textos de tutorial en código propio (24-12-2026, consola .76, VPK `acd7ef5a`)
`scrGetTotalRoom`, `scrGetTotalRoomsOver`, `scrDrawTutorialText` y `scrDrawTutorialTextWidth` (`runner/atajos.cpp`; con teclado, el texto lo hace el original).
- 🖥️ PC, 108 salas con dos partidas (la del PC y la de la consola): 0 diferencias.
- ✅ Consola, versión anterior (`6db32a70`) contra nueva, misma partida, orden A-B-B-A:

| Sala | Lógica + dibujo: antes → ahora | Imágenes lentas: antes → ahora |
|---|---|---|
| 11,7 | 17,8-17,9 → 16,7-16,8 ms | 48-52 % → 36 % |
| 11,8 | 17,7-18,1 → 16,6-16,9 ms | 51-54 % → 36-38 % |
| 29,8 | 17,1 → 16,5-17,0 ms | 55-58 % → 40-50 % |
| 31,8 | 17,5-17,6 → 17,1-17,3 ms | 57-58 % → 34-45 % |

- **Siguen sin llegar a 60 fijos:** la media está justo en el límite de 16,7 ms.
- Arreglada la comparación (`RM_COMPARA`): si una función comparada llamaba a otra con atajo, dejaba de anotar lo pintado después. Las comparaciones de pintado anteriores pudieron quedarse cortas en esos casos; las de ahora, no.

### Release v0.1.0 (24-12-2026, versión de prueba)
- Publicado en GitHub: `DiscRoomVita.zip` y `DiscRoom.vpk` (`b343542c`). Comprobado sobre lo descargado: nada del juego.
- ✅ Consola con el VPK publicado: título ~12 ms, primeras salas (2,16 y 3,16) 9-11 ms por imagen (6 lentas de 1190). Parones sueltos de ~0,31 s de lógica `[CPU-bound]`, sin investigar.

### Versión pública y preparador (24-12-2026)
- `-DPUBLICO=ON` (`bash tools/vita.sh publico`): sin `runner/atajos.cpp` ni `runner/atajos_dib.inc` (funciones del juego rehechas) y con arte propio (`vita/sce_sys_publico`). Lo propio (récords de consola y pausa del golpe) pasa a `runner/consola.cpp`.
- `PREPARAR.bat` copia los originales desde Steam (comprueba el SHA-256 de `data.win`; no convierte nada). `bash tools/paquete_publico.sh` arma `dist/DiscRoomVita.zip`.
- 🖥️ Copia limpia sin atajos: compila; 108 salas sin errores. Tu versión tras separar el código: 108 salas, 0 diferencias.
- ✅ Consola .73, VPK público `af47e3e1`: **muy lento en las salas pesadas, unas 25 imágenes por segundo** `[CPU-bound]`: 11,7 lógica 4,4 + dibujo 36,6 ms; 11,8 4,4 + 35,5; 29,8 5,9 + 26,3 (un parón de 0,49 s). Todas las imágenes lentas. Memoria: montón 33,7 + vitaGL 50,2 MiB, VRAM 95,6.
- ⬜ Sin publicar. Sin probar: menú y primeras salas con el VPK público, el preparador en otro PC. Desde v0.1.0 `atajos.cpp` y `atajos_dib.inc` no están en el repositorio (solo en este PC, sin control de versiones); siguen en el historial anterior, igual que la portada oficial.

### Marcador a 30, espera a la gráfica y pintado fuera de pantalla (24-12-2026, consola .73, VPK `be7a699b`)
**Marcador a 30** (menú MODS «Marcador», activado de serie; `marcador=1` en `mods.ini` lo deja a 60): jugando, `PauseCont` repinta su superficie una imagen de cada dos. No se salta en pausa, muerte, portada, con el marcador entrando ni con un botón recién pulsado. Recorte visible: reloj, récords y flechas de aparición se refrescan a 30.
- 🖥️ PC: capturas iguales a las de 60 salvo 5 puntos en una de 20.
- ✅ Consola, estrellas (`4de18672`) contra marcador (`be7a699b`), orden A-B-B-A. Memoria: montón 31,5 + vitaGL 50,2 MiB, VRAM 95,6 MiB.

| Sala | Lógica + dibujo: antes → ahora | Imágenes lentas: antes → ahora |
|---|---|---|
| 11,7 | 14,0-15,4 → 13,4 ms | 20-35 % → 18 % |
| 11,8 | 15,1-15,5 → 13,5 ms | 28-35 % → 17-18 % |
| 29,8 | 14,5-14,9 → 12,7-13,0 ms | 18-23 % → 5 % |
| 31,8 | 14,7-15,7 → 13,4 ms | 30-41 % → 16-17 % |

- ⬜ Sin mirar en mano: si el reloj o las flechas a 30 se notan.

**Espera a la gráfica** (compilación de medida con `glFinish` tras presentar): en las salas, la gráfica acaba 8-11 ms después de que el procesador entregue la imagen (peor 12-13 ms, un pico de 25). Es menos que los ~13,4 ms del procesador: **el límite sigue siendo el procesador** `[CPU-bound]`. `vglSetupRenderTargetScenesNum(1,4)` (lo de Momodora) ya estaba puesto.

**Fuera de pantalla** (🖥️ contado en 11,7 y 31,8): 70-236 triángulos de ~970 caen enteros fuera; la gráfica recorta sola el resto. No hay nada que ganar ahí.

La .76 dejó de aceptar la conexión (certificado) a mitad de una tanda; no se tocó el emparejamiento. `tools/consola.sh` aparta ahora el registro anterior antes de lanzar, para no bajar uno viejo.

### Estrellas del fondo por una vía directa (24-12-2026, consola .76, VPK `4de18672`)
Medido antes en 11,7, por imagen: pintar las estrellas 0,93 ms, calcularlas 0,85 ms, planeta (con el envío a la gráfica) 0,8 ms. `estrellaDib` (`runner/dib.cpp`) guarda lo que no cambia de una estrella a otra, y sus datos se buscan sin recorrer la tabla cada vez.
- 🖥️ PC: 1,34 millones de estrellas con los mismos vértices que antes; 108 salas sin diferencias en el resto de atajos.
- ✅ Consola, `acd7ef5a` contra `4de18672`, orden A-B-B-A: **gana mucho menos de lo esperado (0-0,3 ms, se esperaba ~1)**.

| Sala | Lógica + dibujo: antes → ahora | Imágenes lentas: antes → ahora |
|---|---|---|
| 11,7 | 16,3-16,6 → 16,4-16,5 ms | 35-39 % → 35-37 % |
| 11,8 | 16,4-16,8 → 16,3-16,4 ms | 34-36 % → 32-33 % |
| 29,8 | 16,9-17,0 → 16,6 ms | 41-46 % → 30-32 % |
| 31,8 | 17,2-17,3 → 16,9-17,0 ms | 40-49 % → 34-41 % |

- ⬜ Siguiente: antes de más atajos, separar en esas salas el tiempo de CPU del de espera a la gráfica.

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
| 24-12-2026 | `build/vita/disco.vpk`, `acd7ef5a…1a7` (cuentas de salas y textos de tutorial) | montón 35,5 + vitaGL 50,2 MiB | 95,6 MiB | ver «Cuentas de salas…» | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,6 MB, `6db32a70…e583` (atajos del marcador y baldosas, mezcla de sonido, LiveArea) | montón 37,6 + vitaGL 48,4 MiB | 95,4 MiB | ver «Marcador, baldosas y mezcla de sonido» | 444/222 | ✅ consola: arranca; medido con `41ce1f4e`, mismo código sin LiveArea |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `1218062d…6b08` (paredes, registro en otro hilo, guardado y mejores tiempos) | montón 34 + vitaGL 48 MiB (5 salas) | 95,4 MiB | ver «Paredes que ondulan…» | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `07f3fe33…2a2d` (marcador, vista, temporizadores y textos) | montón 35 + vitaGL 48 MiB (7 salas) | 95,4 MiB | ver «Marcador más ligero» | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `6f50f6b1…3fdd` (sonido sin esperas) | montón 33,2 + vitaGL 48,4 MiB (jefe 3) | 95,4 MiB | ver «Jefe 3» | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `6b16e379…cefe` (paredes con rejilla hecha, registro en otro hilo, atajos del guardado) | montón 38 + vitaGL 48 MiB | 95,4 MiB | íd. | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `b754efd3…e72e` (no deja dormir la consola si hay `prueba.txt`) | montón 48 + vitaGL 50 MiB | 95,4 MiB | 108 salas y 5 jefes: ver «Recorrido» | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `d7f8034f…dd72` (añade el registro de memoria) | montón 29 + vitaGL 48 MiB | 95,4 MiB | 60 en menú y primera sala | 444/222 | ✅ consola |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `1027e8be…0fde` | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (menú y sala inicial, 55 s a 60 fps) |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB, `e26cf0d0…3c9cbb` (sin los medidores por objeto añadidos después) | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (menú, sala inicial, morir y guardar, MODS) |
| 23-12-2026 | `build/vita/disco.vpk`, 2,4 MB (con 15 letras libres), `651a9a95…3795f1` | sin medir | 81 MiB de texturas, más las de la letra elegida | sin medir en consola | — | 🖥️ solo Vita3K (8 salas; las 108, con la compilación anterior, que solo cambia en opciones de prueba) |
| 23-12-2026 | `build/vita/disco.vpk`, 1,4 MB, `e724b30a…6af3a0` | sin medir | 81 MiB solo de texturas | sin medir en consola | — | 🖥️ solo Vita3K |

## Recortes hechos (desactivables)
| Recorte | Por qué | Cómo se desactiva |
|---|---|---|
| Mitad de las estrellas del fondo en las salas | ~1,5 ms por imagen en las salas del espacio | MODS → «Estrellas: todas» |
