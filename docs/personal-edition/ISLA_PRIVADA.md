# Regio — Isla, casa y barco

Este informe va por entregas. El estado actual es el de la **[versión 2.5](#versión-25-desniveles-casa-de-siete-estancias-y-barco)**. Los apartados que siguen a esa entrega son el registro de las anteriores, y donde se contradicen vale el primero.

## Versión 2.5: desniveles, casa de siete estancias y barco

A04, A13, A14 y A15 del anexo. Franer revisó las láminas en tres vueltas y las aprobó el 28 de diciembre de 2026: «Sí, pásalas al juego». Están en la rama `regio-2.5`, sobre `sinnoh-2.5`. Falta que Franer las pruebe en su partida.

### Isla (A04)

- La isla queda por encima del mar. Solo se entra al agua por la playa del sur: 77 casillas de orilla, todas a su nivel. El resto es acantilado cerrado, con paredes, esquinas y laterales redibujados.
- Las alturas solo se unen por escaleras. El lago, el río, la cascada, la ruta de buceo, las cavernas, la cima y el árbol que se corta siguen como estaban.
- La isla tiene su propio tileset, `private_island`, con 193 metatiles. Ya no usa Rustboro. Los metatiles que la isla había añadido allí se quedan sin uso, para no mover los de Hoenn.

### Casa y parcela (A13 y A14)

La fachada, el muro de piedra y los árboles que la rodean se dibujan al comprar el chalet (`chalet.bin`, 36×12 casillas). La casa pasa de dos mapas a siete.

| Mapa del grupo 101 | Tamaño | Contenido |
|---|---|---|
| `PrivateIsland_Chalet1F` (1) | 21×13 | Cocina con paredes y puerta abierta, comedor, salón con chimenea, tele y PC, salida a la parcela |
| `PrivateIsland_Corridor` (7) | 21×8 | Pasillo de la planta alta, sin carteles en las puertas |
| `PrivateIsland_Chalet2F` (2) | 22×11 | Dormitorio principal con baño, tocador, escritorio y la consola de estadísticas |
| `PrivateIsland_BoysRoom` (8), `PrivateIsland_GirlsRoom` (9) | 13×10 | Habitaciones de los niños y de las niñas |
| `PrivateIsland_GuestRoom` (10) | 13×10 | Habitación de invitados |
| `PrivateIsland_Bathroom` (11) | 11×9 | Baño común |

- Los muebles responden en los dos idiomas. Las cinco piezas de la cocina siguen pudiendo despertar a Rotom.
- La casa vista desde la parcela mide 13 casillas de ancho, como la fachada. El muro y los bancales no cambian.
- Los sitios de los ayudantes se han movido a casillas libres de la casa nueva.

### Oratorio

Franer pide, el 29 de diciembre de 2026, «un pequeño oratorio en la parcela, al lado contrario del pozo, a la izquierda», con la imagen de la Virgen del Carmelo con el Niño en brazos. Está en el juego. A Franer le gustó y pidió cambiar las ropas. Falta que revise ese cambio.

- **Sitio:** casillas (5..7, 3..6) de `PrivateIsland_Garden`, encima del primer bancal y delante del muro. Es sólido por todos lados. Una mata de flores cambia de sitio.
- **Imagen:** manto azul con estrellas y ribete de oro, túnica celeste, velo blanco y corona, con el Niño en brazos y el escapulario marrón en la mano, en una hornacina granate con dos velas y dos macetas. La primera versión llevaba hábito marrón, y Franer pidió «sus ropas gloriosas azules». De noche, las velas, los rostros, el velo y los adornos de oro se ven iluminados, y las ropas siguen siendo azules.
- **Texto:** responde al mirarlo desde cualquiera de las tres casillas de delante, en español y en inglés.
- **Gráficos:** 12 metatiles nuevos al final de `private_garden`, que pasa a 103. El tileset tiene ahora sus propias paletas: son las de Rustboro, salvo la 7, que es la de la imagen.
- **Guardado:** no cambia el formato. Una partida guardada donde ahora está el oratorio continúa delante de la puerta de la casa.

| Comprobación | Resultado |
|---|---|
| `PrivateGardenPlot.lua`, con el oratorio, de día y de noche, en la inglesa y en la española de juego | 41/41 en cada una |
| `PrivateGardenWell.lua` | 29/29 en la inglesa y 36/36 en la española de juego |
| `PrivateIslandHome.lua` | 151/151 en la española de juego. En la inglesa, solo el caso de continuar: 24/24 |
| `PrivateIslandBoat.lua`, en la española de juego, y `PrivateGardenCrops.lua`, en la inglesa | 67/67 y 49/49 |
| Cuatro partidas creadas con una versión anterior, tres donde ahora está el oratorio y una delante, abiertas antes de cambiar las ropas | Las tres pasan a la puerta y la otra sigue en su sitio |
| `validate-host.py`, `inventory.py --verify-rom` en las dos ROM y `verify_arceus_exclusion.py` | PASS, 46/46 en el primero |

| ROM con el oratorio, sobre `0e243dee` | SHA-256 |
|---|---|
| Inglesa | `d98b42dca0010c6ebcc4764ccf90af8045ccf0b3d47a083c9fbf635583073d53` |
| Española | `08e026751cc7c2d9b54bafda4abeca1ccb34cf9fa381d996d44e99b646c435ff` |

### Barco, mar y Vuelo (A15)

- **Barco:** es blanco y está en el embarcadero. Al hablarle desde la rampa abre directamente la lista de puertos. El marinero y el transbordador ya no están. En Ciudad Calagua se sigue embarcando como antes.
- **Puertos:** Calagua siempre. Portual, si se ha visitado. Carmín y Olivo, si se han visitado y está abierto el viaje internacional, con el acceso a Johto en el caso de Olivo. Viajar es gratis. El puerto de Sinnoh se añadirá cuando su mapa exista. Regio no abre Sinnoh por su cuenta.
- **Mar abierto:** hay tres salidas entre boyas, al sur, al oeste y al este. Al cruzarlas surfeando se pregunta si se quiere salir de Regio. Con «Sí» sale la misma lista. Con «No» o B el jugador se queda en su casilla, dentro del agua, y no se vuelve a preguntar hasta que se aleja de las boyas y vuelve. Más allá, el mar profundo está cerrado.
- **Llegada:** se llega a pie, con la música y la región del puerto y con el acompañante fuera.
- **Vuelo:** Regio aparece en el mapa de Hoenn, al noreste de Calagua, después de la primera visita. Antes, su casilla es mar. Se aterriza en (48,34), delante de la casa.

### Partidas anteriores

El formato de guardado no cambia. La marca `0xDEC`, que estaba libre, recuerda la primera visita. Al continuar una partida guardada en la isla o en la casa se usa el terreno nuevo. Si la casilla ahora es un muro, o ha cambiado entre agua y tierra, el jugador pasa a la casilla libre más cercana, y si estaba en la parcela de la fachada, delante de la puerta (`PrivateIsland_TryUpdateSavedMap`, en `src/private_island.c`).

### Pruebas

En mGBA, con partidas preparadas por las propias pruebas:

| Comprobación | Resultado |
|---|---|
| `PrivateIslandBoat.lua`, nuevo y obligatorio, en las dos ROM: los cuatro puertos, las tres salidas al mar, guardar entre las boyas y el Vuelo | 67/67 en cada una |
| `PrivateIslandHome.lua`, en las dos ROM: todas las puertas, 39 textos de muebles, pesca, continuar y fachadas de día y de noche | 148/148 en cada una |
| `PrivateIslandRoute.lua` y `PrivateIslandJirachi.lua`, en las dos ROM | 39/39 y 23/23 en cada una |
| `PrivateChaletStats.lua`, `PrivateChaletServices.lua` y `PrivateGardenPlot.lua`, en las dos ROM | 43/43, 36/36 y 35/35 en cada una |
| `PrivateGardenWell.lua` | 29/29 en la inglesa y 36/36 en la española. El número depende de los días con baya |
| `PrivateIslandWild.lua`, `PrivateGardenCrops.lua` y `ChaletRotom.lua`, en la inglesa | 37/37, 49/49 y 51/51 |
| `Companions.lua`, en la inglesa: pulsera, huevo, boda, nadie y rival propio | 108/108 y 108/108, 28/28, 155/155 y 155/155, 10/10 y 132/132 |
| 17 partidas creadas con la versión anterior en la isla, la casa, la parcela y el mar, abiertas en la nueva | Las 17 continúan en su sitio o en una casilla segura, y se puede andar y guardar. La que estaba junto a la salida al mar recibe la pregunta al avanzar |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py` y `VerifyFlyDestinations.py`, adaptados a la isla nueva, y `validate-host.py` | PASS, 45/45 |
| `check.py`, `widths.py`, `inventory.py --verify-rom` en las dos ROM, `verify_arceus_exclusion.py` y `check_ids.py` | PASS |

Sin comprobar: consola, partida real de Franer y los recorridos manuales antiguos del chalet, la parcela y la isla, que necesitan partidas que no están en el repositorio.

| ROM, con los mapas de Sinnoh de `014bc463` | SHA-256 |
|---|---|
| Inglesa | `10992a8a37980d612df6357146032cfd833794f6c244880ae72c2e25161cef26` |
| Española | `25b993b5514e4b1bd4c2078ff3ceb04851016e17af2c52e055f8877c5bf99eb1` |

---

# Registro de las entregas anteriores

## Decisiones de Franer

- Autorización: «Primero, vamos a solucionar los fallos, mejorar la casa y permitir la pesca.»
- Planos de la casa y de la isla aprobados: «Está todo genial, lo único que ahora cambiaría, sería la parcela».
- Montaña corregida y parcela: elige «Las dos».

## Fallos corregidos

| Fallo | Arreglo |
|---|---|
| Se podía andar sobre los 14 arbustos del seto, detrás de la casa | Son sólidos |
| Se podía entrar en tres bordes de roca | Son sólidos |
| La hierba alta frenaba como un muro | Se puede cruzar en las 65 casillas unidas al terreno accesible. Desde la v2.2 hay [Pokémon salvajes](#pokémon-salvajes) en ella |
| Tres jardineras de la fachada tenían piezas de otro color | Usan las piezas correctas |
| El armario solo respondía en su mitad izquierda | Responde en las dos |

Una partida guardada en la isla conserva una copia del terreno cercano. Al continuar se usa ahora el terreno de la ROM, igual que en la casa y la parcela, para que los arreglos se apliquen también a esas partidas.

## Pesca

Se pesca en el mar, el lago y el río. Al surfear hay [otros Pokémon](#pokémon-salvajes) desde la v2.2.

| Caña | Pokémon |
|---|---|
| Vieja | Magikarp, Tentacool |
| Buena | Magikarp, Tentacool, Wailmer |
| Súper | Wailmer, Horsea, Staryu, Sharpedo |

## Casa

- Responden la nevera, el fregadero, la cocina, la alacena, los cuadros, las estanterías, la mesa, el sofá, la tele, el escritorio y la cómoda. La tele emite sus programas habituales.
- La cama se puede usar desde cualquier lado.
- La puerta principal se abre y se cierra al pasar.
- De noche se encienden las ventanas de las dos fachadas.

## Casa ampliada

Las dos plantas pasan de 13×10 a 17×11 casillas y conservan el estilo europeo y los muebles anteriores.

| Planta | Zonas |
|---|---|
| Baja | Cocina con suelo de baldosa, comedor para cuatro, salón con chimenea, sofá y tele, rincón del PC, puerta a la parcela |
| Alta | Dormitorio y estudio separados por un tabique, con la consola de estadísticas en el estudio |

- Una escalera de dos casillas de ancho une las plantas.
- El fuego de la chimenea se mueve y tiene su propio texto en los dos idiomas.
- Las piezas nuevas se añaden al final del tileset `private_chalet`: 31 metatiles y 85 gráficos. Las anteriores no cambian.
- Si una partida se guardó en un punto que ahora ocupa un muro o un mueble, al continuar empieza en la entrada de esa planta (`MoveOutOfPrivateIslandWall`, en `src/overworld.c`).

| Comprobación | Resultado |
|---|---|
| `PrivateIslandHome.lua`, en las dos ROM | 78/78 en cada una |
| `PrivateGardenWell.lua` y `PrivateIslandJirachi.lua` | 42/42 y 23/23 |
| `AdventuraStarterEggSteps.lua` y `AdventuraEggHatch.lua` | 12/12 y 14/14 |
| `DaycareFullPartyEgg.lua` y `DaycareFullWithdraw.lua` | 29/29 y 54/54 |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py`, `check.py`, `widths.py` y `verify_arceus_exclusion.py` | PASS |

Tres de esos recorridos usaban el PC en su sitio anterior y se han adaptado. Los manuales del chalet y la parcela no se han repetido.

| ROM con la casa ampliada | SHA-256 |
|---|---|
| Inglesa | `ba9946cce765c418687540faf8c8816236f1c11852a9f2710314bebbbc4ef107` |
| Española | `775e2833bea216ae01bfd96395916ad7cec5848656ab55be3e729c9a1e329d72` |

## Baño

Franer pide «un baño en la planta matrimonial». Ocupa cinco columnas nuevas a la izquierda del dormitorio, que conserva su tamaño: la planta alta pasa de 17×11 a 22×11 y todo lo demás se desplaza cinco casillas a la derecha.

- Tiene bañera, lavabo doble con espejo, inodoro, toallas, alfombrilla y cesto de la ropa, dibujados para esta casa con los colores del dormitorio.
- El lavabo, el inodoro y la bañera responden en los dos idiomas.
- El tileset `private_chalet` queda en 139 de 512 metatiles y 365 de 512 gráficos.

| Comprobación | Resultado |
|---|---|
| `PrivateIslandHome.lua`, en las dos ROM | 85/85 en cada una |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py`, `check.py`, `widths.py`, `inventory.py --verify-rom` y `verify_arceus_exclusion.py` | PASS |

| ROM con el baño | SHA-256 |
|---|---|
| Inglesa | `edc6610e8924c8329d45226015651046b88f321d3be13ef1b7eeabe4bbfb7b70` |
| Española | `3f5e36adddd1adf5feab74e8a53ab6fa7fde1174e2e4b947a33b139f6bf8ec89` |

## Montaña, buceo y cavernas

La ruta sigue las ideas de Franer:

1. El lago que hay encima de la cascada tiene una zona de agua oscura en la que se bucea.
2. El fondo lleva a otro claro, que sale a una orilla interior con una cueva.
3. La cueva da a unas cavernas. Una escalera sube a la cima, donde espera Jirachi con sus condiciones de siempre.
4. Un salto de terreno baja a la salida de la pradera. Desde la cueva de la pradera no se puede subir.
5. En el seto de la pradera, un arbusto es ahora un árbol que se corta para entrar o salir. Una vez cortado, no vuelve a crecer.

Si nadie del equipo puede usar Corte, el árbol se abre desde el lado de la cueva. Sin eso, una partida que baje el salto quedaría atrapada. Desde la v2.2 hay [Pokémon salvajes](#pokémon-salvajes) en las cavernas.

Los bordes de la montaña están rehechos con las piezas del juego original: paredes de dos casillas de alto, esquinas interiores y filas traseras en cada altura. Se aplican también a las rocas pequeñas de la isla.

- Mapas nuevos: `PrivateIsland_Underwater` (24×18) y `PrivateIsland_Caverns` (28×20), en los números 4 y 5 del grupo 101.
- Rustboro gana ocho metatiles, que solo usa la isla: agua profunda, puerta de la cueva y escalera de la cima. Queda en 508 de 512.
- La montaña no ocupa ninguna casilla por la que antes se pudiera andar.
- El árbol usa el último bit de la tabla de obstáculos. `ResyncClearedObstacleTable` conserva los árboles y rocas que ya se habían quitado en las partidas anteriores.

| Comprobación | Resultado |
|---|---|
| `PrivateIslandRoute.lua`, en las dos ROM | 39/39 en cada una |
| `PrivateIslandHome.lua` y `PrivateIslandJirachi.lua`, en las dos ROM | 85/85 y 23/23 en cada una |
| `PrivateGardenWell.lua` | 42/42 en la inglesa y 35/35 en la española |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py`, `ValidateMapEvents.py`, `ValidateReachability.py`, `ValidateScripts.py` y `ValidateLandings.py` | PASS |
| `check.py`, `widths.py`, `inventory.py --verify-rom` y `verify_arceus_exclusion.py` | PASS |

| ROM con la ruta | SHA-256 |
|---|---|
| Inglesa | `9e158bbffce46900d7836687a13eb871ce3b7f8cae61ff460a5eb4d4c4f4bee0` |
| Española | `44fe9a22db5a85efead2e4f4960effbeb02c3118014c7fd8f715fdc7f5911002` |

La cima es también el lugar de la petición de matrimonio, y `PrivateIsland_Wedding` es la iglesia de la [boda](AYUDANTES.md#boda-con-cualquier-ayudante). Solo se llega a ella con la escena.

## Parcela ampliada

Franer pide una parcela «más amplia», «vallada con piedra y algún árbol dentro», y que siga rodeada de árboles. Pasa de 20×16 a 30×24 casillas.

- El muro rodea la parcela y llega a los dos lados de la casa. Usa los colores de la fachada y no se ilumina de noche.
- Dentro hay cuatro árboles, más flores y 288 casillas por las que andar, frente a las 118 de antes.
- Los cuatro bancales tienen el mismo tamaño y conservan sus plantas en el mismo orden. Se puede andar alrededor de cada uno.
- El equipo pasea por una pradera de 64 casillas, frente a las 24 de antes.
- El pozo responde desde sus cuatro lados.
- Una partida guardada donde ahora hay un árbol o un bancal continúa junto a la puerta.

Respecto al plano hay tres ajustes. Un árbol está una casilla más a la derecha, para dejar libre el paso junto a un bancal. El muro se une a la casa y a sus pilares sin huecos. La franja de roca del borde sur es ahora bosque, porque terminaba de golpe a los lados.

La parcela tiene su propio tileset, `private_garden`, con 66 metatiles y las paletas de Rustboro, que estaba en 508 de 512. Las piezas anteriores de la parcela siguen en Rustboro sin uso, para no mover las de la isla.

| Comprobación | Resultado |
|---|---|
| `PrivateGardenPlot.lua`, en las dos ROM | 35/35 en cada una |
| `PrivateIslandHome.lua` y `PrivateIslandRoute.lua`, en las dos ROM | 85/85 y 39/39 en cada una |
| `PrivateGardenWell.lua` | 42/42 en la inglesa y 35/35 en la española |
| `PrivateIslandJirachi.lua`, en la ROM inglesa | 23/23 |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py` y los validadores de mapas | PASS |
| `check.py`, `widths.py`, `inventory.py --verify-rom` y `verify_arceus_exclusion.py` | PASS |

Los recorridos manuales de la parcela siguen con las coordenadas anteriores y no se han repetido.

| ROM con la parcela | SHA-256 |
|---|---|
| Inglesa | `5a0ca86e3c764b75d787417b0ac54a7a66e6c54449b07f07b73ce2f8715afddc` |
| Española | `911768b6a03185d3702766f9451768e2898d73ff22c94e3839ce668127366e3b` |

## Mejoras tras la ROM de prueba

Franer pide el 24 de diciembre de 2026: «Hay pequeñas montañas en la isla que no están bien definidas, lo mismo ocurre con ciertas rocas que no son de la zona en la que están y la cascada tiene en su base una animación con arena». Y en la casa, «revisar cuadros, macetas y estanterías» y «ayudar a entender un poco el ordenador del cuarto que permite mejorar los IV y EV».

**Isla**

- Los montículos se redibujan con la pared de una casilla de los mapas originales. El de dos alturas tiene la terraza superior completa.
- El montículo que se montaba sobre el acantilado, al oeste de la cascada, es ahora bosque.
- Los acantilados acaban en esquina o llegan a la costa. Se corrigen también dos piezas sueltas.
- Las rocas con fondo de montaña que estaban sobre la hierba usan el fondo de hierba.
- La cascada cae sobre agua normal y sus paredes laterales están cerradas.
- Ninguna casilla por la que se podía andar se cierra. Se abren 15, al pie de tres montículos y de un acantilado.

**Casa**

- Los cuadros cuelgan a media pared, por encima del zócalo.
- Las macetas están en el suelo: junto a la puerta y la chimenea en la planta baja, y en las esquinas del dormitorio y del estudio.
- Las estanterías son de madera, de dos casillas de alto, con tres baldas y base. En la planta baja, una va contra la pared y otra separa el rincón del PC del comedor. En la alta hay una en el dormitorio y otra en el estudio.
- El tileset `private_chalet` queda en 156 de 512 metatiles y 415 de 512 gráficos.

**Ordenador del estudio**

Abre un menú con cinco opciones: «Ajustar un Pokémon», «¿Qué son los IV?», «¿Qué son los EV?», «¿Cómo funciona?» y «Salir». La ventana de ajuste enseña los controles con palabras, en lugar de las abreviaturas de antes. El ajuste funciona igual y sigue siendo gratis.

| Comprobación, en las dos ROM | Resultado |
|---|---|
| `PrivateIslandHome.lua`, `PrivateIslandRoute.lua` y `PrivateIslandJirachi.lua` | 88/88, 39/39 y 23/23 |
| `PrivateChaletStats.lua` y `PrivateChaletServices.lua` | 43/43 y 36/36 |
| `PrivateGardenPlot.lua`, `PrivateGardenCrops.lua` y `PrivateGardenWell.lua` | 35/35, 49/49 y sin fallos (36 en la inglesa y 40 en la española) |
| `Companions.lua`: boda con cada protagonista y pulsera | 32/32, 32/32 y 216/216 |
| `VerifyPrivateIsland.py`, `VerifyPrivateGarden.py` y los validadores de mapas y textos | PASS |
| `check.py`, `widths.py`, `inventory.py --verify-rom` y `verify_arceus_exclusion.py` | PASS |

| ROM con estas mejoras | SHA-256 |
|---|---|
| Inglesa | `1f86ad3b9d3a6a4bb65af7776286d4188fac3bb24630a38368563af275a9f4b9` |
| Española | `62f17b90752a3b8bd53834d84f4b2e7ab15a1bc6a65b483b3a4e47d42088131b` |

Los hashes incluyen la boda y el menú del banco (`5b89269e`), pero no el cambio de surf y buceo (`c35edf63`), que llegó después. Con todo unido se repitieron las compilaciones, `PrivateIslandHome.lua`, `PrivateIslandRoute.lua` y `PrivateChaletStats.lua`.

## Pokémon salvajes

Desde la 2.5 rigen [la rotación y el buceo de Regio](sinnoh/isla.md). Hay un solo Pokémon visible y se esperan 480 fotogramas de campo, unos ocho segundos, entre apariciones. Cambiar de mapa no borra el tiempo pendiente. La pesca y los eventos singulares siguen sus propias reglas. Los niveles se rigen por [el escalado de la 2.5](AJUSTES_2_5.md), con un margen de hasta ±30.

### Registro de la v2.2

Pedido por Franer el 25 de diciembre de 2026 para la v2.2: «vamos a añadir que aparezcan pokemons en la isla privada, estos pokemons van a ser beldum y pokemon dragon (según «censurada» que sean dragones XD) y me gustaría también los iniciales de todos los continentes». Después añade: «Se puede bajar el ratio de encuentros en la isla para no sobrecargar la isla».

| Zona | Pokémon |
|---|---|
| Hierba alta | Bulbasaur, Charmander, Squirtle, Chikorita, Cyndaquil, Totodile, Treecko, Torchic, Mudkip, Turtwig, Chimchar y Piplup, todos con la misma probabilidad |
| Cavernas | Beldum 30 %, Bagon 20 %, Gible, Vibrava y Altaria 10 % cada uno, Metang y Shelgon 5 %, Gabite y Flygon 4 %, Salamence y Garchomp 1 % |
| Al surfear | Dratini 60 %, Dragonair 30 %, Kingdra 9 %, Dragonite 1 % |

- **Niveles.** Siguen la regla del resto del juego: se acercan a la media del equipo, hasta el 15 en los que no han evolucionado, el 35 en las evoluciones intermedias y el 75 en las finales.
- **Pocos encuentros.** Solo hay un Pokémon a la vista cada vez, y el siguiente tarda unos cuatro segundos. En el resto del juego puede haber hasta cuatro.
- **Sin legendarios.** Latios, Latias y Rayquaza no salen aquí. Jirachi sigue en la cima con sus condiciones de siempre.
- **La pesca no cambia** y bajo el agua no hay Pokémon.

**Iniciales de Sinnoh y Gible.** Turtwig, Chimchar, Piplup y Gible estaban apagados en el juego. Franer elige añadirlos con sus evoluciones. Solo se encuentran en la isla, y la Pokédex pasa de 415 a 427 entradas, 423 obligatorias. Completarla exige por tanto comprar la isla. Desde la v2.3 son 479.

**Rotom.** Desde la v2.3 aparece una de cada diez veces al tocar la nevera, el fregadero, la cocina o el armario de la casa. [Informe](CUARTA_GENERACION.md#los-que-faltaban-v23)

**Dónde está**

- `src/data/wild_encounters.json`: las tablas de la isla y de las cavernas.
- `include/config/species_enabled.h`: las cuatro familias. `ValidateGen13.py` las acepta por su nombre y rechaza cualquier otra.
- `PrivateIsland_IsWildArea`, en `src/private_island.c`: las zonas con el límite de un Pokémon, que aplica `src/wild_encounter_ow.c`.
- `ChooseWildMonIndex_Land`, en `src/wild_encounter.c`: el reparto igual entre los doce iniciales.

El guardado no cambia.

| Comprobación | Resultado |
|---|---|
| `PrivateIslandWild.lua`, en las dos ROM: 30 apariciones en cada zona, un combate en cada una, huir y seguir andando | 33/33 en cada una |
| `PrivateIslandHome.lua`, `PrivateIslandRoute.lua` y `PrivateIslandJirachi.lua`, en las dos ROM | 88/88, 39/39 y 23/23 |
| `Companions.lua` y `OweEggOnlyParty.lua`, en las dos ROM | 734/734 y 11/11 |
| `OweStressFuzz`, `OweApproachLatency`, `OweContactCoordEvent`, `OweSurfLedgeFuzz`, `BagRepelFlow`, `DexNavHudFrames`, `SummaryDexNumberNoDex`, `HofDexNumbers`, `PokedexAreaAfterBattle`, `SpecialDexFormsNav` y `FishingAcrossRegions`, en la inglesa | Pasan los once |
| `VerifyPrivateIsland.py`, `AuditWaterEncounters.py --check` y `verify_arceus_exclusion.py` | PASS |
| `AuditPokedex.py --require-complete` | 427 entradas, 423/423 obligatorias |
| `AuditGenerationCap.py` | 484 IDs, nada posterior a la 4.ª |
| `validate-host.py` | 45/45 |
| `check.py`, `widths.py` e `inventory.py --es --verify-rom` | PASS |
| `make check` con `species.c`, `pokemon.c`, `wild_encounter_ow.c` y `text.c` | 7/7, 32/32, 2/2 y 39/40. El fallo es el de las pulseras de la boda, que ya estaba |

Los recorridos manuales `AdventuraWildScaling`, en sus casos `grass`, `cave` y `surf`, y `CollectionEncounters` fallan igual con este cambio y sin él. Los casos `owe`, `swarm` y `dexnav` pasan.

La ROM inglesa crece 180.161 B, casi todo por los dibujos y gritos de las 12 especies. La memoria RAM no cambia.

| ROM con los Pokémon salvajes | SHA-256 |
|---|---|
| Inglesa | `0b9f06ae5ae7d20d81884a09d54398c3e0c92d418a4cc278d20a3b89451d7579` |
| Española | `3105dc6da9d1ede7a86aceef4d1a882611f53e08511e5f8ba6d78a1c95332315` |

## Pozo de la parcela

Franer propone que el pozo dé, al azar, bayas raras que hayan caído en él. Cada día del juego hay un 50 % de probabilidad de que haya una, y solo se puede sacar una al día. El resto de los días solo hay agua.

Puede salir cualquiera de estas 14, con la misma probabilidad: Lichi, Gonlan, Aslac, Yapati, Aricoc, Zonlan, Arabol, Enigma, Lagro, Chiri, Jaboca, Magua, Biglia y Maranga.

La baya depende del día y de una semilla guardada en la partida, así que recargar no la cambia. Si la mochila está llena, la baya sigue en el pozo hasta que acabe el día. El último día aprovechado se guarda en la variable `0x40BB`, que estaba libre; el tamaño del guardado no cambia.

`PrivateGardenWell.lua` es obligatorio y pasa en las dos ROM: 42/42 en la inglesa y 35/35 en la española. El número de comprobaciones varía con los días en que sale baya.

| ROM con el pozo | SHA-256 |
|---|---|
| Inglesa | `93f17c7d93264d2e3692514d93cd79681c0c9f6380d22ef1abeee06638981bd1` |
| Española | `cb3ab4f3e9c8364dc3b05fc492ddf885a54522ba86f0837f92041e66013909f2` |

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `PrivateIslandHome.lua`, en las dos ROM | 58/58 en cada una |
| `PrivateIslandJirachi.lua` | 23/23 |
| `FishingAcrossRegions.lua` | 176/176 |
| `VerifyPrivateIsland.py` y `VerifyPrivateGarden.py` | PASS |
| `test/validate-host.py` | 44/44 |
| `check.py`, `widths.py` e `inventory.py --verify-rom` | PASS, 0 infracciones |
| `verify_arceus_exclusion.py`, en la ROM inglesa | PASS |

`PrivateIslandHome.lua` es nuevo y obligatorio. Recorre los arreglos, pesca con las tres cañas, cruza la puerta en los dos sentidos, usa cada mueble, guarda y continúa en la isla y captura las fachadas de día y de noche. Los recorridos manuales del chalet y la parcela necesitan partidas que no están en el repositorio y no se han repetido.

`VerifyPrivateGarden.py` tomaba como referencia una etiqueta que no está en el repositorio remoto. Usa ahora el commit equivalente, `261bb6cf`.

Los hashes y tamaños incluyen el arreglo de obediencia de la 10.8 (`1d6f1d2f`), pero no su cambio posterior de textos de medallas (`a4fd6176`). Con las dos cosas unidas se repitieron la compilación inglesa, `PrivateIslandHome.lua` y `check.py`.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `36639d58b6b1ee51b67f41066000a96769ac74d1282ca9dca0913955ba532fab` |
| ELF inglés | `d6ae6ee459659aa7b52b4fd86e1043d25bc989546621b4afadf9f5cb311a3119` |
| Mapa inglés | `fa814ebef75f58843c3ed7399e2ea80615a4a0d09399e1629fd522a9add28660` |
| ROM española | `4fc6d0c207e13e058a71046ee6393c9a6de2ffaa0b08972df53cfe54dae658cb` |
| ELF español | `8d534ab782b969270ab055ad9f87c0d0bf4fb8a458943e142675b96d3d448b85` |
| Mapa español | `3cefcfcd69a1ebfb514363fe32df083d790e7a5dccbc3b10e219245d2931d478` |

## Tamaño

| Recurso | ROM inglesa | ROM española |
|---|---|---|
| ROM | 23.040.744 B (+1.774 B) | 23.153.700 B (+1.809 B) |
| EWRAM | 239.556 B | 239.556 B |
| IWRAM | 28.216 B | 28.216 B |

El guardado no cambia. Las ROM no se publican en el repositorio.

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 test/overworld/NativeRunner.py run test/overworld/lua/PrivateIslandHome.lua adventuramundi.gba
```
