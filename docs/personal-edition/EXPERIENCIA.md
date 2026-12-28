# Ritmo de la experiencia

## Versión 2.5 · A10

El 28 de diciembre de 2026 Franer fija los porcentajes sobre la experiencia original del combate, sin acumular rebajas. Sustituyen al 30, 45 y 65 % de la 2.4 y a los multiplicadores finales ×0,8 y ×0,3 de las entregas anteriores de A10, que se retiran del código.

| Origen | 2.4 | 2.5 |
| --- | ---: | ---: |
| Líderes, Ligas, rivales y jefes de la historia, también en las revanchas | 65 % | **30 %** |
| Los demás entrenadores | 45 % | **20 %** |
| Pokémon salvajes derrotados o atrapados | 30 % | **10 %** |

No cambian el reparto, el Huevo Suerte y las demás bonificaciones, la opción de ×0,5 a ×2, el ajuste por nivel, el mínimo de un punto, los puntos de esfuerzo ni la partida guardada. Los valores siguen en `include/config/battle.h`.

**Qué se nota.** Cada combate da entre un tercio y algo menos de la mitad que en la 2.4. La tabla de niveles al ganar cada Liga, más abajo, es de la 2.4 y no se ha recalculado. Como los rivales suben con el equipo, una estimación por proporción deja a un equipo fijo de seis, con juego normal y sin amuleto, cerca de 43, 61 y 75 en lugar de 65, 93 y 100. Hay que comprobarlo jugando.

**Pruebas.** `test/battle/exp.c` pasa entero. Con el equipo a nivel 50, un Shuckle a 20 da 22 puntos a quien combate y 17 a quien mira, y uno a 80 da 460 y 345. Se comprueba también que una recompensa mayor que lo que falta completa el nivel 100. `AdventuraExperience.lua` espera ya los porcentajes nuevos. No se ha vuelto a ejecutar, porque hace falta un mGBA con Lua.

## Base de cálculo anterior

Las proyecciones, los porcentajes y las pruebas que siguen corresponden a la 2.4.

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
