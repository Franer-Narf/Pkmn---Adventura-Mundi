# Subida de nivel, Golpe Cabeza y combates de simulación

Tres avisos de Franer del 23 de diciembre de 2026, jugando con la ROM española.

## Ventana de subida de nivel

> «Esa ventana sale siempre y de forma grande, hay que ajustarla para que salga solo cuando es necesario y que se ajuste al número de Pokémon que han subido de nivel.»

La ventana tenía siempre sitio para seis Pokémon. Ahora mide lo que ocupan los que han subido, de uno a seis, y queda pegada al mensaje. El entrenador o el Pokémon rival se ven por encima.

Solo sale si alguno ha subido de nivel. Ya era así: en las pruebas nunca salió sin una subida. Con todo el equipo ganando experiencia es fácil que suba alguno en cada combate. `GetLevelUpSummaryRow()` (`src/battle_main.c`) comprueba además que el nivel final sea mayor que el inicial, así que no puede salir vacía.

## Golpe Cabeza

> «Requiere una medalla en la ROM actual, que yo recuerde este simplemente se podía utilizar fuera de combate para golpear árboles robustos.»

Franer tenía razón. El juego pedía la Medalla Colmena de Johto o haber aprendido el movimiento con el tutor del Encinar, y en Hoenn y Kanto decía siempre que faltaba una medalla. Ya no pide nada. Basta con un Pokémon que pueda aprenderlo, como en las demás habilidades de campo.

Los árboles que se podían golpear estaban solo en Johto, en 40 mapas. Desde ese mismo día [responden también los de Hoenn y Kanto](GOLPE_CABEZA.md). Cada golpe puede hacer caer un Pokémon salvaje de la tabla del mapa o no provocar nada.

## Abandonar una simulación

> «Si abandonas el combate, tu equipo no está recuperado después.»

En más de veinte abandonos de prueba, once de ellos en la misma ROM que tenía Franer, los PS, los PP y el estado se recuperaron siempre. El fallo encontrado es otro: si el primer Pokémon se había debilitado, después seguía acompañando al jugador el segundo, como si el primero continuara debilitado, hasta entrar en otro mapa.

El equipo se curaba cuando el Centro Pokémon ya estaba en pantalla y el acompañante ya estaba elegido. Ahora se cura antes de volver, al ganar, perder o abandonar, en todas las simulaciones: `BnetHandleBattleEnd()` (`src/battle_net.c`) y, en las de líderes, `CB2_EndTrainerBattle()` (`src/battle_setup.c`).

Franer confirma que era esto lo que veía.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `BattleNetForfeit.lua`, nuevo | 19/19 en las dos ROM. En la que tenía Franer, 15/19 |
| `LevelUpSummary.lua`, ampliado: de uno a seis Pokémon y un combate ganado sin subidas | 62/62 en las dos ROM. En la inglesa anterior, 56/62 |
| `JohtoHeadbuttTrees.lua`, sin medallas ni marca del tutor | 11/11 en las dos ROM. En la inglesa anterior, 8/11 |
| `CatchSummaryStress.lua`, la ventana después de una captura | 410/410 en la española |
| Otras de simulación: `BnetTerminal1F`, `BattleNetProcedural` y `BattleNetShardEdges` | 60/60, 8/8 y 85/85 en la española |
| Otras de campo: `JohtoBadgeFieldMoves` y `FollowerPartyReorder` | 22/22 y 38/38 en la española |
| `make check TESTS="Whirlpool keeps"`: qué medalla pide cada habilidad de campo | 1/1, antes de juntar los cambios del huevo de Eevee |
| `test/validate-host.py` | 44/44 |
| `tools/localization/check.py` | Sin errores |

La lista completa de 419 recorridos no se ha repetido con estos cambios.

## Hashes

| ROM | SHA-256 |
|---|---|
| Inglesa | `a54ec942829eabd03c90d7db3ec048cf7d3aac8d42a6d4d3bbc7a3c8fc275b5b` |
| Española | `93bde3762857765a40a1318fe59abb5ee13afae50c83214e786eca723703685a` |

El guardado no cambia y las partidas empezadas continúan.
