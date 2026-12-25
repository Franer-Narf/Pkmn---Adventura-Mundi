# Veneno y quemaduras fuera del combate (v2.2)

Pedido por Franer el 25 de diciembre de 2026: «se trata de revisar los estados de los pokemon (veneno y quemado) que tengan repercusión fuera de la batalla».

## Qué pasaba

Los dos estados duraban después del combate, pero no hacían nada hasta el siguiente. El juego seguía la regla de la 5.ª generación en adelante, en la que caminar envenenado no quita PS. Las quemaduras no quitan PS al caminar en ningún juego oficial.

## Qué hace ahora

| | Veneno, también el grave | Quemadura |
|---|---|---|
| Daño al caminar | 1 PS cada 4 pasos | 1 PS cada 8 pasos |
| Al llegar a 1 PS | Un mensaje avisa, el Pokémon se queda con 1 PS y el veneno desaparece | Lo mismo con la quemadura |

- **Aviso.** Con cada PS perdido suena el efecto del veneno y la pantalla parpadea, como en los juegos originales.
- **Nadie se debilita caminando.** Es la regla de Diamante, Perla, HeartGold y SoulSilver, y encaja con que [el juego termina en la 4.ª generación](CUARTA_GENERACION.md). En Rubí, Zafiro y Esmeralda sí se debilitaban.
- **La quemadura va a la mitad de velocidad** porque en combate también quita la mitad que el veneno.
- **Sueño, parálisis y congelación** siguen igual: duran tras el combate y no quitan PS.
- **No cuentan** los pasos en las bases secretas ni los que da el juego solo, como el hielo o las corrientes. Los Pokémon debilitados y los huevos no pierden nada.
- **La Sierpe Batalla y las demás instalaciones** siguen la misma regla, así que un envenenamiento vuelve a pesar entre salas.
- **El huevo inicial** sigue eclosionando a los 100 pasos justos: el paso del huevo se cuenta antes que el veneno.

## Diálogos

Cuatro personajes y la libreta de la escuela de Ciudad Férrica decían que el veneno solo molestaba en el siguiente combate, o no hablaban de caminar. Ahora explican la regla nueva en las dos ROM: el hombre de la tienda de Ciudad Petalia, las notas de veneno y quemadura de la escuela, el hombre del Centro Pokémon de Ciudad Carmín y el chico de la tienda de Ciudad Cerezo. El mensaje de la quemadura superada es nuevo.

## Dónde está

- `include/config/overworld.h`: `OW_POISON_DAMAGE` pasa a `GEN_4`. `OW_BURN_DAMAGE`, `OW_POISON_DAMAGE_STEPS` y `OW_BURN_DAMAGE_STEPS` son nuevos. Con `OW_POISON_DAMAGE` en `GEN_3`, los Pokémon se debilitan al caminar.
- `src/field_poison.c`: el daño y los mensajes. Se corrige además un fallo de la base: con la regla de la 4.ª, un Pokémon debilitado que conservara el veneno habría pasado de 0 PS a 65.535.
- `src/field_control_avatar.c`: el contador de pasos, que usa la variable `VAR_POISON_STEP_COUNTER` que ya existía.

El guardado no cambia.

## Comprobaciones

| Prueba | Resultado |
|---|---|
| `FieldPoisonText`, en las dos ROM: 40 pasos con un Pokémon envenenado, uno quemado y uno debilitado, los dos mensajes y tres diálogos | 22 de 22 en cada una |
| `make check TESTS="test/field_poison.c"` | 5 de 5 |
| Huevos, acompañante, Safari, concurso de bichos, bases secretas, Sierpe, Pirámide y resto del Frente, en la inglesa: 13 recorridos | Pasan todos |
| `validate-host.py`, `check.py` y `widths.py` | 44 de 44, PASS y PASS |

Falta que Franer lo pruebe en partida.
