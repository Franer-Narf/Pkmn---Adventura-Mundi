# Continuidad entre regiones y ajustes de la partida

Franer pidió buscar fallos ocultos y problemas de continuidad o de historia, y aprobó las soluciones el 22 de diciembre de 2026. Este informe recoge qué cambia, cómo se ha probado y qué queda por mirar.

## Decisiones de Franer

- Orden de las regiones: Hoenn, Kanto y Johto. «Para pasar de Kanto a Johto se haga después de la liga, algo inspirado en como lo gestiona pokemon soul silver o heart gold». Sustituye al orden libre entre Kanto y Johto.
- Conversaciones: «indicando que es una alegría tener a una persona experimentada que les ayude con las capturas».
- Llamadas: como mucho dos no obligatorias al día, «puede ser entre 0 y 2».
- MO repetidas: «¡Ah! Perdona, no sabía que ya lo tenías.»
- Versión: 1.0.

## Qué cambia

| Punto | Resultado |
|---|---|
| Llamadas | Entre 0 y 2 por día del juego, que dura 30 minutos reales. Las llamadas de la historia no cambian. |
| Historia | Después de la Liga de Hoenn aparecen tres objetivos: atrapar 107 Pokémon de Hoenn, hablar con el Prof. Abedul y viajar a Kanto. Después de la Liga de Kanto, hablar con Oak y viajar a Johto. |
| Las 107 capturas | Abedul dice cuántas faltan. En su laboratorio también lo menciona el rival. El marinero de Portual manda a ver a Abedul. |
| Reloj | El día empieza a las 6:00 y la noche a las 22:00. Duran lo mismo que antes, 20 y 10 minutos. La fecha cambia a las 6:00. El reloj del dormitorio ya no pregunta la hora. |
| Versión | El menú principal muestra 1.0. |
| Kanto antes que Johto | Ver el apartado siguiente. |
| Textos | Unos 75 diálogos dejan de tratar como novata a la persona que ha ganado en Hoenn, o cuentan que fue ella quien deshizo el Team Rocket. |
| Día de la semana | Se ve en la ventana de guardar. |
| Máximo | La versión inglesa nombraba una ciudad equivocada. Ahora dice MOSSDEEP. La española ya era correcta. |
| MO y objetos clave repetidos | Quien los entrega dice «¡Ah! Perdona, no sabía que ya tenías…» y el nombre del objeto. |

## Kanto antes que Johto

1. Abedul recomienda a la persona al Prof. Oak.
2. Tras la Liga de Kanto, Oak la felicita, le habla del Prof. Elm y sella el Ticket Barco. Si no lo tiene, se lo da.
3. Hasta entonces, la puerta de Johto del Tránsito Mundial y la lancha de Ciudad Carmín explican qué falta.
4. El primer viaje, por la puerta o en la lancha, termina en Pueblo Primavera, junto al laboratorio de Elm. Antes, el barco podía dejar en Ciudad Olivo sin haber empezado la historia.
5. El S.S. Aqua queda como línea normal cuando la historia de Johto lo pone en marcha.

Una partida que ya había entrado en Johto conserva el acceso. Si lo hizo sin pasar por Kanto, oirá frases que dan Kanto por ganado.

## Datos técnicos

- `Adventura_GetJohtoAccess()` (`src/region_switch.c`) decide el acceso para la puerta, la lancha y la pantalla de Historia.
- La recomendación de Oak usa la marca `0xDE3`, que estaba libre. El guardado v16/AMND no cambia de tamaño ni de posiciones.
- Las llamadas se calculan con el día y el número de identificación de la partida, sin guardar nada nuevo (`src/match_call.c`).
- `RtcGetInfo` y `RtcCalcLocalTime` suman seis horas al ciclo de juego. `AdventuraTime_GetDay()` no cambia, así que los intereses, el pozo y las bayas siguen igual.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `KantoBeforeJohto.lua`, nuevo, en las dos ROM | 28/28 en cada una |
| `VirtualDayHours.lua`, nuevo, en las dos ROM | 24/24 en cada una |
| `DailyMatchCalls.lua`, nuevo, en las dos ROM | 7/7 en cada una |
| 405 recorridos obligatorios anteriores, en la ROM inglesa | 384 a la primera. Los otros 21 pasan después de adaptar la prueba |
| `PrivateGardenPlot.lua` y `PrivateIslandRoute.lua`, en la ROM inglesa | PASS |
| Regresión dirigida en la ROM española, 13 recorridos | PASS |
| Pantalla de Historia, prueba en el ordenador | 1.610 comprobaciones, 171 objetivos |
| Kanto hasta el primer combate y Hoenn hasta la Ruta 103, jugados automáticamente | PASS |
| Campaña de Johto completa, jugada automáticamente en la ROM inglesa | 85/85, 82 tramos hasta la Liga y 117 combates contra entrenadores, sin reintentos |
| `test/validate-host.py` | 41/44 al principio, y los 3 restantes pasan después de actualizarlos |
| `check.py`, `widths.py` y `ValidateTextWidth.py` | PASS |

De los 21 recorridos adaptados, unos daban por hechas la hora o la frase antiguas. Los demás dependían del azar o de un límite de tiempo: un vecino en el camino, un Pokémon salvaje o un combate muy largo. Ninguno destapó un fallo del juego. En el de Latias se comparó con la ROM anterior y la frecuencia es la misma, 11 de 80 intentos en cada una.

`MatchCallRematch`, `MrStoneMatchCallGate`, `DupKeyGiftScenes` y `CianwoodFlyGate` solo reconocen frases en inglés, así que en la ROM española no sirven de prueba.

De los tres validadores, dos tenían listas de excepciones que había que ampliar. El tercero, `SavePatch.py`, llevaba desfasado desde la montaña de Isla Privada.

## Sin comprobar

- La campaña de Johto con los textos nuevos no se ha jugado entera en la ROM española.
- Falta la opinión de una persona sobre el tono de los diálogos.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `f0167be93dd2adf7b56def384c84062f42f919fbb7af66574b9f21fc2442afa5` |
| ROM española | `da808665f7ce3831b77e1992684e5a220c7a442e06cd3866aaa0061936fbfb58` |

| Recurso | ROM inglesa | ROM española |
|---|---|---|
| ROM | 23.057.248 B | 23.170.224 B |
| EWRAM | 239.560 B | 239.560 B |
| IWRAM | 28.220 B | 28.220 B |

Las ROM no se publican en el repositorio.
