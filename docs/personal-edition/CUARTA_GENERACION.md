# El juego termina en la 4.ª generación

> «Dejaríamos hasta la 4° generación de los pokemon que hay, los pokemon opcionales también deben poder capturarse en el juego.»
>
> «los objetos y ataques posteriores a la 4 se pueden quitar sin problema. No hay que preocuparse de partidas anteriores guardadas.»

Pedido por Franer el 24 de diciembre de 2026 como consulta previa y aprobado el mismo día: «Lo apruebo». Entra en la v1.9.

Desde la v2.2 se añaden los iniciales de Sinnoh y Gible en la [Isla Privada](ISLA_PRIVADA.md#pokémon-salvajes), y desde la v2.3, [todos los demás que no son legendarios](#los-que-faltaban-v23). La Pokédex nacional tiene 479 entradas, 475 obligatorias. El resto de este informe describe la v1.9.

## Qué cambia

| | Antes | Ahora |
|---|---|---|
| Pokédex | 430 entradas, 426 obligatorias | 415 entradas, 411 obligatorias |
| Pokémon de la 5.ª a la 9.ª | 15 evoluciones, como Sylveon o Annihilape | Ninguno |
| Megaevoluciones | 39 disponibles | Ninguna |
| Formas de Galar, Hisui y Paldea | Ocho en estado salvaje | Ninguna |
| Tipo Hada | 20 Pokémon, Sylveon y tres megas | Ninguno. Recuperan el tipo que tenían en la 4.ª |
| Ataques por nivel | Los de la 9.ª | Los de HeartGold y SoulSilver |
| Ataques y objetos de la 5.ª en adelante | Rivales, tiendas, premios y Pokémon salvajes | Ninguno, salvo los que se explican abajo |

Las 415 entradas son las 386 de Kanto, Johto y Hoenn más 29 evoluciones y crías de la 4.ª que ya estaban. No se añade ninguna especie nueva. Mew, Celebi, Jirachi y Deoxys se capturan en el juego y no hacen falta para completar la Pokédex.

Los ocho huecos que dejan las formas regionales en la hierba, el agua y las cuevas los ocupan Wingull, Magneton, Golduck, Dewgong, Sneasel, Bellsprout, Horsea y Skarmory.

## Qué da ahora la Red de Combate

La Red de Combate giraba en torno a las megapiedras. Sigue funcionando igual, con otros premios:

- El Director regala diez Partes Rojas y un objeto a elegir entre Restos, Vidasfera, Cinta, Gafas y Bufanda Elección, Banda Aguante y Cinta Experto.
- La primera revancha ganada a cada uno de los 28 líderes y miembros del Alto Mando que daban piedra da un objeto acorde con su equipo: tablas de tipo, rocas de clima, Refleluz, Toxisfera y otros. El Campeón de Kanto da una Master Ball y un Huevo Suerte.
- El vendedor cambia partes por Huevo Suerte, Rocío Bondad, PP Máximos, Caramelo Raro, Ceniza Sagrada, Restos, Periscopio, Polvo Brillo, Cinta Aguante y Muda Concha.

El Campeonato Mundial y el Domo dan PP Máximos en lugar de una Chapa Dorada. Las mentas y las plumas de las tiendas dejan sitio a los seis objetos Recios, que sirven para entrenar los puntos de esfuerzo, y a los inciensos. La floristería de Trigal vende bayas.

## Qué se queda y por qué

- **Cordón Unión, Escama Bella y Piedra Hielo.** Son objetos posteriores, pero sin ellos no se completan las evoluciones de intercambio, Milotic y Glaceon.
- **Amuletos** Captura, Exp., Oval e Iris, y los objetos propios del juego, como el cambiador de EV e IV.
- **Los siete Pokémon con disfraz** de esta edición. El Eevee con corona de flores pasa de Normal y Hada a Normal y Planta.
- **Las habilidades** no cambian. No se pidió y tocarlas alteraría casi todos los combates.
- **La potencia, la precisión y los PP** de los ataques siguen con los valores modernos que ya tenía el juego.
- **El fondo de caja «Hada»** del PC es solo un dibujo.

## Remolino

Con los ataques de HeartGold y SoulSilver, Gyarados, Kingdra y Cloyster dejan de aprender Torbellino. Solo quedaban once Pokémon capaces de cruzar los remolinos, y la Guarida Dragón los exige para conseguir la octava medalla de Johto. Ahora puede cruzarlos cualquier Pokémon del equipo que sepa usar Surf, con la séptima medalla como antes. Las demás habilidades de campo que pide la historia tienen los mismos usuarios que antes.

## Efecto en la dificultad

- Dragón, Siniestro y Lucha son más fuertes, porque desaparece el tipo que los frenaba. Se notará sobre todo con Dragonite, Salamence, Tyranitar y Machamp, propios y rivales.
- Los líderes y campeones que megaevolucionaban pierden esa mejora. Llevan Vidasfera, Restos u otro objeto fuerte, y cabe esperar revanchas algo más fáciles.
- Los rivales sin ataques escritos a mano usan los de su nivel en HeartGold y SoulSilver. Tienen menos variedad que con los ataques modernos.

## Cómo está hecho

- `include/config/species_enabled.h` apaga las megas, las formas regionales y las evoluciones de la 6.ª, la 8.ª y la 9.ª. `P_GEN_9_POKEMON` sigue encendido para que el guardado no cambie de tamaño ni de posiciones.
- `P_UPDATED_TYPES`, `B_UPDATED_MOVE_TYPES`, `P_LVL_UP_LEARNSETS` y las tablas de Metrónomo, Adaptación, Daño Secreto y Camuflaje pasan a la 4.ª o la 5.ª, según dónde está el último valor sin Hada. `include/config/test.h` conserva los valores anteriores en la ROM de pruebas del motor.
- `test/overworld/AuditGenerationCap.py` lee la ROM compilada y las fuentes. Falla si un Pokémon, un rival, una tienda, un premio o un encuentro vuelve a usar algo posterior a la 4.ª.

## Partidas guardadas

El formato v16/AMND no cambia. Franer descartó adaptar las partidas anteriores. Una partida empezada con la v1.8 se abre, pero si en el equipo o en las cajas hay un Pokémon retirado, el juego puede detenerse al enseñarlo. Lo recomendable es empezar partida nueva.

## Comprobaciones

| Prueba | Resultado |
|---|---|
| Historia de Kanto, de la partida nueva a la Liga | 58/58 tramos, 128 combates |
| Historia de Johto, de la partida nueva a la Liga | 82/82 tramos |
| Historia de Hoenn, de la partida nueva a la Liga | 84/84 tramos, 156 combates |
| `AuditPokedex.py --require-complete` | 415 entradas, 411/411 obligatorias, todas obtenibles |
| `AuditGenerationCap.py` | Nada posterior a la 4.ª fuera de lo que se conserva |
| Validación de fuentes | 44/44 |
| Pruebas en C del motor y de combate | 1 fallo de 502, que ya estaba |
| Recorridos obligatorios en mGBA | 421/423 en la ROM inglesa. Los otros dos pasan en la española, donde se repitieron además 133 sin fallos |
| ROM española | Textos, anchos e inventario sin fallos |

Kanto y Hoenn se jugaron con la compilación anterior al arreglo de los remolinos y Johto con la definitiva. La primera vuelta de Johto se detuvo en la Guarida Dragón y descubrió ese problema.

De las revanchas con premio nuevo se jugaron las de Pegaso y Antón, y las dos lo entregan. El jugador automático perdió dos veces la de Blanca y ahí se detuvo ese recorrido.

Quedan tres fallos que ya tiene la v1.8 y que este cambio no toca:

- `test/text.c`: la descripción de las pulseras de la boda mide 107 px y caben 102.
- `BirchBagFullParty` falla en la ROM inglesa y pasa en la española.
- `DexNavFogGrass` mide en la ROM inglesa una diferencia de color de 22 en la hierba con niebla al atardecer. En la española pasa.

Varios recorridos esperaban ataques modernos, megapiedras o formas regionales y se han adaptado. Otros dos eran frágiles ante el azar: `CutGrassStubble` no contaba con que un Pokémon salvaje alcanzara al jugador y `OweApproachLatency` no contaba con el Mal de Ojo de Gastly, que impide huir.

## Los que faltaban (v2.3)

Pedido por Franer el 25 de diciembre de 2026: «mete a todos los de la 4° si no son legendarios, y distribuyelos en las 3 regiones, rotom estará en la isla y saldrá de forma aleatoria cuando toques la cocina de la casa». Después precisa: «Rotom en su forma normal», «que se ubiquen en zonas con sentido según su tipo» y «La pokedex de Hoenn se mantiene con las mismas condiciones para poder viajar al otro continente, los de la gen 4 se añaden a la nacional».

Son 27 familias y 52 Pokémon. La cifra es la frecuencia con la que salen en cada zona.

| Pokémon | Tipo | Dónde sale |
|---|---|---|
| **Hoenn** | | |
| Shinx | Eléctrico | Rutas 110 y 118 y Malvalanova, 10 % |
| Buizel | Agua | Al surfear en las rutas 117, 118, 119 y 120, 30 % |
| Shellos oeste, rosa | Agua | Costa de las rutas 103 y 115, 10 % |
| Shellos este, azul | Agua | Costa de las rutas 110, 5 %, y 118, 10 % |
| Finneon | Agua | Al surfear en las rutas 105 a 109, 5 %, y 124 a 127, 30 % |
| Hippopotas | Tierra | Desierto de la ruta 111 y Torre Espejismo, 10 % |
| Skorupi | Veneno y Bicho | Desierto de la ruta 111 y Torre Espejismo, 10 % |
| Cranidos y Shieldon | Roca | Gruta Desértica, que se abre tras la Liga de Hoenn, 10 % cada uno |
| Riolu | Lucha | Cueva Granito, 10 % |
| Carnivine | Planta | Selva de las rutas 119 y 120, 10 % |
| **Johto** | | |
| Starly | Normal y Volador | Ruta 29, 20 %, y rutas 32 y 46, 10 % |
| Kricketot | Bicho | Rutas 30 y 31 y Encinar, 10 % |
| Burmy | Bicho | Rutas 36 y 37 y Encinar, 10 % |
| Combee | Bicho y Volador | Parque Nacional y ruta 35, 10 % |
| Cherubi | Planta | Rutas 38 y 39, 10 % |
| Buneary | Normal | Rutas 34 y 43, 10 % |
| Bronzor | Acero y Psíquico | Torre Hojalata, de la segunda planta a la novena, y Monte Mortero, 10 % |
| Snover y Abomasnow | Planta y Hielo | Nieve del Monte Plateado, 5 % y 4 %. Snover sale también en la Cueva Cardumen de Hoenn, en la sala helada con marea baja, y en la Cueva Glaciada de Kanto, 10 % |
| **Kanto** | | |
| Bidoof | Normal | Rutas 1, 2 y 22, 10 % |
| Pachirisu | Eléctrico | Bosque Verde y Central de energía, 10 % |
| Glameow | Normal | Rutas 5, 6 y 7, 10 % |
| Stunky | Veneno y Siniestro | Mansión Pokémon y ruta 16, 10 % |
| Drifloon | Fantasma y Volador | Rutas 8, 10 y 12 y plantas tercera y cuarta de la Torre Pokémon, 10 % |
| Spiritomb | Fantasma y Siniestro | Plantas quinta a séptima de la Torre Pokémon, 4 % |
| Croagunk | Veneno y Lucha | Rutas 13, 14 y 15, 10 % |
| Chatot | Normal y Volador | Costa de las rutas 17 y 18 y Puente Unión, 10 % |
| **Isla Privada** | | |
| Rotom | Eléctrico y Fantasma | Nevera, fregadero, cocina y armario de la casa, una de cada diez veces |

- **Evoluciones.** Las demás especies se consiguen evolucionando. Riolu evoluciona de día y con amistad, Buneary con amistad, Combee solo si es hembra y Burmy en Wormadam si es hembra y en Mothim si es macho.
- **Nadie desaparece.** Cada nuevo ocupa un hueco de un Pokémon que ya salía en otro de la misma zona.
- **Niveles.** Siguen la regla del resto del juego: cerca de la media del equipo, hasta el 15 en los que no han evolucionado.
- **Rotom.** Después del texto del mueble saltan chispas y empieza el combate. Se puede huir o capturar, y vuelve a salir siempre. Solo existe la forma normal.
- **Pokédex.** Los 52 van en la nacional, que pasa de 427 a 479 entradas, 475 obligatorias. La de Hoenn sigue en 211. Para viajar hace falta lo mismo que antes: ganar la Liga de Hoenn y capturar 106 de esas 211.

**Ruta Helada.** En la v2.3 no salta allí ningún Pokémon al caminar, y por eso Snover no está en ella. Se corrige en la [v2.4](#ruta-helada-v24).

**Dónde está**

- `src/data/wild_encounters.json`: los huecos de cada zona.
- `include/config/species_enabled.h`: las 27 familias. `ValidateGen13.py` las acepta por su nombre y rechaza cualquier otra.
- `data/maps/PrivateIsland_Chalet1F/scripts.inc`: los muebles de la cocina. `PrivateIsland_ScrScaleRotom`, en `src/private_island.c`, da a Rotom el nivel de un salvaje normal.

El guardado no cambia.

| Comprobación de la v2.3 | Resultado |
|---|---|
| Los 428 recorridos obligatorios, en la ROM española de pruebas `7d3c4732`, que solo se diferencia de la definitiva en las zonas de Snover y Abomasnow | Pasan todos |
| 21 de ellos, en la española definitiva: isla, Rotom, Pokémon a la vista, pesca, Pokédex y clima | Pasan todos |
| `ChaletRotom`, `PrivateIslandHome` y `PrivateIslandWild`, en la inglesa definitiva | 45/45, 88/88 y 33/33 |
| `ChaletRotom` y `PlayRomNoDebugMenus`, en la ROM para jugar | 45/45 y 10/10 |
| Combate con cada uno de los 52 nuevos y con Shellos y Gastrodon este | Los 54 con su dibujo, su nombre y su nivel |
| Pokémon a la vista en 12 zonas de las tres regiones, unos 100 en cada una | Salen todos los buscados, con frecuencias parecidas a las de la tabla |
| Gruta Desértica, donde se encuentran al caminar | Sale Shieldon en 3 de 14 combates. Cranidos no salió en esa muestra |
| Casillas de encuentro alcanzables en cada zona elegida | Todas tienen |
| Partida de la v2.2, en la ROM para jugar: continuar, pelear con Rotom, guardar y volver a continuar | 6/6. Conserva nombre, dinero, equipo, Pokédex y sitio |
| `AuditPokedex.py --require-complete` | 479 entradas, 475/475 obligatorias. Hoenn, 211 |
| `AuditGenerationCap.py`, `verify_arceus_exclusion.py` y `VerifyPrivateIsland.py` | PASS |
| `validate-host.py` | 45/45 |
| `check.py`, `widths.py` e `inventory.py --es --verify-rom` | PASS |

| ROM de la v2.3 | SHA-256 |
|---|---|
| Inglesa de pruebas | `a161e572ed034e1b921315f6a7d919c42984c794ce8a1ea0f188b39b8f7bc6e3` |
| Española de pruebas | `fcb2f4cb6475f4124eb6b8e7193f979f37fe0f47a0004b06090eebca42f96cb8` |
| Española para jugar | `d27dae0fd633ae4c9ab691786a9f0b7f26bfcbd64df78418bb5b90ecdabcff5f` |

## Ruta Helada (v2.4)

Pedido por Franer el 26 de diciembre de 2026: «Muy bien, y añade agún otro pokemon ya incluido, baja en esa zona la frecuencia de aparición de pokemons».

El suelo de la Ruta Helada tenía el comportamiento `MB_MOUNTAIN_TOP`, sin encuentros, y las tablas de sus cinco plantas no se usaban. Ahora tiene `MB_CAVE`. El hielo que resbala no cambia y sobre él no salen Pokémon.

| Planta | Pokémon |
|---|---|
| Primera | Swinub 30 %, Zubat 26 %, Golbat 15 %, **Snover** 10 %, **Snorunt** 10 %, **Delibird** 5 %, **Sneasel** 4 % |
| Sótanos 1 y 2 | Jynx 21 %, Swinub 20 %, Sneasel 19 %, Golbat 15 %, **Snover** 10 %, **Snorunt** 10 %, **Delibird** 5 % |
| Sótanos 3 y 4 | Sneasel 24 %, Jynx 21 %, Swinub 20 %, Golbat 10 %, **Snover** 10 %, **Snorunt** 10 %, **Delibird** 5 % |

En negrita, los añadidos. Los niveles siguen la regla general.

- **Menos frecuencia.** Solo hay un Pokémon a la vista cada vez y el siguiente tarda unos cuatro segundos, como en la Isla Privada (`IsScarceWildArea`, en `src/wild_encounter_ow.c`). La frecuencia al caminar es 3, cuando lo habitual en las cuevas es 10.

| Comprobación | Resultado |
|---|---|
| `IcePathWild.lua`, en las dos ROM | 23/23 en cada una. Al caminar, 11 combates en 403 pasos en la inglesa y 7 en 402 en la española |
| `IcePathStrength` e `ice_path_ladder`, el puzle de rocas y la bajada con los controles, en la inglesa | 49/49 y 6/6 |
| 24 recorridos más de Johto, Pokémon a la vista, DexNav, cuevas e isla, en la española | Pasan todos. `DexNavHudFrames` se ha adaptado |
| `AuditPokedex.py --require-complete` y `validate-host.py` | 479 entradas y 45/45 |

La lista completa se pasó al preparar la [v2.4](POKEATHLON.md#entrega-de-la-v24).
