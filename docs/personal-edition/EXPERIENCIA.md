# Ritmo de la experiencia

Franer quiere que el equipo llegue al nivel 100 al ganar la tercera Liga, salvo que prefiera entrenar antes. El 22 de diciembre de 2026 eligió dejarla al 35 %, contando con el Amuleto Experiencia. Ese mismo día había elegido antes el 40 %, sobre una tabla que no contaba el amuleto.

## Qué cambia

- Cada Pokémon recibe el 35 % de la experiencia que calculaba el juego. El mínimo sigue siendo 1 punto.
- El reparto no cambia: entero para quienes combaten y tres cuartos para el resto del equipo.
- Opciones conserva ×0,5, ×1, ×1,5 y ×2, que ahora se aplican sobre esa base. Con ×2 se recibe el 70 % de la experiencia anterior.
- Los puntos de esfuerzo, las capturas, los caramelos y las curvas de nivel no cambian.
- La partida guardada no cambia de formato. Un Pokémon que ya tenía un nivel lo conserva.

El valor es `B_BASE_EXP_PERCENT`, en `include/config/battle.h`. Lo aplica `ApplyExperienceMultipliers()` después de la opción de la partida y antes del ajuste por diferencia de nivel.

## Nivel esperado al ganar cada Liga

Media de un equipo fijo de seis, en el orden Hoenn, Kanto y Johto. El Amuleto Experiencia multiplica por 1,5 y se recoge gratis en Tránsito Mundial con las ocho medallas de Hoenn. Los entrenadores siguen la regla de nivel que Franer aprobó el 22 de diciembre de 2026: la media de los tres más fuertes, con un mínimo del 85 % del mayor.

| Experiencia | Amuleto | Solo lo imprescindible | Combatiendo poco | Normal | Combatiendo todo |
|---|---|---|---|---|---|
| 40 % | Sí | 29, 49, 62 | 51, 80, 97 | 62, 96, 100 | 73, 100, 100 |
| 40 % | No | 27, 43, 52 | 50, 71, 85 | 61, 86, 100 | 72, 99, 100 |
| **35 %** | Sí | 27, 47, 58 | 48, 76, 92 | **59, 91, 100** | 68, 100, 100 |
| **35 %** | No | 25, 40, 49 | 47, 66, 79 | 57, 81, 96 | 67, 93, 100 |
| 30 % | Sí | 25, 43, 54 | 45, 70, 86 | 54, 84, 100 | 64, 97, 100 |
| 30 % | No | 23, 37, 45 | 43, 62, 74 | 53, 75, 90 | 63, 87, 100 |

Con el 35 % y el amuleto, un juego normal llega al nivel 100 cuando lleva unas tres cuartas partes de los entrenadores de Johto. Quien combata poco llega a la tercera Liga por encima del 90 y puede subir la experiencia en Opciones.

Son una simulación con las fórmulas, las especies y los 1.147 entrenadores que se cuentan antes de cada Liga, no una partida jugada.

- «Solo lo imprescindible» cuenta los líderes, las Ligas, los rivales y los jefes de la historia, y supone la mitad de los reclutas de cada base. No tiene combates salvajes, salvo las 107 capturas que exige el viaje a Kanto, que suben el equipo del 27 al 34 con el 35 %. Son unos 60 combates en Hoenn, 54 en Kanto y 47 en Johto.
- «Poco», «normal» y «todo» suponen combatir contra el 30 %, el 65 % y el 100 % de los entrenadores opcionales, con 170, 250 y 360 combates salvajes o capturas en Hoenn y entre 75 y 260 en cada una de las otras regiones.

Si el equipo cambia a menudo, los niveles serán más bajos.

## Compilación y pruebas

| ROM | SHA-256 |
|---|---|
| Inglesa | `78b6674e74750986c35310900a5d7372d895a184b859e55b03197a1a11caa1c5` |
| Española | `65e6be480c5448b3876923d00cd5f6d5dc69b2da22e0f70efe2adc5696d3d110` |

La ROM inglesa ocupa 23.057.288 B y la española 23.170.376 B. EWRAM 239.560 B e IWRAM 28.220 B en las dos.

`AdventuraExperience.lua` pasa 16/16 en partida nueva y 16/16 en una partida anterior, en las dos ROM. Un combate que daba 65 puntos a quien combate y 48 al resto da ahora 22 y 17.

`test/battle/exp.c` pasa 16/16.
