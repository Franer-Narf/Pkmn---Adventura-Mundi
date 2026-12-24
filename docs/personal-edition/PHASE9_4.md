# 9.4 — Personalización del protagonista

La base de implementación es `main` en `8d3a795d` (`adventura-9.2-stable`). 9.3 se eliminó con la retirada del PC remoto. El alcance es RF-14, RF-35 y V32-03: seis apariencias completas (Hoenn, Johto y Kanto para cada género), sin editor modular, con armario doméstico.

## Apariencias y procedencia de los gráficos

Cada apariencia usa los protagonistas originales de su región, con paleta fija.

| Apariencia | Masculina | Femenina | Procedencia |
|---|---|---|---|
| Hoenn | Brendan | May | Gráficos originales de Emerald ya enlazados (`graphics/object_events/pics/people/{brendan,may}`, `TRAINER_PIC_BRENDAN/MAY`). Se retiran las copias recoloreadas de `player_outfits/hoenn`. |
| Johto | Ethan | Lyra | Hojas de Ethan y Lyra de HnS (`PokemonHnS-Development/pokemonHnS`, upstream de Johto) copiadas sin cambios: caminar, correr, Bici Carrera, pesca, Surf, movimiento de campo, buceo, frente y espalda de combate, y paletas. |
| Kanto | Red | Leaf | Hojas FRLG ya presentes (`people/red`, `people/leaf`) y `TRAINER_PIC_RED/LEAF` con sus espaldas de combate. Caminar, correr, Bici Carrera y pesca reutilizan directamente las hojas FRLG. Surf y movimiento de campo reordenan fotogramas FRLG. |

Obras derivadas, por decisión del usuario («Derivarlas de Red/Leaf»), generadas con `tools/player_outfits/build_regional.py`:

| Hoja | Kanto (Red/Leaf) | Johto (Ethan/Lyra) |
|---|---|---|
| Bici Acrobática, figuras | Fotogramas de bici de Red/Leaf desplazados a la posición de cada figura de Emerald | Ethan tenía las figuras vacías y Lyra las de May: se derivan de sus fotogramas de Bici Carrera del mismo modo |
| Regar bayas | Fotograma de pie de Red/Leaf con la regadera y el brazo de Emerald | HnS conservaba las de Brendan/May: se derivan de Ethan/Lyra igual que en Kanto |
| Decorar base secreta | Fotograma lateral de Red/Leaf con el objeto transportado de Emerald | Igual, desde Ethan/Lyra |
| Buceo (sustituido en la v1.8: [ROPA.md](ROPA.md#al-hacer-surf-y-al-bucear)) | Burbuja y cuerpo de Emerald con la cabeza y la gorra de Red/Leaf en la rampa de buceo | Hoja de HnS sin cambios |

Las hojas de referencia están en la galería de hojas (`sprite-sheets-9.4.png`). `CREDITS.md` acredita a HnS por Ethan y Lyra y documenta las derivaciones.

## Cambios funcionales

- **Introducción.** Tras «¿Eres chico o chica?» se abre el selector «CHOOSE YOUR LOOK» con las tres apariencias del género elegido. Arriba/Abajo cambian la vista previa, A confirma y el sprite de Birch se sustituye por el del entrenador elegido. Continúa la introducción normal y la aventura empieza en Hoenn. El selector usa una ventana de 13 × 10 en las teselas que liberan las ventanas de Birch (base `0x6D`, marco `0x170`), sin solaparse con la caja de mensajes SWSH ni con los OBJ.
- **Armario del chalé.** El mueble existente de la habitación de `PrivateIsland_Chalet2F` (1,1) se activa mirando al norte desde (1,2) solo si el chalé es del jugador. No cambian mapa, metatiles ni decoración. Muestra las tres apariencias del género, vista previa, cambio gratuito e ilimitado, B cancela sin cambios y A aplica al instante.
- **Armario del Hub.** Se conserva y usa el mismo selector reducido. Texto: «Changing your look is free!».
- **Retirado.** Cuarto estilo «Original», seis colores por estilo, `palette_swap.c`, `clothing_palettes.h`, las hojas `player_outfits/hoenn` y `review`, el manifiesto y las herramientas de arte del sistema anterior. Ya no hay recoloreado en campo, combate, ficha de entrenador, nombre ni reflejos.
- **Huevo de Latios/Latias** y huevos ordinarios: sin cambios (Latios para chico, Latias para chica, eclosión a 100 pasos válidos).

## Guardado y conversión

Se reutiliza `VAR_PLAYER_PALETTE` (`0x40FC`) con su codificación `estilo × 6 + color`. Las apariencias canónicas son Hoenn = 18, Johto = 12 y Kanto = 6. `NormalizePlayerAppearance` interpreta el valor al leerlo, de forma determinista e idempotente, sin reescribirlo:

| Valor guardado | Apariencia |
|---|---|
| 0–5 (Original) | Hoenn |
| 6–11 (Kanto, cualquier color) | Kanto |
| 12–17 (Johto) | Johto |
| 18–23 (Hoenn) | Hoenn |
| 24 o más (inválido) | Hoenn |

Al elegir en un armario se guarda el valor canónico. Género, nombre, ID e identidad no se tocan. Las constantes `OBJ_EVENT_GFX_HOENN_*` se conservan como alias de Brendan/May para plantillas guardadas. Sin cambios en la estructura: v16/AMND, 128 KiB, offsets, ambos slots y checksums. `gSaveblock2` sigue en `0xFD4` B.

## Validación en mGBA

ROM candidata (`3a089b75…`). Emulador: mGBA headless revisión `669817d0` con el parche del repositorio `test/overworld/mgba/0001-headless-video-buffer-save-and-rtc.patch`. **Control real**: pulsaciones de botones en la intro y los armarios. **Instrumental**: equipo de depuración, combate salvaje por guion, warps por guion y banderas del chalé fijadas.

### Seis apariencias (`PlayerAppearance.lua`, 42 aserciones por caso)

| Caso | Intro (real) | Campo | Combate | Armario chalé: vista previa, cancelar, aplicar (real) | Armario Hub (real) | Kanto/Pallet | Save/Continue | Resultado |
|---|---|---|---|---|---|---|---|---|
| Chico Hoenn | Brendan | Brendan | Espalda Brendan | Sí | Sí | Sí | Sí | 42/42 |
| Chico Johto | Ethan | Ethan | Espalda Ethan | Sí | Sí | Sí | Sí | 42/42 |
| Chico Kanto | Red | Red | Espalda Red | Sí | Sí | Sí | Sí | 42/42 |
| Chica Hoenn | May | May | Espalda May | Sí | Sí | Sí | Sí | 42/42 |
| Chica Johto | Lyra | Lyra | Espalda Lyra | Sí | Sí | Sí | Sí | 42/42 |
| Chica Kanto | Leaf | Leaf | Espalda Leaf | Sí | Sí | Sí | Sí | 42/42 |

Cada caso comprueba la variable, el `graphicsInfo` del jugador, el género, que B en el armario no cambia nada, que A aplica y que la apariencia persiste tras guardar, reiniciar el núcleo y Continuar.

### Otras pruebas

Las seis apariencias, bicis y movimientos de campo se ejecutaron sobre la ROM final. Partidas antiguas, recuperación de slot, huevo inicial y `HoennStart` se ejecutaron sobre el candidato anterior, cuyo código es idéntico: la única diferencia son las hojas derivadas de Johto (figuras de Bici Acrobática, regar y decorar).

| Prueba | Tipo | Resultado |
|---|---|---|
| Partidas antiguas: valores 0, 3, 6, 9, 12, 17, 18, 23, 24 y 65535 (`AppearanceLegacy.lua`) | Fixture + Continuar real | 10/10 casos, 30/30 aserciones; el valor guardado no se reescribe |
| Recuperación del slot anterior (slot nuevo con sector dañado) | Fixture + Continuar real | 3/3; carga el slot anterior con su apariencia (Kanto) |
| Bicis Carrera/Acrobática, `AdventuraBikes.lua` con Hoenn, Johto y Kanto de ambos géneros | Instrumental | 6/6 casos, 82/82 cada uno |
| Movimientos de campo, `AdventuraFieldAbilities.lua`, mismos seis | Instrumental | 6/6 casos, 37/37 cada uno |
| Huevo inicial chico/chica (`AdventuraStarterEgg`) y 100 pasos (`AdventuraStarterEggSteps`) | Instrumental | 10/10, 11/11 y 12/12 |
| Exclusión de Arceus y sus 17 formas (`verify_arceus_exclusion.py`) | Estática | Superada |
| `ValidateScripts`, `ValidateMetatileBounds` | Estática | Superadas, sin cambios respecto a la base |

### Pendiente o con incidencia

- **No capturado en mGBA:** Surf, buceo, pesca, regar, decorar, Vuelo, ficha de entrenador, día/noche/clima y convivencia explícita con el seguidor y los seis Pokémon de parcela. Los gráficos de esas poses están en la galería de hojas, pero el juego no se ha observado ejecutándolas. Quedan para 9.5 o validación manual.
- **`HoennStart`** 16/17 y **`HoennStartFemale`** 19/20: falla solo «la madre lleva al jugador a casa» dentro de 35 pulsaciones de B. Las comprobaciones posteriores llegan al mapa 1/0 y la historia avanza. Con la ROM base pasan 17/17. Se atribuye a la ventana de tiempo de la suite por el paso añadido en la intro. No se declara superada.
- **Suites obsoletas** del sistema de 24 combinaciones o que arrancan en el Hub: `OutfitPickerStress`, `HubWardrobeSprite`, `OutfitTransitionMash`, `PromptSafetyEvIv`, `NewGameOverSave`. `HubWardrobeSprite` falla también con la ROM base.
- `ValidateMapEvents` mantiene dos errores previos `CROSS-REGION-STATE` (`VAR_WORLD_CHAMPIONSHIP_PRIZES`, `VAR_DIFFICULTY`), ajenos a 9.4.
- **Nota visual.** Con la apariencia Kanto masculina, Red del Monte Plateado comparte aspecto con el jugador. Con Hoenn, el rival Brendan/May se ve como en Emerald.

## Recursos y hashes

Medido con GNU Arm GCC 13.2.1 de Ubuntu. El proyecto usa 14.2.1, así que tamaños y hashes no son comparables con 9.2. La base se recompiló con la misma cadena.

| Recurso | Base 9.2 (misma cadena) | 9.4 | Diferencia |
|---|---|---|---|
| ROM enlazada (`__rom_end`) | 23.191.116 B | 23.041.524 B | −149.592 B |
| EWRAM | 239.556 B | 239.556 B | 0 |
| IWRAM | 28.216 B | 28.216 B | 0 |
| SaveBlock2 | 4.052 B (`0xFD4`) | 4.052 B | 0 |
| Tiles de ventana del selector | 504 | 130 | −374 |
| Tiles OBJ del jugador | 16 × 32 / 32 × 32 | igual | 0 |
| Paletas | 1 ranura de jugador | igual; Kanto comparte `PlayerFrlg` | 0 |

| Artefacto | SHA-256 |
|---|---|
| ROM | `3a089b757210e8f32e275a242d7a95332c68a1535cf2f5650ca49371d5e3c0c6` |
| ELF | `f83f0d6b041e8f9d4eef918fa1ee75de25329281a008f1eacb0a6c2da3b7c9ee` |
| Mapa | `065fa0be402b0b3f30083ac48307250ed6d40a06674985cd3af0100ee26d24fa` |

## Reproducción

```sh
cd game
python3 tools/player_outfits/build_regional.py      # hojas derivadas
make modern -j8
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf \
  --symbols test/overworld/lua/symbols.lua --out .cache/phase9-4/bundle
python3 test/overworld/MakeAppearanceFixtures.py .cache/phase9-4/fixtures
for g in 0 1; do for l in 0 1 2; do
  python3 test/overworld/NativeRunner.py run test/overworld/lua/PlayerAppearance.lua \
    --bundle .cache/phase9-4/bundle --out .cache/phase9-4/final --timeout 800 \
    --case-name PA_${g}_${l} --env PW_GENDER=$g --env PW_LOOK=$l
done; done
for v in 0 3 6 9 12 17 18 23 24 65535; do
  python3 test/overworld/NativeRunner.py run test/overworld/lua/AppearanceLegacy.lua pokemonworld.gba \
    .cache/phase9-4/fixtures/legacy-$v.sav --bundle .cache/phase9-4/bundle --out .cache/phase9-4/legacy \
    --case-name L_legacy-$v --env PW_RAW=$v
done
```

`PW_EXPECT` toma por defecto la apariencia normalizada. `slot-fallback.sav` usa `PW_RAW=6`. Los guardados y capturas quedan en `.cache` y no se versionan.

## Aprobación

Galería y cambios gráficos aprobados por el usuario el 21-12-2026. Publicada como `adventura-9.4-stable`.

## Trazabilidad

| Requisito | Cumplimiento |
|---|---|
| RF-14 | Seis apariencias, Hoenn, Johto y Kanto por género, elegidas en la intro y cambiables en casa |
| RF-35 | Sin ropa, pelo, colores ni accesorios modulares; paleta fija por apariencia |
| V32-03 | Seis apariencias completas, sin editor modular, armario doméstico en el chalé y el mismo selector en el Hub |
