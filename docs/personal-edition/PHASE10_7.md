# 10.7 — Estabilización técnica y cambio de nombre

El juego se llama Adventura Mundi en las dos ROM, en sus archivos y en el repositorio. Los recorridos de mGBA que fallaban en las dos ROM están resueltos o retirados con su motivo, y la validación en el ordenador pasa entera.

## Decisiones de Franer

- Autorización: «Confirmo.», a la pregunta «¿Autorizas la 10.7? Incluye el cambio de nombre a Adventura Mundi y los fallos técnicos pendientes.»
- Logotipo de la portada: «B. Dos líneas». Se puede retocar si al jugar no convence.

## Cambio de nombre

| Dónde | Qué cambia |
|---|---|
| Las dos ROM | Logotipo de la portada, cabecera del menú principal, página de bienvenida, avisos de partida incompatible y título interno |
| Archivos | `adventuramundi.gba` y `adventuramundi-es.gba`, con sus ELF y mapas |
| Repositorio | README, instalación, características, créditos, imágenes, herramientas y pruebas |

**La partida hay que renombrarla una vez.** El emulador la busca por el nombre de la ROM: `pokemonworld.sav` pasa a ser `adventuramundi.sav`, y `pokemonworld-es.sav` pasa a ser `adventuramundi-es.sav`. El contenido no cambia.

«Pokémon World» se conserva en los créditos y enlaces al proyecto original, en los informes de fases cerradas y en los registros. La página de bienvenida dice que el juego se basa en Pokémon World, de David Ayers. Tránsito Mundial y el Campeonato Mundial no cambian.

## Fallos del juego corregidos

Todos afectaban a las dos ROM.

| Fallo | Arreglo |
|---|---|
| Mezclabayas: el marco de los textos se dibujaba con piezas de otra pantalla al llegar desde la Mochila | Las ventanas se crean antes de cargar los marcos (`berry_blender.c`) |
| De día, las ventanas de algunos edificios se veían encendidas | El día usa los colores propios de cada edificio (`overworld.c`) |
| Un combate sin segundo rival, o contra un rival especial, consultaba un entrenador que no existe | Se comprueba antes de consultar la tabla (`battle_util.c`) |
| Interior del chalet: faltaba declarar seis de sus paletas | Declaradas las trece (`graphics.h`) |

Además, la ROM inglesa ya no contiene textos en español: se han traducido los 8 diálogos de Isla Privada en el puerto de Ciudad Calagua y 4 rótulos. El aviso de ronda de las copas se acorta para que quepa en su cuadro.

## Recorridos de mGBA

En 10.2 había 125 recorridos que fallaban en las dos ROM. Casi todos comprobaban reglas que Adventura Mundi ha cambiado: niveles según el equipo, MO por especie y medalla, equipo único para las tres regiones, reloj por tiempo jugado y Pokémon visibles.

- **Adaptados** a esas reglas, sin tocar lo que cada uno comprueba.
- **Retirados de la lista obligatoria** los que probaban funciones eliminadas. Siguen en el repositorio como manuales: HubPassReCross, RegionalTravel, RegionalTravelBoundaries, RegionalTravelStorage, RegionalRecallMail, GateRecallStress, GateRecallTrades, ArtisanCaveDeparture, KantoGateRivalBattleViaJohto, WorldChampionshipStress, WorldChampionshipFinal y PokegearKeepsHoennPokenav. Sus sustitutos son GlobalTeam*, AdventuraRegionalEntry, AdventuraRegionalReturn y los recorridos de la Fase 8.
- **Añadidos** a la lista 63 recorridos propios que hasta ahora se ejecutaban a mano.

La lista queda en 402 obligatorios y 43 manuales. De los manuales, los de banco, chalet, Isla Privada, bases secretas y apariencias necesitan partidas de su propia fase, que no están en el repositorio. No se han repetido aquí.

**ROM inglesa:** los 402 obligatorios pasan.

**ROM española:** los mismos 402, escritos para la inglesa, dan 317 superados a la primera y 85 fallos. Se han revisado los 85:

- **21 dependían del azar o de esperas demasiado cortas** para los diálogos españoles, que son más largos. Se ajusta la espera o el número de intentos, y ya pasan los 21.
- **64 buscan frases inglesas** en pantalla o las usan para saber qué botón pulsar, así que en español no sirven como prueba. Esas mismas escenas pasan con la ROM inglesa, que comparte el código, y sus textos españoles están cubiertos por el inventario, los anchos y las comprobaciones de 10.2 a 10.5. No se han traducido los 64 recorridos.

Ninguno de los 85 ha destapado un fallo del juego. Los recorridos ajustados se han repetido también en la ROM inglesa.

## Kanto después de la Liga

Un jugador automático completa Kanto con la ROM inglesa final, en una sola partida nueva y sin repetir ningún tramo: **185/185 comprobaciones, 118 tramos**, 191 combates contra entrenadores y 231 contra Pokémon salvajes.

Recorre la historia hasta la Liga, las Islas Sete y lo que viene después: revanchas de los ocho gimnasios, segunda Liga, Cueva Celeste con Mewtwo, Moltres, Ruinas Sete, Cueva Cambiante, Deoxys, Ho-Oh y Lugia. Es la primera vez que este recorrido termina en Adventura Mundi. Antes esperaba niveles fijos, y aquí los rivales se ajustan al equipo.

Es una prueba técnica, no una medida de dificultad. El jugador automático lleva tres Pokémon de nivel 100 añadidos con el menú de depuración, se cura con ese menú, empieza con la Liga de Hoenn y media Pokédex ya concedidas y pelea las revanchas con sus estadísticas al máximo. Con la ROM española no se ha repetido; Kanto se completó con ella en 10.4 y 10.6.

## Pruebas generales

`make check` termina por primera vez desde la Fase 0. Antes se bloqueaba en `Front anims work` hasta agotar la memoria.

| Resultado | Pruebas |
|---|---|
| Superadas | 5.265 |
| Fallos esperados, anotados en el motor original | 9 |
| Fallos provocados a propósito para probar el propio sistema | 8 |
| Títulos sin prueba escrita, del motor original | 594 |
| Fallos inesperados | 0 |

- **El bloqueo era de la prueba.** Una aparición brillante genera una noticia en la televisión con el nombre de quien juega, y la prueba no ponía nombre. En una partida real siempre lo hay. Con el nombre puesto, `Front anims work` pasa sus 97 casos.
- **Viajes entre regiones.** 16 pruebas comprobaban los equipos separados por región, que ya no existen, y se retiran. Las demás se adaptan al requisito de la Liga de Hoenn y pasan.
- **Buscapelea.** La prueba de cargas y revanchas se reescribe para las tres regiones, porque la anterior usaba una función eliminada.

Las pruebas se ejecutaron fichero a fichero para repartir la memoria. El conjunto es el mismo que el de `make check`.

## Máximos

| Recurso | ROM inglesa | ROM española | Límite |
|---|---|---|---|
| ROM | 23.038.970 B | 23.151.891 B | 33.554.432 B |
| EWRAM | 239.556 B | 239.556 B | 262.144 B |
| IWRAM | 28.216 B | 28.216 B | 32.768 B |
| Guardado | 131.072 B | 131.072 B | 131.072 B |

Los máximos en marcha salen de recorrer el juego con un medidor que solo lee la memoria, una muestra cada 20 fotogramas. En la ROM española cubre unos 370 recorridos; en la inglesa, los 25 más exigentes.

| Recurso en marcha | ROM inglesa | ROM española | Límite | Dónde se alcanza |
|---|---|---|---|---|
| Memoria dinámica (`gHeap`) | 101.972 B | 108.780 B | 116.224 B | Animaciones de ataques en combate (`BattleBgMoveAnims`) |
| Pila | 2.524 B | 2.520 B | unos 4.100 B | Texto instantáneo (`InstantTextStress`) y DexNav |
| VRAM de sprites | 1.014 bloques | 1.014 bloques | 1.024 | Remolinos de Johto (`JohtoWhirlpool`) |
| Sprites a la vez | 64 | 64 | 64 | Frente Batalla y combates |
| Paletas de sprites | 16 | 16 | 16 | Título, regiones y Frente Batalla |
| Tareas | 10 | 10 | 16 | Combates individuales |

La diferencia de memoria dinámica se debe a qué combates salieron en cada pasada, no al idioma: el margen que debe tomarse es el de 108.780 B.

Hay tres recursos al límite en alguna escena: sprites, paletas y VRAM de sprites. El motor ya prevé esa situación y omite lo que no cabe; ningún recorrido se ha bloqueado por ello. Una ampliación que añada gráficos a esas escenas tendrá que medirlas de nuevo. No se ha medido la VRAM de fondos, y una muestra cada 20 fotogramas puede perderse un pico muy breve.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `check.py` con 10.2, 10.3, 10.4 y 10.5 exigidas | PASS, 0 infracciones |
| `widths.py` | PASS, 0 líneas fuera del cuadro |
| `inventory.py --es --verify-rom` | PASS, 0 textos fuera del inventario |
| `verify_arceus_exclusion.py`, en las dos ROM | PASS |
| `SpanishKeyboard.lua`, en la ROM española | 7/7 |
| Partida inglesa → española → inglesa, y al revés | Equipo, objetos, flags, dinero, nombre, posición y versión 16/AMND iguales en cada paso |
| `test/validate-host.py` | 44/44; en 10.6 eran 33/44 |

Entre los 11 fallos de `validate-host.py` estaban los 2 avisos `CROSS-REGION-STATE`. Señalaban los premios pendientes del Mundial, que son comunes a las tres regiones a propósito. La validación recoge ahora ese motivo.

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa | `4b2d95a9e4c19666522f54561ef857638154cf029739e1f516e02de1c575aa8f` |
| ELF inglés | `4d71ddeb5e9c7e2fa09ef1470afbf925488f7eb58da005c46a8f58319a93ed67` |
| Mapa inglés | `a8a72a1835862999bde22f0d4e031407f109a533ca1519583ba4683b46d6f019` |
| ROM española | `3d9022fde6981a4e4ce41045bf0f4db6060e8918401e14aa4234c619b47ca729` |
| ELF español | `929cf0afc759383d4e16ad98e2d30e62c259ba5b28e6ae4194c90245628d1613` |
| Mapa español | `e071a1cbe3a3df0f6e7408d5f376629fd02b95c387fe77b9bd1aa0c49b492853` |

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 tools/localization/check.py --require 10.2 --require 10.3 --require 10.4 --require 10.5
python3 test/validate-host.py
bash test/overworld/run-all.sh adventuramundi.gba --profile full
python3 test/overworld/johto-playthrough/run.py --campaign kanto --sevii --postgame
make check -j4
```

Con `PW_RESOURCES=1`, cada recorrido anota sus máximos de memoria (`test/overworld/lua/resource_peaks.lua`).

Las ROM no se publican en el repositorio.
