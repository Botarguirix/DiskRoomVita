# Pruebas de Disc Room

Herramientas de prueba (no se tiran: acaban en el menú de trucos). Ver `../_VitaComun/conocimiento/06_PRUEBAS_Y_VERIFICACION.md`.

| Herramienta | Cómo se activa | Para qué |
|---|---|---|
| Prueba en PC | `RM_DXT=1 bash tools/prueba.sh NOMBRE PASOS CADA --mando "300=CRUZ:5,1250=ARR:300"` | Botones simulados y hoja de capturas `work/NOMBRE.png`. `RM_DXT=1` usa las mismas texturas que la Vita; `SIGUE=1` conserva la partida |
| Prueba en Vita3K | `bash tools/v3k.sh SEGUNDOS` | Emulador propio en `work/vita3k/`. Sus capturas internas salen negras: vale la foto de la ventana, `work/vita3k.png` |
| Opciones en la consola | `ux0:data/diskroom/prueba.txt`, una por línea | Las mismas que en PC |
| Cambiar `prueba.txt` varias veces | Nombre local nuevo y contenido distinto cada vez; mover antes el de la consola | El agente da por subido un archivo repetido, o falla si quedó una subida a medias |
| Prueba en la consola | `bash tools/consola.sh NOMBRE MAXSEG opciones... --pasos N` | Sube las opciones, lanza, espera a que el juego salga y baja el registro a `work/consola/NOMBRE.log` |
| Perfil en la consola | `cmake -S . -B build/vita_perfil -DPERFIL=ON …`, instalar ese VPK y `tools/consola.sh` | `[perfil]` al final del registro: qué funciones gastan (últimos 600 pasos). Después, volver a instalar el normal |
| Sonido viejo o nuevo | opción `--sin son` | Con `--mide 1`, `[sonido]` dice cuánto tarda la mezcla, cuántas voces hay y cuánto espera el juego |
| Parones | `--mide 1` (en PC, `RM_PARON=ms` cambia el límite de 50) | Línea `[paron]` con lógica, dibujo e instrucciones de cada imagen lenta |
| Recorrido de salas | `--mapa PASOS,DESDE,HASTA` (p. ej. `--mapa 400,0,108`, tras empezar partida con `--mando`) | Entra en cada sala, juega al azar y anota ms, imágenes lentas y fallos. En la consola sirve para medir fps |
| Objetos sueltos | `[MATA=paso] bash tools/crea.sh Objeto1 Objeto2` | Hace aparecer objetos en una sala y resume los fallos. `MATA` deja sin vida al jefe |
| Todos los objetos | `--todos PASO,LISTA.txt` | Uno cada 40 pasos, en una sola partida. Un aviso «variable sin definir» suele ser un dato que pone quien crea el objeto |
| Cambiar idioma o llamar a un script | `--llama PASO,script[:texto]` (p. ej. `--llama 1100,scrLocLanguageSet:SPANISH`) | Los textos cambian de largo y de tildes con el idioma |
| Tiempo del dibujo | `--mide 1` | ms por parte, por objeto y de las llamadas gráficas caras, cada 300 pasos. Con el PC libre |
| Atajos nativos | `RM_COMPARA=1` (solo PC, como mucho 3 a la vez: con 9 se acaba la memoria) | Hace cada llamada de las dos formas y compara resultado, estado y lo pintado. `[compara] distintas 0` al final |
| VPK rápido | `bash tools/vita.sh rapido` | Un minuto, sin optimización final. No sirve para medir fps |
| Leer el juego | `python -X utf8 tools/todo_gml.py work/data.win work/todo.gml` | Todos los scripts en texto, en 8 s |

## Ciclo en la Vita
1. `tools/va.sh system snapshot` → IP y `foreground`.
2. `tools/deploy.sh` → sube con nombre único, instala, lanza.
3. `bash ../_VitaComun/herramientas/vita/vita_pasos.sh . w20 cap:inicio CROSS w5 cap:menu`.
4. Cerrar la app y bajar el log (nunca leerlo con el juego abierto).

## Archivos que se copian a `ux0:data/diskroom/` (tal cual, sin convertir)
- Todo lo de la carpeta `Disc Room` de Steam menos el `.exe`.
- Opcional, para los nombres de los logros: `Steam/appcache/stats/UserGameStatsSchema_1229580.bin`.
- Opcional, iconos de los logros: `logros/a0.jpg`…`a34.jpg` y `aN_gris.jpg`, tal como los reparte Steam (`cdn.cloudflare.steamstatic.com/steamcommunity/public/images/apps/1229580/<nombre que trae el archivo de logros>`). No van al repositorio ni al VPK.
- Opcional, letras propias: `fuentes/*.ttf` (hasta 2 MB cada una). Las 15 libres ya van en el VPK con sus licencias.
- Ajustes del menú MODS: `partidas/mods.ini` (`font=N`: 0 original, 1-4 del sistema, 5+ por orden de nombre).
