# Pokéathlon

Pedido por Franer entre el 25 y el 26 de diciembre de 2026, probado por él en diez ROM aparte y aprobado para la v2.4: «Y se puede ya pasar a 2.4, no hace falta otra Rom, buen trabajo.»

## Dónde está

La Carpa Pokéathlon queda al oeste de la Ruta 35 de Johto, por un camino de arena. Fuera tiene una pista con Pokémon corriendo y un podio. Tres calles de una casilla cada una llevan hasta la puerta, y la del medio queda justo delante. En la planta baja están los mostradores de las dos carreras, una batidora de Pokécubos y un anciano que regala el Tubo Pokécubos a quien no lo tenga. Por la escalera se sube a las gradas.

## Carreras

Corren tres, cada uno en una calle al azar que avanza con su corredor. Cada equipo tiene su color en la barra de arriba, en la sombra y en los resultados. Al llegar a la meta, A salta la espera de los demás.

- **Saltaobstáculos:** un Pokémon, y A para saltar. Saltar justo antes de la valla da velocidad, y chocar la quita. Hay 15, 20 o 25 vallas según el nivel, y algunas son dobles.
- **Carrera Relevos:** tres Pokémon. Arriba y abajo esquivan, A salta el barro y B da el relevo. L y R también lo dan. Correr y saltar cansan, y esperar recupera. El relevo sobre una franja azul da velocidad.

## Competir y entrenar

Se compite una vez por día de juego, entre las dos carreras. Entrenar es gratis y no tiene límite.

| Nivel | Cuota | Premio del 1.º |
|---|---|---|
| Fácil | 3000 | 6000 |
| Normal | 3000 | 12500 |
| Difícil | 3000 | 30000 |

El primero recupera también la cuota, el segundo solo la cuota y el tercero la pierde.

Correr sube la amistad de los que participan, también al entrenar:

| Nivel | Sin chocar (1.º / 2.º / 3.º) | Chocando (1.º / 2.º / 3.º) |
|---|---|---|
| Fácil | 15 / 10 / 5 | 5 / 3 / 1 |
| Normal | 30 / 20 / 10 | 7 / 5 / 3 |
| Difícil | 50 / 30 / 10 | 10 / 7 / 5 |

## Estrellas

Cada especie tiene de 0 a 5 estrellas en Velocidad, Salto, Precisión, Resistencia y Fortaleza. Parten de las de HeartGold y SoulSilver con una menos. Las condiciones suben hasta cuatro, sin pasar de cinco: Dulzura para Velocidad, Belleza para Salto, Ingenio para Precisión, Dureza para Resistencia y Carisma para Fortaleza. Los datos están en `game/src/data/pokeathlon_performance.h`.

Un Pokémon come todos los Pokécubos que se le den. El lustre ya no pone límite, tampoco para los concursos.

## Apuestas

En las gradas se elige una carrera, después por quién apostar y después cuánto: 500, 1000, 2000, 5000 o 10000, o solo mirar. Los tres participantes los lleva el juego y no hay límite diario. Si gana el elegido, se cobra la apuesta por su cuota. La cuota sale de las estrellas de cada uno, va de 1,1 a 9,9 y deja a la casa alrededor de un 10 %. B salta al final de la carrera.

Los Pokémon que corren en la pista de las gradas y el que anima cambian en cada visita.

## El Pokéathlon de Sinnoh

Está en el edificio al norte de la Zona de Combate y tiene dos pruebas propias, elegidas por Franer el 29 de diciembre de 2026. En las dos compite un Pokémon contra dos rivales. La cuota, los premios, la amistad, las estrellas y las apuestas son los de Johto, y la competición del día es una sola para las dos regiones.

- **Rompelosas:** treinta segundos para romper más losas que los demás. Una aguja va y viene por una barra, y A golpea. En el verde rompe unas tres losas, en el amarillo menos de dos y en el rojo casi ninguna, y además le duele. Varios golpes perfectos seguidos rompen más. Cada golpe cansa, y con menos de media energía pega más flojo. La Fortaleza da fuerza, la Precisión ensancha el centro y la Resistencia hace que se canse menos. La aguja va más deprisa en cada nivel.
- **Descenso Nevado:** una pista de nieve. Arriba y abajo para pasar entre las banderas y A para saltar los montículos. Cada puerta da velocidad, hasta cuatro veces, y saltarse una la quita toda y frena. Saltar justo antes de un montículo da impulso, y no saltarlo tira al suelo. La Velocidad manda, la Precisión ayuda a recuperarse y el Salto alarga el impulso. En cada nivel hay más obstáculos y más seguidos.

Rivales, que siguen las mismas reglas:

| Nivel | Rompelosas, losas de media | Descenso Nevado, segundos de media |
|---|---|---|
| Fácil | 62 | 44 |
| Normal | 87 | 41 |
| Difícil | 118 | 37 |

Las cuotas salen de 20.000 carreras simuladas por prueba y nivel con las reglas del juego. Apostar siempre a cualquiera devuelve entre el 87 y el 90 %.

## Controles

Franer pidió el 29 de diciembre de 2026 que respondieran mejor en las cuatro pruebas. El juego no perdía fotogramas; lo que hacía era ignorar pulsaciones hechas un poco antes o un poco después de tiempo. Ahora:

- **Un poco antes:** A pulsada en el aire o aturdido espera hasta 12 fotogramas (0,2 segundos) y salta en cuanto puede. En las vallas y en los montículos se perdía. El cambio de relevo espera además a que pase el tropiezo.
- **Un poco después:** hay 5 fotogramas de margen para saltar una valla, un montículo o el barro, y para apartarse de una roca o entrar por una puerta. El relevo vale hasta 14 píxeles fuera de la franja azul, en lugar de 6.
- **En el aire:** arriba y abajo mueven también durante el salto.
- **Rompelosas:** cuenta el mejor punto de la aguja en los 3 últimos fotogramas, y el golpe llega a la pila en 8 fotogramas en vez de 13. Entre golpe y golpe pasa el mismo tiempo que antes.

Los márgenes para llegar tarde son solo del jugador. Los rivales no los necesitan, porque deciden por adelantado, así que las cuotas se mantienen.

## Datos técnicos

- El Pokéathlon de Sinnoh usa los mapas `FightArea_Pokeathlon_Lobby` y `FightArea_Pokeathlon_Stands`, y `Pokeathlon_ScrStart` recibe en `VAR_0x8006` cuál de las cuatro pruebas se juega. Lo vigilan `SinnohPokeathlon.lua` y `test/pokeathlon.c`.
- Código en `game/src/pokeathlon.c`, guiones en `game/data/scripts/pokeathlon.inc` y en los mapas `PokeathlonDome`, `PokeathlonDome_Lobby` y `PokeathlonDome_Stands`.
- El formato de la partida guardada no cambia. La competición del día usa `FLAG_DAILY_POKEATHLON_COMPETED`, que antes estaba libre.
- Las cuotas se ajustaron con miles de carreras simuladas. En el emulador, 392 carreras apostadas dieron las victorias esperadas con un margen normal, y el dinero cuadró en todas.

## Entrega de la v2.4

Pedida por Franer el 26 de diciembre de 2026 como una entrega conjunta. Reúne el Pokéathlon, los Pokécubos sin límite, los [menús con fondo de papel milimetrado](CHANGELOG.md#menús-con-fondo-de-papel-milimetrado), los [Pokémon de la Ruta Helada](CUARTA_GENERACION.md#ruta-helada-v24), la [obediencia por amistad](OBEDIENCIA.md) y el [huevo solo para «censurada» y «censurado»](AYUDANTES.md#huevo-del-principio).

| ROM | SHA-256 |
|---|---|
| Para jugar | `c3f7bdd98ab6d092c63feeb3d20201c1e8a144d42cd327ec662c4c0dcc547ebb` |
| Española de pruebas | `057f0b6f99ca66c4b667404f0e314a30e4a0f191a0381e5eeaef1601fd086bfd` |
| Inglesa de pruebas | `c1db66b28669c533c62f4ac37ed16724decdf0afb838bba58330d3430d8a19ef` |

Salen de `d5229a7a`. El mismo día Franer prueba un ámbar más oscuro y vivo en los menús, lo descarta y se queda con el de esta entrega. El código de `e6e44d35` vuelve a dar la misma ROM para jugar, byte a byte.

| Prueba | Resultado |
|---|---|
| Los 429 recorridos obligatorios, en la ROM española de pruebas `acfd75fb`, que solo se diferencia de la entregada en una frase del Pokéathlon | 421 pasan a la primera y los otros ocho tras corregir las pruebas |
| Los ocho corregidos, en la ROM española, y siete de ellos también en la inglesa | Pasan todos |
| Partida de la v2.3, en la ROM para jugar: continuar, caminar, guardar y volver a continuar | 3 de 3. Conserva nombre, dinero, equipo, Pokédex y sitio, y los cuatro Pokémon, con 50 o 35 de amistad, suben a 100 |
| Saltaobstáculos y Carrera Relevos de principio a fin, en la ROM para jugar: cuota, amistad y guardar después | 6 de 6 cada una |
| Intentar competir otra vez el mismo día | Avisa y no cobra |
| `PlayRomNoDebugMenus`, en la ROM para jugar | 10 de 10 |
| `validate-host.py` | 45 de 45 |

Las ocho pruebas corregidas no señalaban ningún fallo del juego:

- `BoxRenameStress` y `PokeblockFeedScene` esperaban lo que la v2.4 cambia a propósito: la opción «Fondo» de las cajas y que un Pokémon lleno no comiera más. La segunda comprueba ahora que sigue comiendo con el lustre y las cinco condiciones al máximo.
- `BattleBgMoveAnims` mantenía B al terminar la entrada del combate, que sirve para huir. Le pasa con Snover, cuya nieve alarga la entrada.
- `BirchBagFullParty`, `FrlgStepCounters`, `TrainerDoubleBallRefund`, `DexNavFogGrass` y `DomePlayerCard` dependían del azar: un Pokémon salvaje en la hierba, Daisy en medio del paso, un rival que cae por su propio ataque, la zona de niebla más espesa y el lado del cuadro del torneo.
