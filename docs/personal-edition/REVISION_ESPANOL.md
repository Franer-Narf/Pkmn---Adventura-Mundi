# Revisión de la ROM española

Franer pide una comprobación intensa de la ROM española. Está en curso.

## Textos

Se han leído los textos de la ROM española y se han corregido 208: Pokédex, movimientos, habilidades, objetos, bayas, menús y diálogos. La mayoría eran nombres que no coincidían con los oficiales, concordancias y frases traducidas de forma literal. Las comprobaciones de idioma, de ancho y de nombres de `tools/localization/` quedan sin avisos.

Una segunda lectura, después de ver los textos en pantalla, rehace otros 179: las frases del Pokémon que acompaña a la persona, que sonaban a traducción literal, los avisos del Frente de Batalla cuando el equipo no vale, que se cortaban y decían «Los HUEVOS y hay especies que no valen participar», y varios mensajes de combate.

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
