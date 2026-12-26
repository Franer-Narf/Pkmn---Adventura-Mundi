# 10.8 — Campañas completas jugadas por Franer

Abierta. Franer juega Hoenn, Johto y Kanto en una sola partida nueva, y los fallos que aparezcan se corrigen aquí.

## Decisiones de Franer

- Autorización: «Autorizar la 10.8», a la pregunta «¿Autorizas la 10.8, las campañas completas jugadas por ti?».
- Obediencia: «Las medallas iniciales bastarán, las demás no cuentan.»
- Frases de obediencia de Johto y Kanto: «Sí, omitelo en ambos idiomas.»

## Guía de juego

La [guía](https://claude.ai/artifact/Mgm6s74EFix3xY1maVd9e1) recoge los preparativos, lo que solo puede juzgar una persona, los tramos de cada región, las funciones posteriores a las Ligas y un registro de fallos y opiniones.

## Obediencia fuera de Hoenn

La v2.4 sustituye esta regla por la [amistad](OBEDIENCIA.md).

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

El cambio está en `battle_util.c` y `battle_script_commands.c`, en un commit propio.

## Diálogos sobre la obediencia

Se quita la obediencia de 28 textos en los dos idiomas. El resto de cada diálogo se conserva: para qué sirve la medalla fuera del combate, el regalo y las palabras del líder.

| Dónde | Textos |
|---|---|
| Explicación de las 16 medallas de Johto y Kanto | 16 |
| Experto en medallas de Ciudad Celeste | 8 |
| Puertas y visita guiada del Tránsito Mundial | 4 |

Los del Tránsito Mundial decían que los Pokémon obedecen según las medallas de cada región, justo lo contrario de la regla nueva.

No cambian los líderes de Hoenn, cuyas medallas sí cuentan, ni las frases generales de vecinos que hablan de obediencia sin atribuirla a una medalla concreta, como las de Ciudad Malva.

`ValidateConfigRules.py` falla desde ahora si una medalla de Johto o Kanto vuelve a prometer obediencia. Se adaptan a la regla los recorridos `BadgeSpeechRules` y `MoneyCapPayouts`; este último daba solo la octava medalla de Johto. También se adapta el recorrido posterior a la Liga que empieza en Johto, que no se ha ejecutado porque ese inicio ya no existe en el juego.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `GlobalObedience.lua`, nuevo, en las dos ROM | 16/16 en cada una |
| `AdventuraRegionalEntry` y `AdventuraRegionalReturn`, en las dos ROM | PASS |
| `GlobalTeamCenters` y `AdventuraJohtoStarter`, en la ROM inglesa | PASS |
| `BadgeSpeechRules`, `MoneyCapPayouts`, `HubIntroTour`, `VsSeekerRematch` y `AdventuraRegionalEntry`, en la ROM inglesa con los diálogos nuevos | PASS |
| Experto en medallas, leído en pantalla en la ROM española | 4 de sus 8 textos, correctos |
| Anchos de los textos, en los dos idiomas | PASS |
| Pruebas C de captura y de Comatose | 9/9 y 8/8 |
| `test/validate-host.py` | 44/44 |
| `check.py` con 10.2, 10.3, 10.4 y 10.5 exigidas | PASS |
| `inventory.py --es --verify-rom` | PASS, 0 textos fuera del inventario |
| `verify_arceus_exclusion.py`, en la ROM inglesa | PASS |

La obediencia, la captura y los viajes se probaron antes de cambiar los diálogos, que no tocan ese código. No se ha repetido la lista completa de 403 recorridos ni todas las pruebas C.

La ROM inglesa ocupa 23.036.580 B y la española 23.149.244 B. El guardado no cambia.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `7afee16f37af446028220232208b27ecc1a681a91e972703aa12994329256aa9` |
| ELF inglés | `03c86641a3bfdd5496adbe1fde084f1ebe1811ca18a51db02a65cbd2b218111b` |
| Mapa inglés | `ecdec519682bb0fe6d5976d5dce363d475676b564dea268f3a02bed66ff160b5` |
| ROM española | `3438aa74588e597c1e3842e78b1c9e75b1be12dcfeedcfb72ffd7e4e8eead1d0` |
| ELF español | `e4cebf36d750c746b458b2a4a359fde0e9bad146d7cd34d8446ef2b2acdcc842` |
| Mapa español | `190c0f4023dab9a9f848c9252158e3b28ae53b8e174c4d3eea4dafdd3d0a3635` |
