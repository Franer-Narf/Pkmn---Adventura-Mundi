# 10.2 — Sistema y combate en español, con dos ROM

El juego se compila ahora en dos versiones: `pokemonworld.gba`, en inglés e idéntica byte a byte a la de 10.1, y `pokemonworld-es.gba`, en español de España. Los menús, el combate, los movimientos, los objetos, las habilidades, las naturalezas, la Pokédex, los nombres de entrenadores, el Frente Batalla, la charla fácil y la carta regional están traducidos. Son 17.596 textos y 82.943 palabras. Las historias y los diálogos de los mapas siguen en inglés en ambas ROM hasta 10.3, 10.4 y 10.5.

Las dos comparten formato de guardado, así que una partida puede pasar de una a otra.

## Decisión de Franer

«Dos versiones ROM y autorizo a la 10.2. Gracias.» La 10.3 requiere autorización propia.

## Cómo funcionan las dos ROM

El inglés sigue en las fuentes del juego. El español vive aparte, en `game/localization/es/`:

| Contenido | Lugar |
|---|---|
| Textos, con su original inglés | `*.tsv`, uno por bloque |
| Gráficos con letras | `files/`, con la misma ruta que el original (195 recursos) |
| Frases hechas con palabras sueltas | `frases/` |

`tools/localization/build_es.py` crea en `build/es` una copia de las fuentes con esos textos y gráficos, y la compila con `SPANISH=1`. Si un texto inglés cambia, su traducción deja de corresponder y la herramienta se detiene. Así, un cambio en el inglés no puede quedar oculto en la ROM española. El archivo `unchanged.tsv` de 10.1 ya no hace falta.

El código solo difiere donde el idioma lo exige. Cada diferencia se activa con `SPANISH` y no altera la ROM inglesa:

- El nombre salvaje o enemigo va detrás del Pokémon y los cambios de características llevan artículo.
- Las bases secretas y los rótulos con posesivo anteponen «de».
- El nombre de un tipo admite 10 letras.
- La categoría de la Pokédex se escribe «Pokémon Semilla».
- La letra se estrecha si no cabe en las descripciones de tienda, PC y Pirámide, en los mensajes de los concursos, en las opciones del equipo y en el recordador de movimientos.
- La Pokédex y los récords de tamaño usan metros y kilos, con coma decimal.
- El símbolo de nivel es «Nv».
- Las modas de Pueblo Azuliza ponen el adjetivo detrás del nombre.

## Textos

| Bloque | Textos | Palabras en inglés |
|---|---:|---:|
| Pokédex | 4.059 | 36.914 |
| Menús | 4.335 | 14.382 |
| Objetos | 2.113 | 10.436 |
| Movimientos | 1.909 | 10.039 |
| Combate | 1.116 | 4.991 |
| Habilidades | 636 | 1.721 |
| Frente Batalla | 852 | 1.367 |
| Charla fácil | 1.117 | 1.276 |
| Entrenadores | 1.193 | 1.285 |
| Carta regional | 266 | 532 |
| **Total** | **17.596** | **82.943** |

Unos 3.000 textos se escriben igual en ambos idiomas, casi todos nombres propios de Pokémon y de entrenadores.

**Discursos del Frente Batalla.** Los entrenadores hablan con listas de seis palabras de la charla fácil, en el orden del inglés. Traducidas palabra por palabra no forman frases. Por eso la ROM española guarda 1.376 frases completas, y las usa cuando reconoce una de esas listas. Lo que el jugador compone con sus propias palabras se muestra tal cual. También se han rehecho las cartas, las preguntas y los saludos que el juego construye del mismo modo. Las palabras de la charla fácil están en orden alfabético español.

**Nombres sin traducción oficial.** Seis habilidades recientes llevan nombres propuestos: Broca Perforante, Piel Dracónica, Anguilevitación, Megasol, Melena Ígnea y Rocío Picante. Figuran como «propuesta» en el glosario.

## Revisión en pantalla

Los 374 recorridos automáticos de mGBA se ejecutaron en la ROM española con un registro que anota cada letra que cae fuera de su ventana. Las capturas se revisaron en láminas. Un recorrido adicional abrió la mochila, el equipo, los datos, la Pokédex, el PC, las tiendas, la ficha de entrenador, el Pase Frente, el Pokénavegador, los concursos, el Licuabayas, la ruleta, las tragaperras, la Cúpula Batalla, los récords y el Hall de la Fama.

De ahí salieron las últimas correcciones, entre ellas las etiquetas del menú gráfico, los mensajes de los concursos, el título de la pantalla de motes, los rótulos del gráfico de condición, que Base Hispana dejaba cortados, y las medidas de la Pokédex. Las pantallas afectadas se repitieron después en la ROM final.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| ROM inglesa (`make modern`, GNU Arm GCC 13.2.1) | ROM, ELF y mapa idénticos a los de 10.1 |
| ROM española (`build_es.py`) desde cero | Correcta y con el mismo hash que la compilación incremental |
| `check.py --require 10.2` | PASS, 17.596 de 17.596 textos y 0 infracciones |
| `inventory.py --verify-rom`, en las dos ROM | PASS, 0 textos fuera del inventario |
| Partida inglesa → española → inglesa | Equipo, objetos, flags, dinero, nombre, posición y versión 16/AMND iguales en cada paso |
| Partida española → inglesa → española | Igual |
| `tools/verify_arceus_exclusion.py` | 5 PASS, 18/18 |
| `test/validate-host.py` | 33/44, los mismos 11 fallos que en 10.1; se tratan en 10.7 |
| `ValidateTextWidth.py` | El mismo fallo previo, `RegionalTournament_Text_RoundStatus`; se corrige en 10.3 |

**Recorridos de mGBA.** De los 374, 222 pasan en español. De los 152 restantes, 125 fallan también en la ROM inglesa, que es idéntica a la de 10.1, y quedan para la estabilización de 10.7. Los otros 27 pasan en inglés y fallan en español, y se revisaron uno a uno:

- 25 esperan leer frases o nombres en inglés.
- `CyclingRoadSaveContinue` pulsa los botones con el ritmo del texto inglés. Con más espera pasa 19 de 19.
- `SummaryNoDynamaxRow` busca los números de las casillas del rótulo inglés «Ability». En pantalla aparece «Habilidad».

No hubo cierres inesperados ni bloqueos atribuibles a la traducción.

No se ejecutó `make check`: usa la compilación inglesa, que no cambia.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `3a089b757210e8f32e275a242d7a95332c68a1535cf2f5650ca49371d5e3c0c6` |
| ELF inglés | `f83f0d6b041e8f9d4eef918fa1ee75de25329281a008f1eacb0a6c2da3b7c9ee` |
| Mapa inglés | `065fa0be402b0b3f30083ac48307250ed6d40a06674985cd3af0100ee26d24fa` |
| ROM española | `db37469c2b195aabe625f0702245b6b446e04b8c2452ba3d573f972e94e0b639` |
| ELF español | `8db671216a2207984916958e23e09559be690b805247c104e7f0cb18677bf769` |
| Mapa español | `7cb004e76589885346d087894914370b4a1a1b62b82c1c8ef5b5ac7b1d05169b` |

## Queda anotado

- **10.3.** Los avisos de los scripts comunes siguen en inglés, por ejemplo el del Repelente o el envío al PC. También el letrero «FRONTIER» del Tránsito Mundial y los textos del Diario de Historia.
- **10.4.** La Torre Entrenador de Kanto usa listas de palabras que ya no forman frases en inglés. Hay que escribir sus frases en ambos idiomas o retirarlas.
- **10.6.** El teclado para poner nombres no tiene Ñ ni vocales con tilde.
- **10.7.** En el Licuabayas, con la caja de Pokécubos llena, aparecen casillas dañadas alrededor del mensaje. Ocurre igual en la ROM inglesa y es anterior a esta fase.

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 tools/localization/check.py --require 10.2
python3 tools/localization/inventory.py --verify-rom pokemonworld.gba
python3 tools/localization/inventory.py --es --verify-rom pokemonworld-es.gba
```

Las ROM no se publican en el repositorio.
