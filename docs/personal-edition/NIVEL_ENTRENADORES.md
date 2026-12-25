# Nivel de los entrenadores

Franer aprobó esta regla el 22 de diciembre de 2026 y la ajustó esa misma noche, porque la dificultad podía ser «altamente injusta» más veces de las debidas. Sustituye al sorteo por Pokémon entre el 85 % y el 115 % del más fuerte del equipo. Con aquel sorteo, los niveles altos y bajos de un equipo grande se compensaban y casi todos los entrenadores resultaban iguales.

## Decisiones de Franer

- Referencia: «el tercer quartil cerca del de mayor nivel» entre los dos Pokémon más fuertes, para «favorecer el crecimiento conjunto del equipo, para que el jugador no aproveche indiscriminadamente un pokemon de alto nivel y se pase el juego sin desafíos». Con un mínimo del 90 % del más fuerte. Antes fue la media de los tres mejores y la de los dos mejores, con un mínimo del 85 %.
- Entrenadores normales: un sorteo por entrenador, para tener «momentos en los que te sientas superior y otros que te sientas con dificultad». El máximo baja del 115 % al 110 %, y el sorteo se reparte en cuatro tramos con pesos distintos para «evitar excesos de ese sentimiento».
- Líderes, el 22 de diciembre: el equipo sigue en el 95–105 % y la estrella baja del 110–120 % al 105–110 %. Su referencia no baja del 95 % del más fuerte, porque «con la media de pokemons, puedo hacerme un lider entero con 6 pokemon y yo con el de 76».
- Líderes, Alto Mando y Campeones, el 23 de diciembre: «quiero que los niveles altos tengan la mayor probabilidad». El tramo superior sale tres veces más que el similar y la estrella «va a ser 110% en todos los líderes, liga y campeones». Forma parte de la [revisión de la dificultad](DIFICULTAD.md).
- Tramos de los entrenadores normales, el 25 de diciembre: «poner medio 35% y difícil 35% mejor». El tramo flojo sube al 25 % para completar el 100 %. Antes eran 5, 15, 60 y 20 %.
- Rivales y malos, el 25 de diciembre: «el rival va a ser como un lider», salvo el primer encuentro de Hoenn, y «los malos van a tener la distribución de líderes». El Pokémon estrella sube al 113 %.

## La regla

| Quién | Equipo | Pokémon estrella |
|---|---|---|
| Entrenadores normales | Un sorteo del 85–110 % de la referencia para todo el equipo, por tramos | No tienen |
| Rivales, equipos Magma, Aqua y Rocket, líderes, Alto Mando y Campeones | Un sorteo del 95–110 % para todo el equipo, por tramos | Siempre al 113 % |

| Entrenadores normales | Tramo | Frecuencia |
|---|---|---|
| Muy flojos | 85–89 % | 5 % |
| Flojos | 90–94 % | 25 % |
| Igualados | 95–105 % | 35 % |
| Duros | 106–110 % | 35 % |

| Los demás | Tramo | Frecuencia |
|---|---|---|
| Similares | 95–105 % | 25 % |
| Superiores | 106–110 % | 75 % |

- **Referencia.** Es tres cuartos del nivel del Pokémon más fuerte del equipo más un cuarto del segundo, o el nivel del único que haya, redondeado al nivel más cercano. Nunca baja del 90 % del más fuerte con los entrenadores normales, ni del 95 % con los demás. Cuentan los debilitados. No cuentan los huevos ni el PC.
- **Variación.** Cada Pokémon se separa como máximo dos niveles del sorteo de su entrenador, sin salirse del intervalo completo. Puede pasar de un tramo al de al lado.
- **Pokémon estrella.** Es el de mayor nivel en el equipo original, y el último si hay empate. Ningún compañero lo supera. En todos los líderes, Alto Mando y Campeones coincide con el último del equipo.
- **Redondeo.** El límite inferior y la estrella se redondean hacia arriba, y el límite superior hacia abajo. El nivel máximo es 100. Por debajo del nivel 20 varios tramos dan el mismo nivel.

| Equipo del jugador | Referencia normal | Entrenador normal | Referencia de líder | Líder | Estrella |
|---|---|---|---|---|---|
| 5 | 5 | 5 | 5 | 5 | 6 |
| 20, 20, 20 | 20 | 17–22 | 20 | 19–22 | 23 |
| 76, 68, 56 | 74 | 63–81 | 74 | 71–81 | 84 |
| 76, 56, 50 | 71 | 61–78 | 73 | 70–80 | 83 |
| 80, 78, 76, 60, 55, 50 | 80 | 68–88 | 80 | 76–88 | 91 |
| 76 y cinco de nivel 30 | 69 | 59–75 | 73 | 70–80 | 83 |
| 100, 100, 100 | 100 | 85–100 | 100 | 95–100 | 100 |

## A quién se aplica

- **Con Pokémon estrella:** las clases de Rival, de los equipos Magma, Aqua y Rocket, de Líder, de Alto Mando y de Campeón de las tres regiones, también en sus revanchas y en la Simulación de Líderes, y Rojo y Máximo.
- **Como entrenadores normales:** los ayudantes.
- **Copas y Mundial:** no tienen escalado propio. Usan el común, así que heredan la regla. Sus rivales son sobre todo líderes, Alto Mando y Campeones, que llevan su Pokémon estrella.
- **Battle Net y Frente Batalla:** las salas abiertas usan la regla de los entrenadores normales.
- **Sin cambios:** los Pokémon salvajes y los formatos de nivel fijo, como nivel 50 y Little Cup.

## Comienzo de la partida

En el primer combate contra el rival de Hoenn, en la Ruta 103, su Pokémon sale uno o dos niveles por debajo del más fuerte del jugador. Ese Pokémon siempre tiene ventaja de tipo sobre el inicial. `IsFirstRivalBattle()` reconoce los seis equipos de ese combate.

Mientras la media del equipo es menor de 12, los salvajes la superan como mucho en un 50 %, o en dos niveles si es más. El límite está en `src/wild_scaling.c`.

Una partida automática de Hoenn, con el Pokémon del huevo y el inicial, mide los dos cambios:

| | Antes | Después |
|---|---|---|
| Derrotas contra salvajes hasta llegar a la media 9 | 11 de 32 combates | 4 de 37 combates |
| Primer combate contra el rival | Con Torchic, cuatro derrotas y victoria a la quinta | Victoria a la primera con cada inicial |

Es una partida por caso, y el programa juega peor que una persona. La columna «Antes» usa ya la regla de nivel definitiva.

## Datos técnicos

- Los intervalos, los tramos y el resto de los valores están al principio de `src/trainer_scaling.c`.
- `IsBossTrainer()` reconoce a los líderes por su clase de entrenador. Descarta las instalaciones, que usan otra numeración.
- El nivel se fija al empezar el combate y no cambia mientras dura. No se guarda nada nuevo.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `test/battle/trainer_scaling.c` | 12/12. Cubre los intervalos y los tramos en los niveles 1 a 100, las dos referencias, el sorteo común, la frecuencia de cada tramo, la elección de la estrella y la frecuencia del mejor ataque |
| `make check TESTS="Trainer"` | 60/60 |
| `AdventuraTrainerScaling.lua`, en las dos ROM | 89/89 en cada una. Combates reales contra una ruta, un rival, dos entrenadores a la vez, líderes, Alto Mando, Campeón, una revancha, la Simulación de Líderes, la Copa de Hoenn, Battle Net y la Torre Batalla |
| `AdventuraExperience.lua`, `BattleNetProcedural.lua`, `LeaderRematchRegions.lua` y `TrainerDoubleBallRefund.lua`, en las dos ROM | PASS |
| `Companions.lua` | 676/676 en la inglesa y 674/674 en la española |
| `DoubleBattleStress.lua`, en las dos ROM | 331/331 |
| `LittleCupRules.lua`, en la ROM inglesa | 87/87 |
| 72 recorridos obligatorios con combates, en la ROM inglesa | PASS con la regla anterior. No se han repetido todos con la nueva |
| `test/validate-host.py` | 44/44 |

`TrainerDoubleBallRefund.lua` se adapta porque el rival puede usar Mofa e impedir Salpicadura. No era un fallo del juego.

## Experiencia

Una simulación propia, con equipos parejos del nivel 10 al 80, da como mucho un 3 % menos de experiencia por entrenador normal que con el intervalo del 85–115 %. Con un equipo desigual da más, porque sube el nivel de los rivales: un 23 % más con 76, 68 y 56.

## Sin comprobar

- Una campaña completa jugada con la regla nueva. La dificultad que se percibe necesita la opinión de una persona.

## Tamaños y hashes

Están en el informe de la [dificultad](DIFICULTAD.md#tamaños-y-hashes).
