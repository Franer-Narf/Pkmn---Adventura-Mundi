# Obediencia según la amistad (v2.4 y 2.5)

Pedido por Franer el 26 de diciembre de 2026: «Quisiera cambiar la desobediencia según la amistad del pokemon, ¿se puede intentar sin perjudicar partidas de versiones anteriores guardadas?». A la pregunta de si la amistad sustituye a las medallas o cuentan las dos cosas, responde: «Que sustituya a las medallas, los juegos no cuentan con conexión, por lo que esa mecánica es irrelevante para este diseño, ya que los niveles no dependen de la zona por que la experiencia se distribuye de otras maneras.»

El mismo día, después de una primera escala en la que 50 bastaba para obedecer siempre, Franer fija la definitiva: «En 0% desobedecen siempre, en 50 de amistad es 50% y 100 de amistad es 100% de obediencia, asi te obliga a cuidar más de los pokemon antes de luchar.»

Sustituye a la [regla de la 10.8](PHASE10_8.md#obediencia-fuera-de-hoenn).

El 28 de diciembre de 2026 añade para la 2.5: «Ajuste: la obediencia entra en juego después del primer gimnasio.»

## Regla

Hasta ganar la primera medalla, todos los Pokémon obedecen siempre. Vale la primera de cualquier región, y el combate contra ese primer líder todavía se juega sin desobediencia.

Desde esa medalla solo cuenta la amistad. Tener más medallas, el nivel y el entrenador original no influyen.

| Amistad | Veces que desobedece |
|---|---|
| 100 o más | Nunca |
| 75 | 25 de cada 100 |
| 50 | 50 de cada 100 |
| 35 | 65 de cada 100 |
| 0 | Siempre |

Cada punto que falta para 100 es un 1 % más. Cuando desobedece, la mitad de las veces usa al azar otro de sus movimientos, si puede. La otra mitad holgazanea, se duerme o se golpea a sí mismo; estas dos últimas son más probables cuanto menor es la amistad.

- **Casi todos empiezan en 50**, también los tres iniciales de cada región y los regalados. Con una medalla, obedecen la mitad de las veces si no les ha subido la amistad.
- **Obedecen desde el principio** los que salen de un huevo, que empiezan en 120, y el Latios o Latias inicial, en 191. También los capturados con Amigo Ball, en 150, y las especies que empiezan en 100 o 140: Clefairy, Chansey, Ambipom, Croagunk, Luxio, Pachirisu, Mew, Celebi y Jirachi, entre otras. Los demás Latios y Latias empiezan en 90.
- **Empiezan en 35** los de carácter difícil: las familias de Dratini, Larvitar, Bagon, Beldum, Ralts, Aron, Houndour, Sneasel, Murkrow, Misdreavus, Duskull, Shuppet, Carvanha y Cacnea, además de Absol, Sableye, Chatot, las tres aves, los tres perros y los tres Regis.
- **Empiezan en 0** Mewtwo, Lugia, Ho-Oh, Kyogre, Groudon, Rayquaza, Deoxys y Buneary, que, con una medalla, no obedecen ninguna orden hasta que les sube la amistad.
- **La amistad sube** como siempre. Por debajo de 100 da 5 puntos subir de nivel o tomar una vitamina, 3 un masaje, un corte de pelo o un combate de Gimnasio o Liga, y 1 cada 256 pasos de media. El Cascabel Alivio aumenta la mitad cada subida. Un Pokémon que empieza en 50 llega a 100 con diez niveles o diez vitaminas. Baja un punto al debilitarse, o 5 si el rival le saca 30 niveles.
- **Obedecen siempre**, como antes, los Pokémon del Frente Batalla, los del compañero en combates dobles y los de los combates de demostración.

## Partidas anteriores

El guardado v16/AMND no cambia de tamaño ni de posiciones. La amistad ya se guardaba con cada Pokémon.

Para que ningún Pokémon que ya obedecía empiece a desobedecer, la primera vez que se continúa una partida anterior suben a 100 los que tengan menos: los del equipo, las cajas y las guarderías. Los huevos no se tocan, porque guardan en ese campo los ciclos que les faltan. Se hace una sola vez y lo recuerda un bit libre de SaveBlock2 (`friendshipObedienceReady`, bit 5 de `0x92`). Los que se capturen después empiezan con la amistad de su especie.

El ajuste de la 2.5 tampoco cambia el guardado. Mira las medallas que ya guarda la partida: si hay alguna, todo sigue como en la v2.4, y si no hay ninguna, los Pokémon obedecen hasta conseguirla.

## Diálogos

Cambian 12 textos en los dos idiomas. Los ocho líderes de Hoenn ya no prometen obediencia con su medalla y conservan el resto. Cuatro vecinos, en Ciudad Férrica, Ciudad Malva (dos) y el Encinar, hablaban de medallas y ahora explican que el Pokémon tiene que coger cariño al entrenador. Con el ajuste de la 2.5 siguen siendo ciertos y no se tocan.

## Dónde está

- `include/config/battle.h`: `B_OBEDIENCE_FRIENDSHIP`, la amistad con la que obedece siempre. Sustituye a `B_OBEDIENCE_MECHANICS`.
- `src/battle_util.c`: `GetDisobedienceChance` y `GetAttackerObedienceForAction`.
- `src/event_data.c`: `HasAnyBadge`, que mira las 32 medallas de Hoenn, Johto, Kanto y Sinnoh.
- `src/pokemon.c`: `MigrateFriendshipObedience`, que se llama desde `LoadGameSave`.

No cambia la penalización al capturar Pokémon de nivel alto sin las medallas de Hoenn, que es otra regla.

## Comprobaciones de la 2.5

| Prueba | Inglesa | Española |
|---|---|---|
| Sin medallas y con 0 de amistad, 10 turnos en cada una de las cuatro regiones | 0 desobedecidas | 0 desobedecidas |
| Solo con la primera medalla de una región y 0 de amistad, 10 turnos por región | 10 de 10 en las cuatro | 10 de 10 en las cuatro |
| Con una medalla y 50 de amistad | 19 de 30 | 14 de 30 |
| Con una medalla y 100 de amistad, 10 turnos en cada región | 0 desobedecidas | 0 desobedecidas |
| Con las 24 medallas de Hoenn, Kanto y Johto y 0 de amistad | 10 de 10 | 10 de 10 |

Es el recorrido `GlobalObedience`, que pasa 43 de 43 en las dos ROM. `test/pokemon.c` comprueba además `HasAnyBadge` con una medalla de cada región. Pasa 35 de 35, y `validate-host.py`, 45 de 45. Las pruebas en C no compilaban en `sinnoh-2.5` desde que las órdenes de los mapas admiten las variables de Sinnoh, porque `include/test/overworld_script.h` no conocía ese intervalo. Queda corregido. No se ha jugado un Gimnasio entero para ver el cambio al ganar la medalla: las pruebas activan la marca de la medalla.

## Comprobaciones de la v2.4

| Prueba | Resultado |
|---|---|
| `GlobalObedience`, en las dos ROM, 30 turnos por caso. Con 100 de amistad y sin medallas, en Hoenn, Johto y Kanto | 0 órdenes desobedecidas |
| El mismo recorrido con 50 de amistad | 13 de 30 desobedecidas en la española y 14 de 30 en la inglesa |
| El mismo recorrido con 0 de amistad, sin medallas y con las 24 | 30 de 30 desobedecidas en los dos casos |
| Partida guardada con la v2.3, en las dos ROM: Rayquaza con 0, Dratini con 35 y Slugma con 50, en el equipo, los dos primeros también en una caja, y un huevo | 8 de 8. Todos suben a 100, el huevo conserva sus 100 pasos y un Rayquaza nuevo empieza en 0 y sigue en 0 tras guardar y continuar |
| Primer combate de Hoenn y de Kanto con un inicial recién elegido, en la ROM inglesa y sin tocar su amistad | El inicial desobedece algunos turnos y los dos combates terminan bien |
| `make check TESTS="test/pokemon.c"`: porcentajes, y equipo, cajas, guarderías y huevos de una partida anterior | 34 de 34 |
| Los 428 recorridos obligatorios, en la ROM española | 420 pasan a la primera y los otros ocho tras corregir las pruebas |
| `validate-host.py` | 45 de 45 |

Los ocho recorridos que no pasaron tenían el fallo en la prueba:

- `FrontierFacilityStress` y `ArenaJudgeStress` comparan el equipo antes y después, y la subida de amistad de `lib.lua` lo cambiaba. Ahora no toca los combates del Frente Batalla.
- `TravelSaveContinue` borraba la marca de amistad al preparar la partida. Se corrigen también los demás recorridos que escribían ese byte entero.
- `DexNavHudFrames`, `FrostyGrassFieldEffect`, `LinkEraRemnants`, `FlowerCrownQuestStorage` y `DroughtNightTint` ya fallaban igual en `main` antes de este cambio. Dependían de dónde estuviera un vecino, de un Pokémon salvaje o del momento exacto. Ahora esperan lo necesario.

La lista completa se pasó antes de unir los Pokémon de la Ruta Helada. Después se compilaron otra vez las dos ROM y se repitieron `GlobalObedience` y la partida de la v2.3 en las dos, y otros 15 recorridos en la española. Pasan todos.

Las campañas automáticas largas se han adaptado y no se han vuelto a jugar enteras.

La ROM inglesa ocupa 22.832.628 B y la española 22.945.392 B. EWRAM 239.576 B e IWRAM 28.220 B, sin cambios.
