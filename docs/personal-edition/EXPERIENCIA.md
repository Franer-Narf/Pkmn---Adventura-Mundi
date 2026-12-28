# Ritmo de la experiencia

## Versión 2.5 · A10

El multiplicador final de combate pasa de ×0,8 a ×0,3. Cada Pokémon recibe el 30 % de la cantidad calculada antes de A10, con redondeo hacia abajo y un mínimo de un punto si la recompensa era positiva.

| EXP antes de A10 | Con ×0,8 | Con ×0,3 |
| ---: | ---: | ---: |
| 1.000 | 800 | 300 |
| 750 | 600 | 225 |
| 500 | 400 | 150 |
| 1 | 1 | 1 |
| 0 | 0 | 0 |

Se mantienen el 30 % de los combates salvajes, el 45 % de los entrenadores ordinarios y el 65 % de los entrenadores importantes en el paso de cálculo por origen. El multiplicador final se aplica después, por igual a los tres casos.

En `Cmd_getexp`, `ReduceBattleExp` actúa una vez después del reparto, las bonificaciones, la opción, los porcentajes de origen, el ajuste por nivel y el límite de experiencia restante. Los remanentes tras subir de nivel no vuelven a reducirse. Cero sigue siendo cero. El guardado conserva la experiencia acumulada.

### Validación de ×0,3

- `make check` con `test/battle/exp.c` y los tres archivos del ejecutor pasó las 20 pruebas de experiencia, sin fallos imprevistos. Con media 50 frente a Shuckle a 20 y 80, el participante y el compañero en reserva ganaron 19/15 y 414/310 puntos respectivamente. Se subió el nivel de Blissey solo en las pruebas de aprendizaje para mantener los saltos de varios niveles.
- `AdventuraExperience.lua` pasó 20/20 en inglés y 20/20 en español con partidas nuevas. Las recompensas coincidieron con el cálculo por rival en combate salvaje, contra un entrenador ordinario y contra una líder. Se verificaron también la evolución en reserva y la exclusión del huevo y la caja.
- En mGBA, `AdventuraExperience.lua` con una copia v16 en inglés y `PW_EXP_PRIOR_SAVE=1` pasó 16/16. Tras guardar y continuar con ×2, el participante recibió 11 puntos y el compañero en reserva, 8. `SavePatch.py` confirmó la versión 17, ambas ranuras con 14/14 sectores válidos y la suma regional correcta.
- `make modern -j8` y `python3 tools/localization/build_es.py --play -j8` compilaron las dos ROM. Respecto a `68ea9bcd`, variación de 0 B en ROM, EWRAM, IWRAM y guardado. La verificación de exclusión de Arceus pasó en ambos idiomas.

SHA-256 de los artefactos locales de esta revisión, con rutas relativas a `game/`.

```text
ce2eb8218a53af2c390dbe1137b6a6075c1d1163cd116928bd256f27986c0a01  adventuramundi.gba
e93d7f3a60e8f69e5817bb358be5f6fb2a024da0062d7f83eff286ee4a5d08d5  adventuramundi.elf
777f7cb5299884dc545131457b32c38dc0b2b4528902e530ad11183c194cd4a4  adventuramundi.map
6bc33f5c43b9dbbe5f6f8f31e9593774223f0aa74491743363ab750f67ca9e1e  adventuramundi-es-play.gba
0a822cd235d9e9ef29bbff897b15f1cd91d9f3e89ab8a746c6d1a08d01513948  build/es/adventuramundi-es-play.elf
4e579e072b466053709e4f860da957be14e0c1e593d27e7116bdf9cebbc0ec20  build/es/adventuramundi-es-play.map
5de18f443baaa60d51fdae4d6deb3e41ca3cd440f4f918a9669d6b833da6baf6  adventuramundi-test.elf
22990926ce85a373ec5922c171477f13546e6ae72f6fc55c4f4c4d2526b0823d  adventuramundi-test-headless.elf
```

## Base de cálculo anterior

Las proyecciones y pruebas de este apartado corresponden al ritmo anterior.

Franer quiere que un equipo llegue al nivel 100 cerca de la tercera Liga, que con solo lo obligatorio se acabe Johto cerca del 70 y que poner al día a un Pokémon nuevo no se haga eterno. El 22 de diciembre de 2026 eligió dar el 65 % de la experiencia en los combates clave, el 45 % con los demás entrenadores y el 30 % con los salvajes. Ese mismo día había elegido antes el 40 % y el 35 % para todo, y el 70 % y 25 %.

## Qué cambia

| Origen | Experiencia |
|---|---|
| Líderes, Ligas, rivales y jefes de la historia, también en las revanchas | 65 % |
| Los demás entrenadores | 45 % |
| Pokémon salvajes derrotados o atrapados | 30 % |

- Cuentan como jefes Giovanni, los líderes y administradores de los equipos Aqua y Magma, y los cuatro ejecutivos del Team Rocket de Johto: Protón, Petrel, Atenea y Atlas. Rojo también.
- Los combates con los ayudantes dan el 45 %, porque se repiten durante toda la partida. También los de Battle Net y las bases secretas.
- El mínimo sigue siendo 1 punto. El reparto no cambia: entero para quienes combaten y tres cuartos para el resto del equipo.
- Opciones conserva ×0,5, ×1, ×1,5 y ×2, que se aplican sobre esos porcentajes.
- Los puntos de esfuerzo, los caramelos y las curvas de nivel no cambian.
- La partida guardada no cambia de formato. Un Pokémon que ya tenía un nivel lo conserva.

Los valores son `B_KEY_TRAINER_EXP_PERCENT`, `B_TRAINER_EXP_PERCENT` y `B_WILD_EXP_PERCENT`, en `include/config/battle.h`. `GetBaseExpPercent()` elige uno según a quién pertenecía el Pokémon derrotado, y `ApplyExperienceMultipliers()` lo aplica después de la opción de la partida y antes del ajuste por diferencia de nivel.

## Nivel esperado al ganar cada Liga

Media en el orden Hoenn, Kanto y Johto. Con 9 y 12 Pokémon, los nuevos se atrapan durante los dos primeros tercios de la partida, se van turnando y la media cuenta a todos. El Amuleto Experiencia multiplica por 1,5 y se recoge gratis en Tránsito Mundial con las ocho medallas de Hoenn. Los entrenadores siguen la [regla de nivel definitiva](NIVEL_ENTRENADORES.md): tres cuartos del más fuerte y uno del segundo. La tabla se ha repetido con ella y ninguna casilla cambia más de un nivel respecto a la regla anterior.

| Pokémon usados | Amuleto | Solo lo obligatorio | Combatiendo poco | Normal | Combatiendo todo |
|---|---|---|---|---|---|
| 6 | Sí | **36, 57, 72** | 56, 88, 100 | 67, 100, 100 | 77, 100, 100 |
| 9 | Sí | 33, 50, 63 | 51, 76, 91 | **61, 90, 100** | |
| 12 | Sí | 30, 46, 57 | 48, 69, 82 | **57, 81, 96** | |
| 6 | No | 34, 49, 61 | 54, 78, 92 | 65, 93, 100 | 76, 100, 100 |
| 9 | No | 30, 44, 53 | 49, 68, 79 | 59, 80, 95 | 69, 91, 100 |
| 12 | No | 28, 40, 48 | 46, 62, 71 | 55, 73, 85 | 64, 82, 96 |

En un juego normal, un equipo fijo de seis llega al 100 al final de Kanto, y uno de nueve cuando lleva unas tres cuartas partes de los entrenadores de Johto.

Subir a un Pokémon del 50 al 95 con el equipo al 100 pide unas 190 revanchas contra entrenadores normales o unas 40 contra líderes.

Son una simulación con las fórmulas, las especies y los 1.147 entrenadores que se cuentan antes de cada Liga, no una partida jugada.

- «Solo lo obligatorio» cuenta los líderes, las Ligas, los rivales y los jefes de la historia, y supone la mitad de los reclutas de cada base. No tiene combates salvajes, salvo las 107 capturas que exige el viaje a Kanto. Son unos 60 combates en Hoenn, 54 en Kanto y 47 en Johto.
- «Poco», «normal» y «todo» suponen combatir contra el 30 %, el 65 % y el 100 % de los entrenadores opcionales, con 170, 250 y 360 combates salvajes o capturas en Hoenn y entre 75 y 260 en cada una de las otras regiones.

## Compilación y pruebas

| ROM | SHA-256 |
|---|---|
| Inglesa | `970097e0d3155d2feabddd47840d831dbc3a6506feba68b4184a713ea3877196` |
| Española | `8271b13085cc9ff15b7c3b40a6e16383ac0d4c15462dae1ea93146184d6f4628` |

La ROM inglesa ocupa 23.095.188 B y la española 23.207.712 B. EWRAM 239.564 B e IWRAM 28.220 B en las dos.

`AdventuraExperience.lua` pasa 20/20 en partida nueva, en las dos ROM. Gana un combate salvaje, uno contra Calvin y otro contra Petra, y comprueba el 30 %, el 45 % y el 65 % con quien combate y con quien mira. En una partida anterior pasa 16/16, también en las dos.

`test/battle/exp.c` pasa 18/18. Cubre también los ejecutivos, Rojo, los ayudantes, Battle Net, las bases secretas y los combates contra dos entrenadores.
