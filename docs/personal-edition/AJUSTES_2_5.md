# Correcciones, dificultad y escalado de la 2.5

> **Actualización de A10.** Los porcentajes vigentes son 10, 20 y 30 % de la EXP original, sin multiplicador final. `ReduceBattleExp` ya no existe. Los resultados y hashes de este informe corresponden a la entrega inicial con ×0,8 en `68ea9bcd`. Véase [la experiencia de la 2.5](EXPERIENCIA.md).

## Resultado por subtarea

Base `c7b8337b` de `sinnoh-2.5-codex`. Se revisaron las implementaciones existentes y las reglas de la 2.5 antes de modificar el código. Los cinco cambios afectan a RF-07, RF-08, RF-11, RF-18 y RF-21, con controles de RF-02 y RF-15. No incluyen fusiones, etiquetas, cambios del equipo de entrenadores ni rediseño de Regio.

| Subtarea | Commit | Resultado verificado |
| --- | --- | --- |
| A01 | `7c7dc5a6` | Solo la presentación de Ari para Franer. «Usa estratagemas complejas para asegurar su victoria.» / «She uses complex tactics to secure victory.» |
| A03 | `a5ebec70` | Regio en la carta regional, el puerto, la compra, el destino, los diálogos y las guías de ambos idiomas. Se mantienen los nombres internos, mapas, precios, condiciones y marcas de propiedad. Las citas y registros históricos conservan su redacción. |
| A05 | `7a4ca591` | Un único salvaje visible en Regio. Espera mínima de 480 fotogramas de campo tras cada aparición efectiva, incluso al cambiar de mapa. |
| A10 | `eda147fc` | Cuatro quintos de la [recompensa final anterior](EXPERIENCIA.md) por destinatario, una vez, truncando y con mínimo de uno si era positiva. Cero permanece en cero. |
| A12 | `e74e0087` | ±30 con los pesos aprobados y los límites no finales intactos. Se mantienen la referencia, las exclusiones y la protección inicial. |
| Regresión | `9b58b4c1` | Pruebas conjuntas de cambios de mapa, equipos iniciales y continuidad de la partida. |

El temporizador anterior de 8 bits reintentaba a los 240 fotogramas si la única plaza estaba ocupada. Con la plaza libre podía volver a 30 o a cero con señuelo. El nuevo contador de 16 bits es independiente del reinicio normal del mapa y del señuelo. Solo avanza durante las actualizaciones de campo aptas en Regio. Ocho segundos es un mínimo aproximado a velocidad normal. Encontrar una casilla válida o liberar la plaza puede llevar más tiempo. No persiste al reiniciar. Se conservan las tablas, la rotación, la pesca y los eventos singulares.

La EXP se reduce después de los multiplicadores, el reparto, los objetos, el ajuste por nivel y el límite de EXP restante. La reducción no se repite al subir varios niveles. No se toca la EXP guardada, el reparto de EV, los IV, la amistad, las estadísticas ni el dinero.

## Auditoría previa de A12 · RF-21

Se revisaron `game/src/wild_scaling.c`, `game/test/battle/wild_scaling.c`, [§10](v3.3/WILD_ENCOUNTERS.md) y [las decisiones de 4.3 y de comienzo de partida](DECISIONS.md) sobre la base `c7b8337b`. La revisión es anterior al cambio de código.

| Etapa permanente | Límites previos | A12 |
| --- | --- | --- |
| Primera no final | 1–15 | 1–15 |
| Segunda no final | 12–35 | 12–35 |
| Segunda final | 12–75 | 1–100 |
| Tercera final | 25–75 | 1–100 |
| Sin evolución | 1–75 | 1–100 |

La clasificación usa las evoluciones permanentes habilitadas, los predecesores y, cuando procede, la forma base de una variante. Los límites de las dos primeras filas prevalecen sobre cualquier sorteo. Para las demás filas se aplica el intervalo general aprobado. Con media 50 una tercera etapa final necesita poder salir tanto a 20 como a 80. Conservar 25–75 impediría ambos resultados.

La referencia sigue siendo la media del equipo activo redondeada al entero más próximo, con los medios hacia arriba. Cuenta a los debilitados. Excluye huevos, huecos, datos inválidos y cajas. Se conserva la alternativa local sin equipo válido. Con media inferior a 12 el techo es la media más la mayor de dos cantidades, 2 o la mitad entera de la media, respetando los límites de la especie. Con media 5 el techo es 7 para una especie sin mínimo superior. La referencia se ajusta al intervalo antes de sortear.

El sorteo previo reserva 2 % al centro, asigna peso 3 a las distancias 1–9 y 2 a 10–20. La distribución A12 conserva el centro, asigna peso 2 a 1–19 y 1 a 20–30 por lado. Suma 2 + 2 × (19 × 2 + 11) = 100. Con recortes, el 98 % se reparte en proporción a los pesos válidos, sin trasladar resultados inválidos al extremo. Con un único nivel se elige ese nivel sin sortear.

El código común se usa en los encuentros ordinarios, brotes, DexNav y los guiones que ya lo invocaban, como Rotom. La Sierpe y la Pirámide conservan `WILD_KEEP_ORIGINAL_LEVEL`. No se cambia qué encuentros entran al escalado ni qué especies se eligen.

## Regresión conjunta

Se compiló en `game/` con `make modern -j8` tras cada cambio de juego. Para español se usó `python3 tools/localization/build_es.py --play -j8`. En mGBA, la selección siguiente pasó **49 de 49 pruebas del juego**. El ejecutor añade 19 comprobaciones propias, 11 aprobadas y 8 fallos esperados. El proceso terminó con código 0, sin fallos imprevistos.

```sh
make check -j8 TEST_SRCS_IN="test/test_runner.c test/test_runner_args.c test/test_runner_battle.c test/rival_profile.c test/private_island.c test/wild_encounter_ow.c test/battle/exp.c test/battle/wild_scaling.c test/save.c"
```

| Pruebas | Resultado | Evidencia |
| --- | --- | --- |
| Perfil | 1/1 | Con otro nombre o género se conserva el perfil original. Estrategia y Pokémon sin cambios. |
| Regio y objetos visibles | 8/8 y 2/2 | Cobro, rechazo, chalet, rotación, límite de uno y 480 fotogramas aunque se reinicie el temporizador ordinario. |
| EXP | 20/20 | 1.000 → 800, 750 → 600 y 500 → 400. Mínimo, cero, reparto, opciones, bonificaciones, exclusiones, EV y subidas de varios niveles. Frente a Shuckle a 20 y 80 con equipo a 50, participante y observador ganaron 52/40 y 1.104/828 respectivamente. |
| Niveles | 6/6 | 49 posiciones por lado y 2 % central. Cinco histogramas de 24.000 sorteos, 19 especies o formas, referencias del 1 al 100, selección de especie y repelente. Raticate, Venusaur y Shuckle llegan a ambos extremos con medias 50 y 70. |
| Guardado | 12/12 | Dos escrituras y recargas desde v16 conservan la propiedad, el chalet, el viaje, la opción ×1,5 y los 125.123 puntos de EXP previos a nivel 50. |

Cuatro pruebas de flash agotaban el tiempo al compartir temporizador con el supervisor. Solo en `test/save.c` se aisló el controlador de flash en el temporizador 3 y se restauró al terminar. En Surf se eligió un equipo de media 5 para distinguir los niveles escalados de los de la tabla local sin ambigüedad.

### Pruebas en las ROM jugables

Se usaron mGBA 0.11.0 con Lua y `test/overworld/NativeRunner.py run`, en partidas desechables. Para los casos v16 se usó una copia de `phase1-1-fixtures/own-v16-story.raw.sav`.

| Escenario | Inglés | Español | Resultado |
| --- | --- | --- | --- |
| PokéNav con Franer, inspección de capturas | 3/3 | 3/3 | Se abrió el perfil de Ari y se revisaron las dos líneas. En la ROM las anchuras son 112/83 px en inglés y 125/120 px en español, con 126 px disponibles. |
| `PrivateIslandPurchase.lua` con `PW_ISLAND_PURCHASE=interest` | 5/5 | 5/5 | Presupuesto de Regio en el puerto, saldo insuficiente, intereses y cobro. |
| `PrivateIslandWild.lua` | 37/37 | 37/37 | 64 muestras por entorno en pradera, cavernas y Surf. Combate al contacto. En la prueba de espera real, el contador pasó de 477 a 474 al cambiar de cavernas a pradera. No hubo sustitución prematura y después volvieron las apariciones. El censo y la prueba de simultaneidad sí aceleran la espera. |
| `AdventuraExperience.lua` | 20/20 | 20/20 | Combates salvajes, entrenador ordinario y líder. Reparto, evolución en reserva, huevo y caja. |
| Mismo escenario con v16 y `PW_EXP_PRIOR_SAVE=1` | 16/16 | — | Guardar y continuar conservó ×2. Se recibieron 31 y 23 puntos. |
| `AdventuraWildScaling.lua` con v16 y `PW_WILD_CASE` | 48/48 | — | `surf` 8, `fishing` 7, `legendary` 6 (Rayquaza fijo a 70), `swarm` 10, `owe` 9 y `dexnav` 8. |
| `IcePathWild.lua` | 23/23 | — | Las cinco plantas conservan sus tablas y el límite de uno. Se observaron 238 fotogramas restantes en la espera de 240. |
| `ChaletRotom.lua` | 45/45 | Siete encuentros en 100 interacciones, nivel inicial protegido, captura y continuidad tras guardar. |

En total, **256 de 256 comprobaciones** en los escenarios Lua del repositorio y 6 de 6 de navegación para la inspección puntual de Ari. En el primer pase del chalet, Lapras perdió ante Rotom de nivel 75 al tratar de huir. La prueba `a921969f` separa la identidad y el nivel del resultado de la huida. El Lapras de prueba lleva Bola Humo para poder completar el muestreo.

### Controles adicionales

- `tools/localization/check.py` y `widths.py` pasaron con todos los textos resueltos y cero desbordamientos. En ambas ROM se cotejaron las cadenas de Ari y de Regio, las opciones de compra y los cuatro diálogos del puerto. No aparecen los antiguos nombres visibles.
- `VerifyPrivateIsland.py` pasó los controles de acceso, mapas, trayectos y encuentros. `AuditGenerationCap.py` y `AuditPokedex.py --require-complete` confirmaron 479 entradas y 475/475 obligatorias alcanzables.
- `tools/verify_arceus_exclusion.py` en inglés y con `--es` confirmó siete familias desactivadas, 27 registros vacíos y cero referencias en los datos y textos comprobados.
- `SavePatch.py` pasó la comprobación de estructura y 92/92 cotejos con el binario. Tras continuar y guardar, la partida de prueba v16 se leyó como v17 con las dos ranuras válidas, 14/14 sectores por ranura y suma regional correcta.

## Memoria y artefactos locales

Medidas del enlazador en bytes. Las dos imágenes finales ocupan 33.554.432 B con el relleno de cartucho.

| Recurso | Base | Final | Variación |
| --- | ---: | ---: | ---: |
| ROM inglesa | 22.930.600 | 22.930.600 | 0 |
| ROM española | 23.024.144 | 23.024.152 | +8 |
| EWRAM, ambos idiomas | 240.024 | 240.028 | +4 |
| IWRAM, ambos idiomas | 28.228 | 28.228 | 0 |
| SaveBlock1 | 15.124 | 15.124 | 0 |
| SaveBlock2 | 3.924 | 3.924 | 0 |
| SaveBlock3 | 1.408 | 1.408 | 0 |
| PokemonStorage | 34.144 | 34.144 | 0 |

La ROM inglesa ocupó sucesivamente 22.930.664, 22.930.608, 22.930.680, 22.930.704 y 22.930.600 B tras A01, A03, A05, A10 y A12. El incremento de EWRAM aparece en A05. Se conserva el formato v17 sin campos nuevos.

### SHA-256

Rutas relativas a `game/`. Los binarios, mapas de enlace, partidas y capturas no se incluyen en el repositorio.

```text
1066cfc9a651b3c7287c2b8e575bda2e5d97bf9ad194bbd9ff3aa9d7d7175754  adventuramundi.gba
bb0740294ecf36a7ca18210579cb08991d835c478ebeb1ce548a2ae14a197a70  adventuramundi.elf
777f7cb5299884dc545131457b32c38dc0b2b4528902e530ad11183c194cd4a4  adventuramundi.map
422bd15323cab4f84faccb039b6139f2df50b1a698b11a52f04ed694ebe36805  adventuramundi-es-play.gba
1508a2f106ef98a663b5cac6219d7bdfdf0f2f855f3f2e60df1ad32c2f18e69e  build/es/adventuramundi-es-play.elf
4e579e072b466053709e4f860da957be14e0c1e593d27e7116bdf9cebbc0ec20  build/es/adventuramundi-es-play.map
09a50e43de2fa97c78a7fb61ae221a7ae52bf55defaf001aa4312407adbfeb38  adventuramundi-test.elf
4d1b20037bd3143b0759fa347a69fd295f9d746d9874d1a4044f6f90c1b4a158  adventuramundi-test-headless.elf
```

## Integración pendiente

La EXP y los niveles usan los recorridos comunes de Hoenn, Johto y Kanto. Sinnoh heredará el comportamiento cuando sus mapas y combates usen esas mismas funciones. CL-3 y CL-4 no constan como terminados en [la guía](SINNOH.md). Hay que verificar las rutas reales de Sinnoh y las excepciones de sus guiones al integrarlas. No se inició la ola 2. La regresión es dirigida y no mide la duración de una campaña completa ni el nivel alcanzado al llegar a cada gimnasio.

## Archivos modificados

Diferencia de la entrega frente a `c7b8337b`, incluido este informe.

```text
docs/personal-edition/AJUSTES_2_5.md
docs/personal-edition/ARCHITECTURE.md
docs/personal-edition/BUILD.md
docs/personal-edition/CHANGELOG.md
docs/personal-edition/CUARTA_GENERACION.md
docs/personal-edition/DECISIONS.md
docs/personal-edition/EXPERIENCIA.md
docs/personal-edition/ISLA_PRIVADA.md
docs/personal-edition/MEMORY_BUDGET.md
docs/personal-edition/PROJECT_STATUS.md
docs/personal-edition/ROADMAP.md
docs/personal-edition/SAVE_COMPATIBILITY.md
docs/personal-edition/SINNOH.md
docs/personal-edition/TEST_PLAN.md
docs/personal-edition/sinnoh/isla.md
game/FEATURES.md
game/POKEDEX.md
game/README.md
game/data/maps/LilycoveCity_Harbor/scripts.inc
game/data/text/rival_variant.inc
game/include/wild_scaling.h
game/localization/es/carta_regional.tsv
game/localization/es/comunes.tsv
game/localization/es/hoenn.tsv
game/localization/es/menus.tsv
game/src/battle_script_commands.c
game/src/data/region_map/region_map_sections.json
game/src/pokenav_match_call_data.c
game/src/script_menu.c
game/src/wild_encounter_ow.c
game/src/wild_scaling.c
game/test/battle/exp.c
game/test/battle/wild_scaling.c
game/test/overworld/GenLuaSymbols.py
game/test/overworld/lua/AdventuraExperience.lua
game/test/overworld/lua/AdventuraWildScaling.lua
game/test/overworld/lua/ChaletRotom.lua
game/test/overworld/lua/IcePathWild.lua
game/test/overworld/lua/PrivateIslandWild.lua
game/test/private_island.c
game/test/rival_profile.c
game/test/save.c
game/tools/localization/glossary.tsv
```
