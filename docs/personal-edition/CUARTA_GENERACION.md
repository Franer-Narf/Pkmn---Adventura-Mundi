# El juego termina en la 4.ª generación

> «Dejaríamos hasta la 4° generación de los pokemon que hay, los pokemon opcionales también deben poder capturarse en el juego.»
>
> «los objetos y ataques posteriores a la 4 se pueden quitar sin problema. No hay que preocuparse de partidas anteriores guardadas.»

Pedido por Franer el 24 de diciembre de 2026 como consulta previa y aprobado el mismo día: «Lo apruebo». Entra en la v1.9.

Desde la v2.2 se añaden los iniciales de Sinnoh y Gible en la [Isla Privada](ISLA_PRIVADA.md#pokémon-salvajes), y la Pokédex pasa a 427 entradas, 423 obligatorias. Este informe describe la v1.9.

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
