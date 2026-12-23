# Atardecer y luz después de la mochila

Franer, jugando desde el inicio hasta Ciudad Petalia: «El atardecer suele desaparecer y volver a ser de día cuando carga una nueva zona».

## El fallo

El juego no tenía atardecer en su ciclo, solo día y noche. La luz de atardecer existe para la escena de la Pulsera Gemela. Abrir la mochila la encendía por error, de día o de noche, y la siguiente carga de zona la apagaba.

- La lista de la mochila movía la animación del cursor antes de crearla. Su número era entonces `INVALID_COMFY_ANIM`, una posición más allá del final de `gComfyAnims`, y ahí se escribían 32 bytes.
- El primero de esos bytes es `sSunset`, de `src/companions.c`.
- Entre los demás está el billete del combate de copa (`sCompetitionTicket`). Al abrir la mochila en un combate de copa, el billete quedaba cambiado, y `Competition_RecordResult()` no reconoce un resultado con el billete cambiado.

`BagMenu_MoveCursorCallback()` (`src/swsh_item_menu.c`) ya no escribe mientras las animaciones no existen. `CreateCursorSprite()` y `CreateScrollThumbSprite()` las crean después en la misma posición, así que la mochila se ve igual. Los demás usos de `gComfyAnims` ya comprobaban el número.

## El atardecer nuevo

| Reloj del juego | Tiempo jugado | Luz |
|---|---|---|
| 6:00–19:00 | 16 min 15 s | Día |
| 19:00–22:00 | 3 min 45 s | Atardecer |
| 22:00–6:00 | 10 min | Noche |

Es el tono que ya usaba la escena. Solo cambia la luz: durante el atardecer, los encuentros, el clima, las evoluciones y los eventos siguen siendo de día. Depende solo del reloj, así que se mantiene al cambiar de zona, abrir menús, entrar en una casa o continuar la partida. El guardado no cambia y las partidas empezadas sirven.

Es un añadido **pendiente de que Franer lo confirme**. La duración está en `ADVENTURA_SUNSET_START_SECOND` (`include/play_time.h`). Para quitarlo basta con la condición de `UpdateTimeOfDay()` (`src/overworld.c`).

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `BagKeepsLight.lua`, nuevo | 23/23 en las dos ROM. En la ROM española anterior, 17/23 |
| `SunsetLight.lua`, nuevo | 19/19 en las dos ROM |
| Recorridos de luz, clima, tiempo, mochila, isla y ayudantes, en la ROM española | 72/72, con los dos nuevos |
| Los principales de luz, clima y mochila, en la ROM inglesa | 18/18, con los dos nuevos |
| Abrir la mochila en el primer combate de la Copa de Hoenn, prueba aparte en la ROM española | Antes el billete cambiaba. Ahora no |
| Atardecer con sol intenso, lluvia, nieve y cielo despejado | Capturas revisadas en la Ruta 37 |
| `check.py` y `test/validate-host.py` | PASS y 44/44 |

La lista completa, ya de 418 recorridos, pasa entera sobre la ROM española posterior. [Informe](REVISION_ESPANOL.md)

## Sin comprobar

- No se ha jugado una copa entera usando la mochila.

## Tamaños y hashes

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `91aed5c84dffedda7e6665f074f49164ed591842c226a394ea02804aab0251ba` |
| ROM española | `7aeceb3fe424792b2bc74551592221703170bb73ce0792542e6e58f33e496149` |

| Recurso | ROM inglesa | ROM española |
|---|---|---|
| ROM | 23.137.024 B | 23.250.228 B |
| EWRAM | 239.564 B | 239.564 B |
| IWRAM | 28.220 B | 28.220 B |

Las ROM no se publican en el repositorio.
