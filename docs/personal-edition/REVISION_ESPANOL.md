# Revisión de la ROM española

Franer pide una comprobación intensa de la ROM española. Está en curso.

## Textos

Se han leído los textos de la ROM española y se han corregido 208: Pokédex, movimientos, habilidades, objetos, bayas, menús y diálogos. La mayoría eran nombres que no coincidían con los oficiales, concordancias y frases traducidas de forma literal. Las comprobaciones de idioma, de ancho y de nombres de `tools/localization/` quedan sin avisos.

Una segunda lectura, después de ver los textos en pantalla, rehace otros 179: las frases del Pokémon que acompaña a la persona, que sonaban a traducción literal, los avisos del Frente de Batalla cuando el equipo no vale, que se cortaban y decían «Los HUEVOS y hay especies que no valen participar», y varios mensajes de combate.

Una compilación de prueba avisa cuando una letra queda fuera de su ventana, y con ella se repiten todos los recorridos. Hasta ahora ha encontrado:

- El botón del equipo, en todos los combates, ponía «POKMON»: su fuente no tiene la «é» minúscula. Ahora pone «POKÉMON». También faltaba la «¡» de «¡LUCHA!», y `check.py` rechaza desde ahora las letras que esa fuente no tenga.
- «ACERCARSE» tapaba el borde de su botón en la Zona Safari. Ahora pone «AVANCE».
- Las 20 descripciones de los tutores de movimientos del Frente se cortaban a mitad de frase.
- El aviso de que el banco no está disponible perdía el punto final.
- La pregunta del Recordador de Movimientos perdía las últimas letras.
- En el PC, un Pokémon de nivel 100 perdía el rótulo del nivel.
- El aviso de autoguardado, «Precisión» en la mochila y la columna «FIJAR» de la consola del chalet se cortaban.

Mirando las pantallas una por una aparecen fallos que esa compilación no detecta:

- El cartel de habilidad ponía el nombre con la posesiva inglesa: «Gyarados'» o «Pikachu's».
- Los objetos sin plural propio añadían una «s»: «Pocións», «Revivirs». `items.h` tiene ahora el plural de los 527 y cada uno se traduce.
- El saldo del banco se escribía encima de «Saldo en el banco». Ahora pone «En el banco».
- En la consola del chalet, los valores tapaban los nombres de las características, y cada fila cortaba la de arriba.
- 30 megapiedras no tenían su nombre oficial: «Mewtwoita X», «Lucarita», «Raichunita X». «Scovillainita» sigue la misma regla, pero no se ha encontrado su nombre publicado.

Los mensajes que se completan con un número o un nombre necesitaban otra lectura, porque solo fallan con el dato puesto:

- Las Bayas: «recogió el 3 Bayas Peragu», «una Zreza ha brotado». Se rehace todo el bloque de plantar, regar y recoger.
- Sacar y tirar objetos en el PC, renovar el repelente, subir PS o PP con una vitamina y cambiar los objetos de dos Pokémon («Pikachu Poción y Snorlax Restos fueron cambiados»).
- En la agenda del móvil, «Prof. Abedul» perdía la última letra.

En una última lectura se corrigen además:

- Las cifras con formato inglés de los premios del Campeonato Mundial y del casino: «30,000,000¥» es ahora «30.000.000¥».
- El rótulo «Fichas» de la sala de premios de Ciudad Azulona, que se emborronaba al abrir dos listas de premios porque eran una casilla demasiado anchas. `widths.py` avisa desde ahora si una lista vuelve a pasarse.
- Varias frases que trataban en masculino a una protagonista.

Las campañas automáticas de Hoenn (87 de 87) y Johto (85 de 85) terminan en español con la compilación anterior a la nueva dificultad de los entrenadores. Johto se juega con chica y Hoenn con chico.

## Recorridos en español

Los recorridos de mGBA buscaban frases en inglés, así que casi nunca se habían pasado sobre la ROM española. `test/overworld/EnglishTextMap.py` genera, a partir de `localization/es/`, una tabla que relaciona cada texto español con el inglés. Con esa tabla, cada recorrido lee la pantalla española como si fuera la inglesa, sin tocar el juego.

Desde `game/`:

```bash
python3 tools/localization/build_es.py -j8
python3 test/overworld/EnglishTextMap.py /tmp/es2en.lua
python3 test/overworld/NativeRunner.py bundle --rom build/es/adventuramundi-es.gba \
  --elf build/es/adventuramundi-es.elf --out /tmp/es
python3 test/overworld/NativeRunner.py run test/overworld/lua/RECORRIDO.lua \
  /tmp/es/adventuramundi.gba --bundle /tmp/es --out /tmp/salida \
  --case-name RECORRIDO --env PW_TEXT_MAP=/tmp/es2en.lua
```

Los cultivos, la cama, el PC, el banco y la consola de la casa ampliada vuelven a tener recorridos obligatorios: `PrivateGardenCrops`, `PrivateChaletServices` y `PrivateChaletStats`.

## ROM para jugar

La ROM de pruebas abre menús que pueden estropear una partida si se pulsan por accidente: R + START en el mapa, SELECT en combate y SELECT en la ficha de un Pokémon. `build_es.py --play` y `make modern DEBUG_MENUS=0` hacen la misma ROM sin ellos. `PlayRomNoDebugMenus.lua` pasa 10/10 en esa ROM y detecta los menús en la de pruebas.
