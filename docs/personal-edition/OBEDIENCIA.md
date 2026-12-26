# Obediencia según la amistad (v2.4)

Pedido por Franer el 26 de diciembre de 2026: «Quisiera cambiar la desobediencia según la amistad del pokemon, ¿se puede intentar sin perjudicar partidas de versiones anteriores guardadas?». A la pregunta de si la amistad sustituye a las medallas o cuentan las dos cosas, responde: «Que sustituya a las medallas, los juegos no cuentan con conexión, por lo que esa mecánica es irrelevante para este diseño, ya que los niveles no dependen de la zona por que la experiencia se distribuye de otras maneras.»

Sustituye a la [regla de la 10.8](PHASE10_8.md#obediencia-fuera-de-hoenn).

## Regla

Solo cuenta la amistad. Las medallas, el nivel y el entrenador original no influyen.

| Amistad | Veces que desobedece |
|---|---|
| 50 o más | Nunca |
| 35 | 15 de cada 100 |
| 20 | 30 de cada 100 |
| 0 | 50 de cada 100 |

Por debajo de 50, cada punto que falta es un 1 % más. Cuando desobedece, la mitad de las veces usa un movimiento al azar de los suyos. La otra mitad holgazanea, se duerme o se golpea a sí mismo; estas dos últimas son más probables cuanto menor es la amistad.

- **Casi todos empiezan en 50** y obedecen desde la captura. Los que salen de un huevo empiezan en 120, y el Latios o Latias inicial en 191.
- **Empiezan en 35** los de carácter difícil: las familias de Dratini, Larvitar, Bagon, Beldum, Ralts, Aron, Houndour, Sneasel, Murkrow, Misdreavus, Duskull, Shuppet, Carvanha y Cacnea, además de Absol, Sableye, Chatot, las tres aves, los tres perros y los tres Regis.
- **Empiezan en 0** Mewtwo, Lugia, Ho-Oh, Kyogre, Groudon, Rayquaza, Deoxys y Buneary.
- **La amistad sube** como siempre: al subir de nivel, caminar, dar vitaminas, los masajes y el Cascabel Alivio. Baja un punto al debilitarse, o más si el rival le saca 30 niveles.
- **Obedecen siempre**, como antes, los Pokémon del Frente Batalla, los del compañero en combates dobles y los de los combates de demostración.

## Partidas anteriores

El guardado v16/AMND no cambia de tamaño ni de posiciones. La amistad ya se guardaba con cada Pokémon.

Para que ningún Pokémon que ya obedecía empiece a desobedecer, la primera vez que se continúa una partida anterior suben a 50 los que tengan menos: los del equipo, las cajas y las guarderías. Los huevos no se tocan, porque guardan en ese campo los ciclos que les faltan. Se hace una sola vez y lo recuerda un bit libre de SaveBlock2 (`friendshipObedienceReady`, bit 5 de `0x92`). Los que se capturen después empiezan con la amistad de su especie.

## Diálogos

Cambian 12 textos en los dos idiomas. Los ocho líderes de Hoenn ya no prometen obediencia con su medalla y conservan el resto. Cuatro vecinos, en Ciudad Férrica, Ciudad Malva (dos) y el Encinar, hablaban de medallas y ahora explican que el Pokémon tiene que coger cariño al entrenador.

## Dónde está

- `include/config/battle.h`: `B_OBEDIENCE_FRIENDSHIP`, la amistad con la que obedece siempre. Sustituye a `B_OBEDIENCE_MECHANICS`.
- `src/battle_util.c`: `GetDisobedienceChance` y `GetAttackerObedienceForAction`.
- `src/pokemon.c`: `MigrateFriendshipObedience`, que se llama desde `LoadGameSave`.

No cambia la penalización al capturar Pokémon de nivel alto sin las medallas de Hoenn, que es otra regla.

## Comprobaciones

| Prueba | Resultado |
|---|---|
| `GlobalObedience`, en las dos ROM, 30 turnos por caso sin ninguna medalla: 50 de amistad en Hoenn, Johto y Kanto | 0 órdenes desobedecidas |
| El mismo recorrido con 0 de amistad, sin medallas y con las 24 | Desobedece en los dos casos |
| Partida guardada con la v2.3, en las dos ROM: Rayquaza con 0 y Dratini con 35, en el equipo y en una caja, y un huevo | 8 de 8. Los dos suben a 50, el huevo conserva sus 100 pasos y un Rayquaza nuevo empieza en 0 y sigue en 0 tras guardar y continuar |
| `make check TESTS="test/pokemon.c"`: porcentajes, y equipo, cajas, guarderías y huevos de una partida anterior | 34 de 34 |
| Los 428 recorridos obligatorios, en la ROM española anterior a unir el cambio del huevo de Lati@s | 426 pasan a la primera. Los otros dos pasan tras adaptarlos |
| 19 recorridos de obediencia, huevo inicial, viajes y guardado, en la ROM española final | Pasan todos |
| `validate-host.py`, `check.py` y `widths.py` | 45 de 45, PASS y PASS |

De los dos que no pasaron, `OweContactCoordEvent` llevaba un Mewtwo recién creado, que ahora empieza con 0 de amistad, y `GlobalTeamTravel` borraba el bit nuevo al preparar la partida. Los recorridos que bajaban el nivel de encuentro para que su Pokémon obedeciera le dan ahora amistad con `F.setFriendship`. Las campañas automáticas se han adaptado igual y no se han vuelto a jugar enteras.

La ROM inglesa ocupa 22.832.580 B y la española 22.945.344 B. EWRAM 239.576 B e IWRAM 28.220 B, sin cambios.
