# Veneno y quemaduras fuera del combate (v2.2)

Pedido por Franer el 25 de diciembre de 2026: «se trata de revisar los estados de los pokemon (veneno y quemado) que tengan repercusión fuera de la batalla». Tras ver una primera versión en la que nadie se debilitaba al caminar, decidió: «Quemadura y veneno pueden debilitar. Fuera de combate».

## Qué pasaba

Los dos estados duraban después del combate, pero no hacían nada hasta el siguiente. El juego seguía la regla de la 5.ª generación en adelante, en la que caminar envenenado no quita PS. Las quemaduras no quitan PS al caminar en ningún juego oficial.

## Qué hace ahora

| | Veneno, también el grave | Quemadura |
|---|---|---|
| Daño al caminar | 1 PS cada 4 pasos | 1 PS cada 8 pasos |
| Al llegar a 0 PS | Se debilita y un mensaje lo dice | Lo mismo |

- **Aviso.** Con cada PS perdido suena el efecto del veneno y la pantalla parpadea, como en los juegos originales.
- **Si cae todo el equipo**, el jugador pierde el conocimiento y despierta en el último Centro Pokémon con el equipo curado, como tras una derrota. No pierde dinero: en este juego eso lo cobra el combate.
- **Es la regla de Esmeralda**, también en la amistad que pierde el Pokémon que se debilita así. La quemadura es un añadido y va a la mitad de velocidad porque en combate también quita la mitad que el veneno.
- **En combate** no cambia nada.
- **Sueño, parálisis y congelación** siguen igual: duran tras el combate y no quitan PS.
- **No cuentan** los pasos en las bases secretas ni los que da el juego solo, como el hielo o las corrientes. Los huevos no pierden nada.
- **Concurso de bichos.** Si se debilita el Pokémon con el que se entra, el concurso termina como tras perder un combate y se recupera el equipo.
- **Sierpe, Pirámide y Colina Entrenador.** Si cae todo el equipo entre combates, el reto se pierde, como en Esmeralda.
- **El huevo inicial** sigue eclosionando a los 100 pasos justos: el paso del huevo se cuenta antes que el veneno.

## Diálogos

El hombre de la tienda de Ciudad Petalia, las notas de veneno y quemadura de la escuela de Ciudad Férrica, el hombre del Centro Pokémon de Ciudad Carmín y el chico de la tienda de Ciudad Cerezo explican la regla nueva en las dos ROM.

## Dónde está

- `include/config/overworld.h`: `OW_POISON_DAMAGE` pasa a `GEN_3`. `OW_BURN_DAMAGE`, `OW_POISON_DAMAGE_STEPS` y `OW_BURN_DAMAGE_STEPS` son nuevos.
- `src/field_poison.c`: el daño, el mensaje y el final del concurso. Un Pokémon ya debilitado que conservara un estado lo pierde sin volver a debilitarse.
- `data/scripts/field_poison.inc` y `SetCB2BugContestWhiteOut`: la salida del concurso.
- `src/field_control_avatar.c`: el contador de pasos, que usa la variable `VAR_POISON_STEP_COUNTER` que ya existía.

El guardado no cambia.

## Comprobaciones

| Prueba | Resultado |
|---|---|
| `FieldPoisonText`, en las dos ROM: 40 pasos con un Pokémon envenenado, uno quemado y uno debilitado, cómo se debilita cada uno, tres diálogos y la caída del equipo entero | Pasa en las dos |
| `BugContestFieldFaint`, en las dos ROM | Pasa en las dos |
| `make check TESTS="test/field_poison.c"` | 5 de 5 |
| `validate-host.py`, `check.py` y `widths.py` | 45 de 45, PASS y PASS |
| Los 425 recorridos obligatorios, en la ROM española con los textos y los ataques de la v2.2 | [Pasan todos](REVISION_ESPANOL.md#resultado-de-los-recorridos) |

No se ha visto en el emulador la caída del equipo entero dentro de la Sierpe, la Pirámide o la Colina Entrenador. Falta que Franer lo pruebe en partida.
