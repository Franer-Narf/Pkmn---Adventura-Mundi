# 10.4 — Kanto e Islas Sete en español

La historia de Kanto, las Islas Sete, los entrenadores y el Diario de Historia de Kanto están en español de España. Son 4.729 textos y 47.990 palabras en inglés. La campaña se ha recorrido entera en las dos ROM con el jugador automático, incluidas las Islas Sete.

La ROM inglesa no cambia. En la española solo quedan en inglés los diálogos de Johto, que son la 10.5.

## Decisión de Franer

«Si terminas o si ves conveniente en paralelo y no se necesita de mi autorización, empezar con la 10.4.» La 10.5 requiere autorización propia.

## Textos

Base Hispana no traduce Kanto, así que casi todo está escrito para este proyecto. Los nombres de Pokémon, movimientos, objetos, medallas y lugares siguen el glosario de 10.1.

| Bloque | Textos |
|---|---:|
| Diálogos y letreros de mapas, textos compartidos de Kanto | 3.852 |
| Nombres de entrenadores | 642 |
| Diario de Historia de Kanto | 235 |
| **Total** | **4.729** |

Criterios seguidos:

- Quien juega puede ser chico o chica. Los diálogos evitan el género, salvo donde el inglés ya distingue entre los dos.
- El rival se despide con «¡Ahí te quedas!».
- Las islas del juego se llaman «Orange Islands» en la ROM inglesa y «Islas Naranja» en la española. Cada una conserva su nombre: Isla Prima, Secunda, Tera, Quarta, Inta, Exta y Sétima.
- Los nombres de entrenadores se dejan como en inglés, excepto los que ya tenían equivalente en Base Hispana.

Los tilesets de Kanto se revisaron uno a uno. Los únicos letreros con palabras son GYM, MART y P.C., que se dejan igual que en Base Hispana.

La Torre Desafío está cerrada por reformas en este juego y sus frases de entrenador no se usan. No hay nada que traducir ahí.

## Campaña de Kanto e Islas Sete

El jugador automático recorre 80 tramos: los ocho Gimnasios, el Team Rocket, el viaje con Bill, la Liga, el Hall de la Fama y la historia de las gemas en las islas.

| ROM | Comprobaciones | Pasos | Combates con entrenadores | Combates salvajes | Tramos repetidos |
|---|---:|---:|---:|---:|---:|
| Inglesa | 83/83 | 11.624 | 152 | 144 | 0 |
| Española | 83/83 | 11.632 | 155 | 143 | 1 |

El tramo repetido es una derrota contra Lorelei. El jugador automático volvió al punto anterior y ganó a la segunda.

Los diálogos que aparecieron en la partida se leyeron en orden. De ahí salieron las últimas correcciones: tratamientos en masculino, un «Se te ven bien los Pokémon» y dos signos de apertura.

**Después de la Liga.** También se probó el recorrido heredado de lo que viene después (revanchas, Mewtwo, Cueva Perdida, Ruinas). No se completa en ninguna de las dos ROM. Comprueba que los Líderes tengan niveles fijos en dificultad HARD, y en este juego los rivales se adaptan siempre al equipo. En la inglesa se detuvo en la revancha con Sabrina. En la española se leyeron sin problemas las revanchas con Surge, Erika, Sabrina y Koga, y la prueba se detuvo a mano. Adaptarlo corresponde a la 10.7.

**Lo que esta prueba no demuestra.** El jugador automático empieza con la Liga de Hoenn y media Pokédex de Hoenn ya concedidas, porque son la condición para viajar. Recibe tres Pokémon de nivel 100 y se cura tras cada combate con el menú de depuración. Valida que la historia avanza y se lee bien, no la dificultad. Eso queda para 10.8.

El recorrido heredado se ha ajustado a este juego: partida nueva en el camión de la mudanza, llegada a Pueblo Paleta desde el Tránsito Mundial y preguntas en español.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| ROM inglesa | ROM, ELF y mapa idénticos a los de 10.1 |
| ROM española | Compila. Lleva unos pocos textos corregidos después de la campaña; con ella se repitió el recorrido hasta Brock, 12/12 |
| `check.py --require 10.2 --require 10.3 --require 10.4` | PASS, 0 infracciones |
| `widths.py` | PASS, 0 líneas fuera del cuadro |
| `inventory.py --verify-rom`, en las dos ROM | PASS, 0 textos fuera del inventario |
| Partida inglesa → española → inglesa | Equipo, objetos, flags, dinero, nombre, posición y versión 16/AMND iguales en cada paso |
| Partida española → inglesa → española | Igual |
| `tools/verify_arceus_exclusion.py` | PASS, 18/18 |
| `test/validate-host.py` | 33/44, los mismos 11 fallos que en 10.1; se tratan en 10.7 |

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `3a089b757210e8f32e275a242d7a95332c68a1535cf2f5650ca49371d5e3c0c6` |
| ELF inglés | `f83f0d6b041e8f9d4eef918fa1ee75de25329281a008f1eacb0a6c2da3b7c9ee` |
| Mapa inglés | `065fa0be402b0b3f30083ac48307250ed6d40a06674985cd3af0100ee26d24fa` |
| ROM española | `6e4a63a815f1714020fc9762fc49f92413229d1dab01e31caf7d4efcea21f493` |
| ELF español | `e09948a1f8268a5138091b51f005f2e9e0f922cdee6c2c4eaf55e0085a9ac8b9` |
| Mapa español | `be342dcb96b9c88d8398035ef0376fe7a696af2df9b22a3175bb17b0025bf7f1` |

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 tools/localization/check.py --require 10.2 --require 10.3 --require 10.4
python3 tools/localization/widths.py
python3 test/overworld/johto-playthrough/run.py --campaign kanto --sevii --timeout 7000
python3 test/overworld/johto-playthrough/run.py --campaign kanto --sevii --timeout 7000 --rom pokemonworld-es.gba --elf build/es/pokemonworld-es.elf --symbols build/es/test/overworld/lua/symbols.lua
```

Las ROM no se publican en el repositorio.
