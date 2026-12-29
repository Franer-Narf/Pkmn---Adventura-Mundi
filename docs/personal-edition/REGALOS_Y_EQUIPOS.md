# Regalos y Pokémon fijos de la versión con nombre propio

Encargo B01 a B04 del informe del 28 de diciembre de 2026, para la 2.5. Solo cambia algo para una chica llamada «censurada» y un chico llamado «censurado», con el nombre en mayúsculas o minúsculas. Decide [el mismo criterio](AYUDANTES.md#versión-con-nombre-propio) que cambia al rival, `RivalVariant_Get()`. Con cualquier otro nombre, el juego es el de siempre. Los huevos del principio y de la Ruta 103 no cambian.

## Qué recibe cada uno

| Cuándo | Chica «censurada» | Chico «censurado» |
| --- | --- | --- |
| En casa, después de la escena de la tele | Lapras de nivel 5 y las MT de Terremoto, Rayo Hielo y Pulso Umbrío | Nada nuevo |
| Al recibir la Pokédex de Abedul | Piedra Lunar de Abedul y 15 Poké Balls de «censurado», en lugar de 5 | Nada nuevo |
| En el Museo Oceánico, tras la Medalla Dinamo | Riolu de nivel 5, de «censurado» | Latias de nivel 5, de «censurada» |

- **Datos.** Los tres Pokémon tienen 31 en los seis IV y 85 en los seis EV, que suman 510. Se les puede poner mote.
- **Sin sitio.** Lo que no cabe se guarda y se entrega en otra visita, una sola vez. La madre guarda por separado el Lapras y cada MT, Abedul guarda la Piedra Lunar y el rival espera en el museo.
- **La cita.** El rival llama en cuanto termina el diálogo de Erico, y espera en la planta baja del museo cuando ya no están los reclutas del Equipo Aqua. Después de dar el regalo se va para siempre.
- **«Medalla Dinamo».** Los textos nombran la medalla y no dicen «la tercera», porque los gimnasios pueden hacerse en otro orden.
- **«Ieja».** Es un mote a propósito. Franer lo cambia el 29 de diciembre de 2026: antes era «hieja».
- **Riolu.** Nunca sale variocolor. Hasta ese mismo día lo era siempre, y Franer pide uno normal.

## Equipo del rival

Desde el segundo combate, el de Ciudad Férrica, el rival lleva siempre dos Pokémon fijos con 31 IV y 85 EV en todo. En el primero, en la Ruta 103, sigue solo con su inicial.

| Rival | Pokémon fijos |
| --- | --- |
| «Censurada» | Latias y Lapras |
| «Censurado» | Latios y Latias |

- Van justo antes del inicial, que cierra el equipo. Los demás conservan los IV y EV que les tocan por su entrenador.
- El equipo no pasa de seis. En los encuentros posteriores a la Liga, que ya eran de cinco, el primero, Tropius, deja su sitio.
- Nivel y movimientos salen del [escalado común](NIVEL_ENTRENADORES.md). El Latios que «censurado» llevaba tras la Liga tenía cuatro movimientos escritos y ahora sigue esa misma regla.
- `RivalVariant_AddSignatureMons()` recibe el rival y el equipo, y sirve también para Sinnoh.

## Decisiones técnicas

- **MT de Pulso Umbrío.** No existía. Es la MT51 y ocupa el hueco de objeto 632, que estaba reservado y vacío. Es de uso ilimitado, como las demás. Los entrenadores no la usan para aprender el movimiento, así que sus equipos no cambian.
- **Primer combate.** Con Lapras en el equipo, el de rescate de Abedul empezaría con Lapras. Pelea el inicial recién elegido y después se recupera el orden.
- **Partidas empezadas.** Los regalos de casa y de Abedul son solo para partidas nuevas, como confirma Franer. La llamada del museo sí llega a una partida anterior que ya tenga la Medalla Dinamo, al andar por el exterior de Hoenn.

## Guardado y memoria

El formato no cambia. Se usan ocho marcas que estaban libres, de `0x38` a `0x3F`, que valen cero en las partidas anteriores.

| Recurso | `sinnoh-2.5` en `298d232a` | Con los regalos | Variación |
| --- | ---: | ---: | ---: |
| ROM inglesa | 23.053.360 B | 23.057.796 B | +4.436 |
| ROM española para jugar | 23.146.800 B | 23.151.064 B | +4.264 |
| EWRAM | 240.032 B | 240.032 B | 0 |
| IWRAM | 28.220 B | 28.220 B | 0 |

SHA-256 de las ROM probadas, que no se suben:

```text
d5723d274b23ce46d62f0d0d2ffd4d3e6303ccb6b9d6184ea034edaddc4c1b8c  adventuramundi.gba
dac578a178498483467af2408c4c318344d037d2c43d37b032a1a03c58b7ce40  adventuramundi-es.gba
e61859a332b8130912cce05979292c02ebe2879a575502b2ef54dc4bd08ba694  adventuramundi-es-play.gba
```

## Pruebas

| Prueba | Resultado |
| --- | --- |
| `RivalGifts.lua`, nuevo | 156/156 en la inglesa y 156/156 en la española |
| `RivalGiftsPlayed.lua`, nuevo, con la chica desde la pantalla de título hasta la Pokédex, sin preparar nada | 29/29 en la inglesa y 29/29 en la española |
| `test/battle/rival_signature_mons.c`, nuevo | Pasa. Cuándo hay Pokémon fijos, equipo completo o de media pareja, sin repetidos, IV y EV tras escalar y niveles por debajo del inicial |
| `Companions.lua`: nombre propio, puerta y acciones | 132/132, 8/8 y 26/26 en la inglesa |
| `HoennStarter.lua` sin huevo y con él, `PersonalNameTyped.lua` y `BagTMCancelMessage.lua` | 45/45, 45/45, 65/65 y 7/7 en la inglesa |
| `check.py`, `widths.py` y `ValidateTextWidth.py` | PASS |
| Guiones, eventos, marcas de ocultación, textos por región, objetos entregados y capacidad | Sin errores |
| `AuditGenerationCap.py`, `SavePatch.py --check` y exclusión de Arceus en las dos ROM | 479 entradas, 26/26 y PASS |

`RivalGifts.lua` escribe el nombre, las marcas de la historia y los objetos, y va de un mapa a otro con saltos. Las conversaciones, los pasos y los menús usan los controles normales. Incluye guardar en las dos ranuras y continuar, equipo, cajas y mochila llenos, y los equipos de los 18 combates de cada rival.

**Unión con los mapas de Sinnoh y la ola 1B (`37d0ef17`).** Se repitieron en las dos ROM `RivalGifts.lua`, `RivalGiftsPlayed.lua`, los textos y la exclusión, y las pruebas en C pasan todas. ROM inglesa 23.288.116 B y española con menús de pruebas 23.399.740 B, EWRAM 240.288 B e IWRAM 28.220 B.

```text
58f7e13e90c7b7ee572af63569b859db21898f132a8e39a95deab8f477618d6d  adventuramundi.gba
8ad2fcd423efbbd3a4619ebacb0bb508bc39ad3d93ef0c4061f75703c3648cc9  adventuramundi-es.gba
```

**Cambios del 29 de diciembre.** Con Riolu normal, «ieja» y las 15 Poké Balls, sobre `eb239956`, se repitieron en las dos ROM los dos recorridos, los textos, los guiones y la exclusión. ROM inglesa 25.051.812 B y española con menús de pruebas 25.121.316 B, EWRAM 241.216 B e IWRAM 28.220 B. El guardado no cambia.

**Las primeras capturas del laboratorio** tenían el fondo negro y no salía el rival. Era de la prueba: repetía la escena con la jugadora ya dentro y no quitaba la marca que oculta al rival. En la partida jugada, los dos están en su sitio. La jugadora se para una casilla por debajo de Abedul, como en el juego original, y su cabeza tapa parte de la bata.

**Sin comprobar:** el recorrido seguido de la Pokédex al museo, una partida real de la v16 con la Medalla Dinamo, la vista de los regalos en las cajas del PC y el combate por parejas con el rival en la ROM.
