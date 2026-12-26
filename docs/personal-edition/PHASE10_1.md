# 10.1 — Preparación de la localización

La 10.1 deja listas las herramientas y las decisiones para traducir el juego. No cambia ningún texto, código, gráfico ni formato de guardado. La ROM recompilada coincide byte a byte con la de 9.5.

El juego tiene 310.218 palabras por localizar. Pokeemerald Base Hispana ofrece versión en español de 201.884. Quedan unas **108.000 por redactar**, sobre todo Kanto (47.888) y Johto (35.521).

## Decisiones de partida

- **P-09 resuelta.** Español de España con la terminología oficial de los juegos.
- **Reutilización autorizada.** Se aprovechan los textos de [Pokeemerald Base Hispana](https://github.com/ivaantxo/pokeemerald-base-hispana) (`74c8121f`, sobre expansion 1.15.0) con créditos. Su repositorio no contiene archivo de licencia y así queda registrado en [INTEGRATIONS](INTEGRATIONS.md).
- **Desglose aprobado** de 10.1 a 10.9 en el [ROADMAP](ROADMAP.md#101--preparación-de-la-localización). Solo la 10.1 está autorizada.

## Inventario

`tools/localization/inventory.py` extrae cada texto de scripts, código, nombres de mapas y entrenadores, con un identificador estable `archivo::clave`. La columna «Base Hispana» cuenta las palabras inglesas cuyo texto tiene allí versión en español.

| Subtarea | Bloque | Textos | Palabras | Base Hispana |
|---|---|---:|---:|---:|
| 10.2 | Pokédex | 4.059 | 36.914 | 34.036 |
| 10.2 | Menús | 4.327 | 14.358 | 9.097 |
| 10.2 | Objetos | 2.113 | 10.355 | 8.702 |
| 10.2 | Movimientos | 1.909 | 9.964 | 9.436 |
| 10.2 | Combate | 1.107 | 4.980 | 4.301 |
| 10.2 | Habilidades | 636 | 1.721 | 1.682 |
| 10.2 | Frente Batalla | 852 | 1.367 | 526 |
| 10.2 | Entrenadores | 1.193 | 1.285 | 1 |
| 10.2 | Charla fácil | 1.115 | 1.274 | 103 |
| 10.2 | Carta regional | 266 | 532 | 410 |
| 10.3 | Hoenn | 4.751 | 82.432 | 76.671 |
| 10.3 | Textos comunes | 3.516 | 61.516 | 56.808 |
| 10.4 | Kanto e Islas Sete | 4.729 | 47.999 | 111 |
| 10.5 | Johto | 2.663 | 35.521 | 0 |
| | **Total** | **33.236** | **310.218** | **201.884** |

Aparte quedan 813 textos de depuración o en japonés (2.447 palabras), excluidos de la traducción. De todas las palabras con versión española, 197.996 parten además de la misma frase inglesa que la nuestra. Las demás deben compararse antes de reutilizarse.

La propuesta inicial atribuía a Base Hispana 14.200 palabras de Kanto y dejaba 73.100 de diálogo por redactar. Era un error de recuento: la «é» de «POKéMON» se tomaba por español. El Kanto de Base Hispana está casi todo en inglés.

`--verify-rom` busca en la ROM enlazada secuencias de texto que falten en el inventario. Resultado: ninguna. Con 40 textos retirados a propósito detectó 38; los otros dos comparten todas sus líneas con otros textos. El barrido solo ve secuencias de 12 caracteres o más. Las cadenas más cortas de C se revisaron en las fuentes, donde solo quedan fuera mensajes de depuración y enlace y las listas de partición de palabras.

## Glosario

`tools/localization/glossary.tsv` reúne 2.733 términos con su fuente: 2.539 de Base Hispana, 146 de WikiDex, 11 propios de Adventura Mundi, 31 propuestas y 6 pendientes. Los pendientes son las habilidades Piercing Drill, Dragonize, Eelevate, Mega Sol, Fire Mane y Spicy Spray. Pendientes y propuestas se revisan al traducir su bloque.

## Comprobador

`tools/localization/check.py` compara cada texto con la última revisión inglesa (`51986151`). `--require 10.x` falla si a esa subtarea le quedan textos pendientes. Siempre fallan los códigos de control perdidos o inventados, los caracteres inexistentes, los finales de script ausentes, los nombres demasiado largos, las líneas de más, el inglés residual, la falta de «¿» o «¡» y las menciones excluidas de Arceus. Los textos que son iguales en ambos idiomas se justifican en `unchanged.tsv`.

En la revisión actual no hay infracciones y todo está pendiente salvo términos que ya coinciden con el glosario (1.404 textos de 10.2 y 29 de 10.4). Doce mutaciones de control dieron el resultado esperado.

Los diálogos se miden con `test/overworld/ValidateTextWidth.py`, ya existente.

## Riesgos medidos al importar Base Hispana

Se simuló la importación sin escribirla en el juego.

- 601 de 8.343 diálogos tienen líneas que no caben en nuestra ventana y necesitarán nuevos cortes.
- El comprobador señala 191 diferencias de códigos y 771 textos con más líneas o anchura que la habitual, 570 de ellos descripciones de objetos. Algunas diferencias de códigos son errores reales que no deben copiarse.
- `TYPE_NAME_LENGTH` es 8 y «Eléctrico» y «Siniestro» necesitan 9.
- Las listas de partición de palabras de la mochila y la ficha contienen palabras inglesas.
- Unos 100 gráficos con letras difieren en Base Hispana. Los exclusivos de este juego se inventarían en 10.2.

## Idioma interno y partidas

Se recomienda **conservar `GAME_LANGUAGE` en inglés** y traducir solo los textos visibles. Cada Pokémon guarda el idioma de origen. Si el del juego cambiara, los de partidas existentes dejarían de coincidir. Tres comprobaciones usan ese dato: el cambio de mote desde el equipo (`swsh_party_menu.c`), el evaluador de motes (`field_specials.c`) y la actualización del nombre al evolucionar (`EvolutionRenameMon`). Es una conclusión de lectura de código, sin prueba en mGBA porque no se modifica nada. El guardado sigue en v16/AMND con 131.072 B.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `make modern -j4` (GNU Arm GCC 13.2.1) | Correcta |
| `inventory.py --verify-rom` | PASS, 0 textos fuera del inventario |
| `check.py` | PASS, 0 infracciones |
| `tools/verify_arceus_exclusion.py` | 5 PASS, 18/18 |
| `test/validate-host.py` | 33/44, 11 fallos, la misma cantidad que en 9.5; se tratan en 10.7 |
| `ValidateTextWidth.py` | FAIL previo: `RegionalTournament_Text_RoundStatus` mide 243 px de 208; se corrige al traducirlo en 10.3 |

No se ejecutaron pruebas de emulador, porque la ROM es idéntica a la acreditada en 9.5.

| Artefacto | SHA-256 |
|---|---|
| ROM | `3a089b757210e8f32e275a242d7a95332c68a1535cf2f5650ca49371d5e3c0c6` |
| ELF | `f83f0d6b041e8f9d4eef918fa1ee75de25329281a008f1eacb0a6c2da3b7c9ee` |
| Mapa | `065fa0be402b0b3f30083ac48307250ed6d40a06674985cd3af0100ee26d24fa` |

## Reproducción

Desde `game/`, con el historial que incluya `51986151`:

```sh
make modern -j4
python3 tools/localization/inventory.py --verify-rom pokemonworld.gba
python3 tools/localization/inventory.py --hispana RUTA_BASE_HISPANA --original RUTA_EXPANSION_1_15_0
python3 tools/localization/check.py
python3 tools/localization/check.py --list pendientes
```

La siguiente subtarea, 10.2, requiere autorización propia.
