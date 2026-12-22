# Encuentros con los ayudantes de los profesores

Franer pidió encuentros al azar para mantener la amistad con el rival, con un tono más romántico después de la Liga, y aprobó el guion el 22 de diciembre de 2026. Este informe recoge qué se añade, cómo funciona y cómo se ha probado.

## Decisiones de Franer

- Los encuentros son con los ayudantes de los tres profesores, no solo con el rival de Hoenn. Felicitan, dan objetos y desafían.
- Un objeto clave, que se da a quien sea especial, activa los diálogos románticos con esa persona, y acaban juntos.
- Los encuentros llegan cada 2 a 7 días del juego.
- Si no se da la pulsera, no hay ninguna escena de atardecer.
- Cuando son pareja se despiden con algún «te quiero», y se la puede encontrar en la isla al azar pero con mucha frecuencia, simplemente estando, con una de las acciones habituales. También puede estar dentro de la casa.

## Quiénes son

| Región | Jugador chico | Jugadora chica |
|---|---|---|
| Hoenn, Prof. Abedul | Aura (May) | Bruno (Brendan) |
| Kanto, Prof. Oak | Hoja (Leaf) | Rojo (Red) |
| Johto, Prof. Elm | Lira (Lyra) | Eco (Ethan) |

Son personajes muy jóvenes. El guion se queda en el cariño, los nervios y las ganas de verse.

## Cómo se juega

1. **Tras la Liga de Hoenn** empiezan los encuentros. Cuando toca uno, la persona espera en el siguiente de los 12 lugares que se visite: Ruta 104, Pueblo Verdegal, Pueblo Azuliza, Ciudad Algaria, Ruta 1, Ruta 25, Isla Canela, Playa Tesoro, Ruta 30, Parque Nacional, Pueblo Azalea y Ruta 39. Nunca repite el último lugar.
2. **En cada encuentro** saluda, habla de algo suyo y hace una de tres cosas al azar: charlar, dar un regalo o proponer un combate, que se puede rechazar. Si se pierde el combate, el equipo se cura y no se vuelve al Centro Pokémon.
3. **En la primera visita a Pueblo Paleta**, el ayudante de Hoenn presenta al de Kanto. Regalan una Lujo Ball.
4. **En Pueblo Primavera, tras la Liga de Kanto**, aparece el ayudante de Johto. Da un Cascabel Alivio y un paquete de mamá con la **Pulsera Gemela**.
5. **La Pulsera Gemela** se ofrece durante un encuentro. El juego pregunta dos veces, porque no se puede cambiar de idea. Desde entonces, dos de cada tres encuentros son con esa persona, con cinco conversaciones propias en orden. Los otros dos ayudantes dan la enhorabuena.
6. **El atardecer** queda disponible tras la Liga de Johto y tres de esas conversaciones. La persona invita al despedirse y espera en Villa Raíz y en el muelle de la isla. Se puede dejar para otro momento.
7. **Desde entonces son pareja.** Pasa en la isla dos de cada tres días del juego, junto al muelle, al lago o delante de la casa. Si el chalet está comprado, también puede estar dentro: en la cocina, junto a la chimenea o en el estudio de la planta alta. Cada día está en un solo sitio, con un saludo propio de ese sitio, y los encuentros por las regiones continúan.

Si un regalo no cabe en la mochila, quien lo trae se queda en ese lugar hasta que se recoja.

## Datos técnicos

- `src/companions.c` decide quién aparece. `Companions_OnMapLoad()` se ejecuta en cada carga de mapa, antes del guion del mapa y de crear los objetos. Los diálogos y las escenas están en `data/scripts/companions.inc` y `data/text/companions.inc`.
- El encuentro se calcula con el número de identificación de la partida y el día, así que cargar otra vez no lo cambia.
- Los seis sitios de la isla están en `sIslandSpots`, con su mapa. Los tres de la casa solo entran en el sorteo con el chalet comprado, y el atardecer sigue siendo siempre en el muelle.
- Un solo objeto por mapa, con el gráfico variable B. Pueblo Paleta usa también el C.
- Diez entrenadores nuevos, del 1796 al 1805. El equipo de Aura y Bruno depende del inicial. Los niveles siguen el [escalado común](NIVEL_ENTRENADORES.md): un sorteo por entrenador, entre el 85 % y el 110 % de un nivel de referencia que sale de los dos Pokémon más fuertes del jugador.
- El atardecer usa el tono de tarde que ya tenía el motor (`TIME_EVENING`), solo durante la escena.
- `RIVAL_BATTLE_HEAL_AFTER` activaba por error el modo de combate de tutorial, en el que el rival podía huir como un Pokémon salvaje. Nadie más usaba esa opción sola. Corregido en `src/battle_setup.c`.
- Al continuar una partida guardada en un mapa que ahora tiene un objeto más, el juego completa la plantilla que falta (`LoadSaveblockObjEventScripts`). La persona aparece al volver a entrar en el mapa.

## Guardado

El formato v16/AMND no cambia de tamaño ni de posiciones. Se usan cuatro variables (`0x4091`, `0x409B`, `0x409D`, `0x40A1`) y ocho marcas (`0x2F` a `0x36`) que estaban libres. La Pulsera Gemela es el objeto 894 y no aumenta los datos por objeto.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `Companions.lua`, nuevo, con jugador chico y chica | 516/516 en la inglesa y 514/514 en la española |
| `PrivateIslandHome.lua` y `PrivateIslandJirachi.lua` | 85/85 y 23/23 en las dos ROM |
| Paletas de sprites en los 12 lugares | Entre 4 y 9 de 16 en uso |
| Recorridos anteriores de los mapas y sistemas afectados, en la ROM inglesa | 55 de 56 a la primera. `KantoBeforeJohto.lua` pasa después de adaptarlo a la escena nueva de Pueblo Primavera, 28/28 en las dos ROM |
| `check.py`, `widths.py` y `ValidateTextWidth.py` | PASS, 304 textos nuevos |
| `test/validate-host.py` | 44/44 |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py`, `SavePatch.py` y exclusión de Arceus | PASS |

`Companions.lua` escribe las marcas de la historia y el tiempo jugado y usa los controles normales para lo demás. Las derrotas se juegan. Las victorias se fijan desde la prueba.

`VerifyPrivateIsland.py`, `ValidateMapEvents.py` y `ValidateRegionText.py` conocen ahora el objeto nuevo, las dos marcas compartidas entre regiones y las tres frases de Johto que nombran Hoenn a propósito.

## Sin comprobar

- Una partida completa jugada de principio a fin con los encuentros.
- Los recorridos manuales del chalet y la parcela, que necesitan partidas personales.
- La opinión de una persona sobre el tono de los diálogos dentro del juego.

## Tamaños y hashes

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `2dc859130e66f965482fa381b5ff0d0924ed1dfd0cb81a9431f2842d56ad2a37` |
| ROM española | `b502c1022a08e763d5fdd67b20f84e56b0a36bf66ce4871b6024d2b75c14ecfd` |

| Recurso | ROM inglesa | ROM española |
|---|---|---|
| ROM | 23.094.740 B | 23.207.460 B |
| EWRAM | 239.564 B | 239.564 B |
| IWRAM | 28.220 B | 28.220 B |

Las ROM no se publican en el repositorio.
