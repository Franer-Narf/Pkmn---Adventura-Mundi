# Atardecer, amanecer, noche y luz después de la mochila

Franer, jugando desde el inicio hasta Ciudad Petalia: «El atardecer suele desaparecer y volver a ser de día cuando carga una nueva zona».

## El fallo

El juego no tenía atardecer en su ciclo, solo día y noche. La luz de atardecer existe para la escena de la Pulsera Gemela. Abrir la mochila la encendía por error, de día o de noche, y la siguiente carga de zona la apagaba.

- La lista de la mochila movía la animación del cursor antes de crearla. Su número era entonces `INVALID_COMFY_ANIM`, una posición más allá del final de `gComfyAnims`, y ahí se escribían 32 bytes.
- El primero de esos bytes es `sSunset`, de `src/companions.c`.
- Entre los demás está el billete del combate de copa (`sCompetitionTicket`). Al abrir la mochila en un combate de copa, el billete quedaba cambiado, y `Competition_RecordResult()` no reconoce un resultado con el billete cambiado.

`BagMenu_MoveCursorCallback()` (`src/swsh_item_menu.c`) ya no escribe mientras las animaciones no existen. `CreateCursorSprite()` y `CreateScrollThumbSprite()` las crean después en la misma posición, así que la mochila se ve igual. Los demás usos de `gComfyAnims` ya comprobaban el número.

## El fallo seguía en el móvil de Franer

Franer probó después la ROM entregada y vio lo mismo: la mochila encendía el atardecer y no había atardecer natural. Es justo lo que hace la ROM anterior, no la entregada:

- En la ROM entregada (`7948957d…4f71`) se jugó un día completo del juego, 70 vueltas cruzando zonas y abriendo la mochila, y otros dos días sin abrirla, quieto y andando. La luz siguió siempre al reloj.
- Lemuroid 1.17 copia cada ROM de GBA a su caché con el nombre del archivo y, si esa copia existe, no vuelve a leer el original (`getGameRomStandard()` en `StorageAccessFrameworkProvider.kt`). Cambiar la ROM por otra con el mismo nombre no tiene efecto. También puede recuperar un estado automático de la ROM anterior al abrir el juego con un toque normal.

Franer borró la caché de la aplicación, sin borrar los datos, y confirma que el atardecer ya funciona bien. Al cambiar de ROM en Lemuroid hay que repetirlo. El menú principal pone ahora la versión, `v1.5.1` (`PW_VERSION` en `src/main_menu.c`). Hay que subirla en cada entrega.

## Las luces del día

| Reloj del juego | Tiempo jugado | Luz |
|---|---|---|
| 6:00–6:48 | 1 min | Amanecer |
| 6:48–19:00 | 15 min 15 s | Día |
| 19:00–22:00 | 3 min 45 s | Atardecer |
| 22:00–6:00 | 10 min | Noche |

El atardecer y el amanecer usan el tono que ya tenía la escena. Solo cambia la luz: durante el amanecer y el atardecer, los encuentros, el clima, las evoluciones y los eventos son los del día. Depende solo del reloj, así que se mantiene al cambiar de zona, abrir menús, entrar en una casa o continuar la partida. El guardado no cambia y las partidas empezadas sirven.

Franer pide que la luz cambie «cuando se transiciona del día a la noche y viceversa». Para el amanecer pide reaprovechar la luz del atardecer durante un minuto de la mañana, que se entiende como un minuto de juego. La duración del atardecer la eligió Claude. Están en `ADVENTURA_DAWN_END_SECOND` y `ADVENTURA_SUNSET_START_SECOND` (`include/play_time.h`).

La noche es algo más clara, también a petición de Franer: `TINT_NIGHT` (`src/overworld.c`) pasa de 0,456 a 0,55 en rojo y verde, y de 0,615 a 0,72 en azul. En la misma captura de Ciudad Petalia, el brillo medio sube un 22 %.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `BagKeepsLight.lua`, nuevo | 23/23 en las dos ROM. En la ROM española anterior, 17/23 |
| `SunsetLight.lua`, nuevo | 23/23 en las dos ROM, con el amanecer |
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
