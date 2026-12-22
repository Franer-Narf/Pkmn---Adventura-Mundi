# 10.8 — Campañas completas jugadas por Franer

Abierta. Franer juega Hoenn, Johto y Kanto en una sola partida nueva, y los fallos que aparezcan se corrigen aquí.

## Decisiones de Franer

- Autorización: «Autorizar la 10.8», a la pregunta «¿Autorizas la 10.8, las campañas completas jugadas por ti?».
- Obediencia: «Las medallas iniciales bastarán, las demás no cuentan.»

## Guía de juego

La [guía](https://claude.ai/artifact/Mgm6s74EFix3xY1maVd9e1) recoge los preparativos, lo que solo puede juzgar una persona, los tramos de cada región, las funciones posteriores a las Ligas y un registro de fallos y opiniones.

## Obediencia fuera de Hoenn

**Fallo.** Un Pokémon obedece según el nivel al que se obtuvo y las medallas de quien juega. El juego miraba las de la región activa, así que un equipo campeón de Hoenn llegaba a Johto o Kanto como si no tuviera ninguna. Afectaba a las dos ROM. Las pruebas automáticas no lo detectaban porque sus Pokémon constan como obtenidos a nivel 5 o menos.

**Regla nueva.** Solo cuentan las medallas de Hoenn, la región donde empieza la partida, y valen en las tres regiones. Las de Johto y Kanto no cambian la obediencia. Como para viajar hace falta la Liga de Hoenn, un equipo que sale de allí obedece siempre.

La penalización al capturar Pokémon de nivel alto sin medallas usa la misma regla. Esta parte es una decisión técnica, no una petición de Franer.

Órdenes desobedecidas por un Pokémon obtenido a nivel 60, en 12 turnos:

| Medallas | Lugar | 10.7, ROM inglesa | 10.8, ROM inglesa | 10.8, ROM española |
|---|---|---|---|---|
| Ninguna | Hoenn | No medido | 11 | 10 |
| Las 16 de Johto y Kanto, ninguna de Hoenn | Johto | No medido | 10 | 12 |
| Las 8 de Hoenn | Hoenn | 0 | 0 | 0 |
| Las 8 de Hoenn | Johto | 9 | 0 | 0 |
| Las 8 de Hoenn | Kanto | 11 | 0 | 0 |

**Pendiente de decidir.** Los líderes de Johto y Kanto siguen diciendo que su medalla hace obedecer a los Pokémon hasta cierto nivel. Con la regla nueva ya no tiene efecto. Los textos no se han cambiado.

El cambio está en `battle_util.c` y `battle_script_commands.c`, en un commit propio.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `GlobalObedience.lua`, nuevo, en las dos ROM | 16/16 en cada una |
| `AdventuraRegionalEntry` y `AdventuraRegionalReturn`, en las dos ROM | PASS |
| `BadgeSpeechRules`, `GlobalTeamCenters` y `AdventuraJohtoStarter`, en la ROM inglesa | PASS |
| Pruebas C de captura y de Comatose | 9/9 y 8/8 |
| `test/validate-host.py` | 44/44 |
| `check.py` con 10.2, 10.3, 10.4 y 10.5 exigidas | PASS |
| `inventory.py --es --verify-rom` | PASS, 0 textos fuera del inventario |
| `verify_arceus_exclusion.py`, en la ROM inglesa | PASS |

No se ha repetido la lista completa de 403 recorridos ni todas las pruebas C, porque el cambio se limita a esas dos reglas.

La ROM inglesa ocupa 23.038.996 B y la española 23.151.920 B. El guardado no cambia.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `60a337d1a64eac337d71ebc8d826847069467a8021fac2c5ac36511d4279f860` |
| ELF inglés | `bec8dde37314acf9a97178d3ac6f83489b4a0740c9c0fdfc8d815d6cbba90588` |
| Mapa inglés | `c87adcfe11b03d09014a78a2d71d2fedcf155e52afef582640136d055af522ed` |
| ROM española | `0f2ba2c91c443d4d8726678a33479e3e172009f9ec0df73ab16d8a1e7d8b5665` |
| ELF español | `f35041d994fa61c8e706f5e50d6b37f096fed8b624aba27b58f75901ba12324f` |
| Mapa español | `cef349bc16bc65e26b43965a1e4c66cda047eb30a2659439494ab900987923a0` |
