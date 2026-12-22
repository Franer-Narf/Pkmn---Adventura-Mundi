# 10.5 — Johto en español

La historia de Johto, sus entrenadores y su Diario de Historia están en español de España. Son 2.663 textos y unas 35.500 palabras en inglés. Con esto, las tres regiones y las Islas Sete quedan traducidas. La campaña se ha recorrido entera en las dos ROM con el jugador automático.

La prueba destapó un bloqueo que impedía avanzar en Johto. Está corregido en las dos ROM, así que **la ROM inglesa cambia** por primera vez en esta fase.

## Decisión de Franer

«Muy bien, se autoriza a la 10.5 y seguidamente de la 10.6.»

## El bloqueo de Pueblo Primavera

Al entregar el Huevo al Prof. Elm, la salida oeste del pueblo quedaba cerrada hasta despedirse de la madre. Desde 1.4, quien juega en Johto está de visita y en esa casa vive otra persona, así que la despedida no podía ocurrir. Nadie podía pasar de ahí a pie.

- **Arreglo:** al salir del laboratorio se abre el camino. No hay escena ni texto nuevos.
- **Partidas ya atascadas:** se liberan al entrar y salir de cualquier edificio del pueblo.
- **Archivo:** `game/data/maps/NewBarkTown/scripts.inc`. El guardado no cambia.
- **Prueba:** `run.py --detour new_bark_hold` reproduce el bloqueo con el estado antiguo y comprueba que se libera (3/3).

## Textos

Base Hispana no traduce Johto. Los nombres de Pokémon, movimientos, objetos, medallas y lugares siguen el glosario de 10.1.

| Bloque | Textos |
|---|---:|
| Diálogos y letreros de mapas | 2.312 |
| Entrenadores, menús y Diario de Historia (`johto.inc` y otros) | 351 |
| **Total** | **2.663** |

- Quien juega puede ser chico o chica. Los diálogos evitan el género.
- Los personajes llevan su nombre de España: Pegaso, Antón, Blanca, Morti, Aníbal, Yasmina, Fredo, Débora, César, Atenea.
- Los letreros gráficos se revisaron tileset por tileset. Solo contienen GYM, MART y P.C., que se dejan igual que en las otras regiones.

## Campaña de Johto

El jugador automático recorre 82 tramos: los ocho Gimnasios, el Team Rocket, las Chicas Kimono, el Pokémon legendario, la Liga y el Hall de la Fama.

| ROM | Resultado | Pasos | Combates con entrenadores | Combates salvajes | Tramos repetidos |
|---|---:|---:|---:|---:|---:|
| Inglesa | 82/82 tramos | 10.090 | 132 | 128 | Guarida Dragón |
| Española | 82/82 tramos | 10.138 | 120 | 146 | Guarida Dragón |

Cada ROM se recorrió en dos sesiones: los tramos 1 a 67 desde una partida nueva y los tramos 68 a 82 desde el punto de control de la octava líder. La primera sesión se detuvo en la Guarida Dragón porque ningún Pokémon del equipo de prueba podía aprender Torbellino. Se le dio un Gyarados y siguió hasta el final. El juego funcionaba bien: Magikarp y Gyarados se pescan en Johto, y Gyarados aprende Torbellino. Desde ahora el equipo de prueba lo lleva desde el principio.

Los diálogos que aparecieron en la partida se leyeron en orden.

**Lo que esta prueba no demuestra.** El jugador automático empieza con la Liga de Hoenn y media Pokédex de Hoenn ya concedidas, porque son la condición para viajar. Recibe tres Pokémon de nivel 100 y se cura tras cada combate con el menú de depuración. Valida que la historia avanza y se lee bien, no la dificultad. Eso queda para 10.8.

El recorrido heredado se ha ajustado a este juego: llegada directa al pueblo, preguntas en español y un equipo con un Pokémon capaz de aprender Torbellino, que hace falta en la Guarida Dragón.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `check.py --require 10.2 --require 10.3 --require 10.4 --require 10.5` | PASS, 0 infracciones |
| `widths.py` | PASS, 0 líneas fuera del cuadro |
| `inventory.py --verify-rom`, en las dos ROM | PASS, 0 textos fuera del inventario |
| Partida inglesa → española → inglesa | Equipo, objetos, flags, dinero, nombre, posición y versión 16/AMND iguales en cada paso |
| Partida española → inglesa → española | Igual |
| `tools/verify_arceus_exclusion.py` | PASS, 18/18 |
| `test/validate-host.py` | 33/44, los mismos 11 fallos que en 10.1; se tratan en 10.7 |

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `4cf03933715a1b94b121f0132a98c3873939a149779b1e8812ee87c623776301` |
| ELF inglés | `89dcc1787f5dc47e3713ae154a27b2f1073c123a980db198268cdf297a20e377` |
| Mapa inglés | `98a07f73b987815512ad3689cfbeaf7155dbfdb2a63277c5180c58c14c0f6327` |
| ROM española | `04ea1cce47eeb243ca681732d99a168387b8310857024c5066b2d37f4a75be97` |
| ELF español | `ab1736da4c6ac6ab85cb5c7823ba5fcec3ecb17e9510de3d67b98c58389cf193` |
| Mapa español | `5915c69d912acaafb548f8ee53ee2b6a556ac52bff76f64550e30a53593c2dce` |

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 tools/localization/check.py --require 10.2 --require 10.3 --require 10.4 --require 10.5
python3 tools/localization/widths.py
python3 test/overworld/johto-playthrough/run.py --timeout 7000
python3 test/overworld/johto-playthrough/run.py --timeout 7000 --rom pokemonworld-es.gba --elf build/es/pokemonworld-es.elf --symbols build/es/test/overworld/lua/symbols.lua
```

Las ROM no se publican en el repositorio.
