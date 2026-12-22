# Nivel de los entrenadores

Franer aprobó esta regla el 22 de diciembre de 2026. Sustituye al sorteo por Pokémon entre el 85 % y el 115 % del más fuerte del equipo. Con aquel sorteo, los niveles altos y bajos de un equipo grande se compensaban y casi todos los entrenadores resultaban iguales.

## Decisiones de Franer

- Referencia: «me has convencido con la media de los 3, con el límite del 85% (para mantener la idea anterior de momentos de superioridad) del más fuerte».
- Líderes: «Los líderes irán con su campeón de 110-120%».
- Entrenadores normales: un sorteo por entrenador del 85–115 %, para tener «momentos en los que te sientas superior y otros que te sientas con dificultad».

## La regla

| Quién | Equipo | Pokémon estrella |
|---|---|---|
| Entrenadores normales | Un sorteo del 85–115 % de la referencia para todo el equipo | No tienen |
| Líderes, Alto Mando y Campeones | Un sorteo del 95–105 % para todo el equipo | Del 110–120 %, con sorteo propio |

- **Referencia.** Es la media de los tres Pokémon de mayor nivel del equipo, o de los que haya, redondeada al nivel más cercano. Nunca baja del 85 % del más fuerte. Cuentan los debilitados. No cuentan los huevos ni el PC.
- **Variación.** Cada Pokémon se separa como máximo dos niveles del sorteo de su entrenador, sin salirse del intervalo.
- **Pokémon estrella.** Es el de mayor nivel en el equipo original, y el último si hay empate. En todos los líderes, Alto Mando y Campeones coincide con el último del equipo.
- **Redondeo.** El límite inferior se redondea hacia arriba y el superior hacia abajo. El nivel máximo es 100.

| Equipo del jugador | Referencia | Entrenador normal | Líder | Estrella |
|---|---|---|---|---|
| 5 | 5 | 5 | 5 | 6 |
| 20, 20, 20 | 20 | 17–23 | 19–21 | 22–24 |
| 80, 78, 76, 60, 55, 50 | 78 | 67–89 | 75–81 | 86–93 |
| 80 y cinco de nivel 5 | 68 | 58–78 | 65–71 | 75–81 |
| 100, 100, 100 | 100 | 85–100 | 95–100 | 100 |

## A quién se aplica

- **Con Pokémon estrella:** las clases de Líder, Alto Mando y Campeón de las tres regiones, también en sus revanchas y en la Simulación de Líderes.
- **Como entrenadores normales:** rivales, ayudantes, Máximo, Rojo y los jefes de los equipos Magma, Aqua y Rocket.
- **Copas y Mundial:** no tienen escalado propio. Usan el común, así que heredan la regla. Sus rivales son sobre todo líderes, Alto Mando y Campeones, que llevan su Pokémon estrella.
- **Battle Net y Frente Batalla:** las salas abiertas usan la regla de los entrenadores normales.
- **Sin cambios:** los Pokémon salvajes y los formatos de nivel fijo, como nivel 50 y Little Cup.

## Datos técnicos

- Los intervalos y el resto de los valores están al principio de `src/trainer_scaling.c`.
- `IsBossTrainer()` reconoce a los líderes por su clase de entrenador. Descarta las instalaciones, que usan otra numeración.
- El nivel se fija al empezar el combate y no cambia mientras dura. No se guarda nada nuevo.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `test/battle/trainer_scaling.c` | 8/8. Cubre los tres intervalos en los niveles 1 a 100, la referencia, el sorteo común y la elección de la estrella |
| `make check TESTS="Trainer"` | 56/56 |
| `AdventuraTrainerScaling.lua`, en las dos ROM | 87/87 en cada una. Combates reales contra una ruta, un rival, dos entrenadores a la vez, líderes, Alto Mando, Campeón, una revancha, la Simulación de Líderes, la Copa de Hoenn, Battle Net y la Torre Batalla |
| `AdventuraExperience.lua`, `BattleNetProcedural.lua`, `LeaderRematchRegions.lua` y `TrainerDoubleBallRefund.lua`, en las dos ROM | PASS |
| `Companions.lua` | 516/516 en la inglesa y 514/514 en la española |
| 72 recorridos obligatorios con combates, en la ROM inglesa | PASS, antes de unir el cambio con el ritmo de la experiencia. Después se repitieron siete |
| `test/validate-host.py` | 44/44, también antes de esa unión |

`TrainerDoubleBallRefund.lua` se adapta porque el rival puede usar Mofa e impedir Salpicadura. No era un fallo del juego.

`DoubleBattleStress.lua` pasaba 331/331 con esta regla. Con el ritmo de la experiencia pasa 327/331: cuatro comprobaciones de combates salvajes esperan que un Pokémon suba de nivel con la experiencia antigua. Queda pendiente de adaptar.

## Sin comprobar

- Una campaña completa jugada con la regla nueva. La dificultad que se percibe necesita la opinión de una persona.

El [ritmo de la experiencia](EXPERIENCIA.md) ya está calculado con esta regla.

## Tamaños y hashes

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `5fa1be1b4d43fb15a628a06257b371ab0da8215f1a7308ed375252d43d316972` |
| ROM española | `a18d0ff69ae04b38024ea0e932ce9aa31ac0fc75d4a37c6091038754efc7adbb` |

| Recurso | ROM inglesa | ROM española |
|---|---|---|
| ROM | 23.095.832 B | 23.208.356 B |
| EWRAM | 239.564 B | 239.564 B |
| IWRAM | 28.220 B | 28.220 B |

Las ROM no se publican en el repositorio.
