# Golpe Cabeza en Hoenn y Kanto

> «¿Y los árboles de Hoenn que no son palmeras?»

Los árboles de Hoenn y Kanto eran solo decorado. El 23 de diciembre de 2026 Franer elige que respondan a Golpe Cabeza en las dos regiones, como los de Johto. Hay 40 mapas en Hoenn y 40 en Kanto y las Islas Sete.

## Cómo funciona

Con un Pokémon que pueda aprender Golpe Cabeza en el equipo, basta con pulsar A ante un árbol. También se puede elegir el movimiento en el menú del equipo. No hace falta medalla. Uno de cada tres golpes hace caer un Pokémon, igual que en Johto. Los demás no provocan nada. El nivel sigue la regla de los demás salvajes.

No responden las palmeras, los árboles puntiagudos de Pueblo Azuliza, los arbustos redondos ni las copas por debajo de las que se puede pasar. Los troncos con entrada a una base secreta conservan Daño Secreto.

## Qué cae

Las especies van de la más frecuente a la más rara: 60, 30, 5, 4 y 1 de cada cien. Las eligió Claude, todas de las tres primeras generaciones, y **falta que Franer las confirme**.

| Zona | Pokémon |
|---|---|
| Hoenn, de Villa Raíz a Ciudad Petalia | Taillow, Seedot, Wurmple, Slakoth, Heracross |
| Bosque Petalia, Ciudad Férrica y rutas 104, 115 y 116 | Slakoth, Taillow, Seedot, Pineco, Heracross |
| Ciudad Portual, Ciudad Malvalona, Pueblo Verdegal y rutas 110, 117 y 118 | Taillow, Seedot, Aipom, Pineco, Heracross |
| Montaña: Pueblo Lavacalda, Pueblo Pardal, Monte Cenizo y rutas 111 a 114 | Pineco, Spinarak, Taillow, Aipom, Heracross |
| Ciudad Arborada y rutas 119 y 120 | Slakoth, Seedot, Tropius, Kecleon, Heracross |
| Ciudad Calagua, Ciudad Algaria, Arrecípolis y rutas 121, 123 y 127 | Taillow, Pineco, Kecleon, Aipom, Heracross |
| Zona Safari de Hoenn | Pineco, Aipom, Exeggcute, Pinsir, Heracross |
| Kanto, de Pueblo Paleta a la ruta 4, con el Bosque Verde | Caterpie, Weedle, Pidgey, Exeggcute, Pinsir |
| Centro de Kanto, ruta 23 y Meseta Añil | Spearow, Mankey, Exeggcute, Hoothoot, Pinsir |
| Ciudad Fucsia y rutas 12 a 18 | Venonat, Exeggcute, Spearow, Aipom, Pinsir |
| Zona Safari de Kanto | Exeggcute, Venonat, Aipom, Pinsir, Scyther |
| Islas Sete | Ledyba, Spinarak, Hoothoot, Pineco, Heracross |

El Parque Nacional de Johto usa los mismos dibujos que Kanto, así que sus árboles también responden: Spinarak, Pineco, Hoothoot, Exeggcute y Heracross. En la Isla Privada, el Frente Batalla y las islas de los legendarios, el Pokémon golpea el árbol pero nunca cae nada.

La Pokédex muestra estas zonas en el mapa de cada especie.

## Datos técnicos

- Las casillas de árbol llevan `MB_HEADBUTT_TREE` en los atributos de sus tilesets. Solo se ha cambiado `MB_NORMAL`, salvo en tres troncos macizos: `0x218` de Lavacalda y `0x2F8` y `0x2F9` de Algaria.
- `headbutt_mons` es un campo nuevo de `wild_encounters.json`. Va aparte de `rock_smash_mons` porque hay mapas con árboles y rocas. Los mapas de Johto siguen usando la tabla de rocas.
- `HeadbuttWildEncounter()` (`src/wild_encounter.c`) elige la tabla. Un árbol que no bloquea el paso no responde.
- `AuditWaterEncounters.py` avisa si un mapa con árboles alcanzables no tiene tabla.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `HeadbuttHoennKanto.lua`, nuevo: cinco mapas, una copa, un árbol de Azuliza y suelo libre | 35/35 en las dos ROM |
| `JohtoHeadbuttTrees.lua` | 11/11 en la española |
| Los 421 recorridos obligatorios, sobre la ROM española | Pasan todos, unos 300 en una compilación algo anterior. Tras juntar los últimos equipos de Vito y Leti, Plubio, Sixto y Fátima se han repetido siete |
| `test/validate-host.py` | 44/44 |
| `tools/localization/check.py` | Sin errores |
| `AuditWaterEncounters.py` | Solo avisa de los mapas sin tabla citados arriba y de tres de la Zona Safari de Johto, que ya no la tenían |

`HofDexNumbers.lua` y otros recorridos llaman a los especiales por su número, así que los nuevos van siempre al final de `specials.inc`. `OweEggOnlyParty.lua` espera más pasos a que salga un Pokémon, porque a veces no bastaban.

## Hashes

| ROM | SHA-256 |
|---|---|
| Inglesa | `fe52155e1922d262fb1f4e937ca6f84ca7853dc0199822136c0516076f7311c7` |
| Española | `ea86a66cc0babdb0f4138b92047128823dd96cdae2f755e7998db31134b0bbb8` |
