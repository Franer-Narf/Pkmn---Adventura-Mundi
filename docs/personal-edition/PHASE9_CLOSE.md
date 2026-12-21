# 9.5 — Cierre de la Fase 9

La Fase 9 queda acreditada en alcance dirigido. La regresión parte de `adventura-9.4-stable` (`c40c3d87`) y conserva byte por byte su ROM, ELF y mapa de enlace. El cierre añade pruebas, ajustes de oráculos de prueba y documentación. No cambia código del juego, datos, gráficos ni el formato de guardado.

| Subtarea | Resultado y trazabilidad |
|---|---|
| 9.1 | O-12, P-01 y V32-13. Censo de 430 entradas nacionales, corte internacional 107/214 e interfaces existentes. [Censo](PHASE9_1.md) |
| 9.2 | O-12. 426 de 426 entradas obligatorias y los cuatro singulares opcionales obtenibles en solitario, con Jirachi nocturno en Isla Privada. [Informe](PHASE9_2.md) |
| 9.3 | Eliminada. El PC remoto se retiró para preservar la dificultad, la exploración y la inmersión. RF-34 queda retirado, O-11 sustituida y D-11 cerrada. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto) |
| 9.4 | RF-14, RF-35 y V32-03. Seis apariencias regionales, selector en la intro y armarios del chalé y del Hub. [Informe](PHASE9_4.md) |
| 9.5 | Regresión integrada. Cubre las poses y situaciones que 9.4 dejó sin observar y repite en la misma ROM las pruebas de 9.1, 9.2 y 9.4. |

## Las seis apariencias en todas las poses

`lib.lua` admite `PW_APPEARANCE=<género>:<apariencia>`, con género 0 o 1 y apariencia 0 Hoenn, 1 Johto o 2 Kanto. Al arrancar, fija el género y `VAR_PLAYER_PALETTE` y recarga el mapa en la misma casilla. Después, cada cuatro fotogramas de campo comprueba que el `graphicsId` del jugador pertenece a las nueve poses de esa apariencia. Al terminar, cada suite añade esa comprobación y la de que el género y la apariencia no han cambiado. Una mutación de control que esperaba la apariencia siguiente falló las 837 muestras y las ocho comprobaciones de paleta. Así se confirma que la vigilancia detecta un sprite o una paleta equivocados.

Con ese modo se ejecutaron diez suites con las seis apariencias. Las 60 ejecuciones pasan y suman **3.427/3.427** comprobaciones.

| Suite | Por apariencia | Cobertura |
|---|---:|---|
| `WaterFieldMoves` | 74 | Surf diez veces con acompañante, Cascada en las tres regiones, Buceo y emersión |
| `FishingAcrossRegions` | 159–178 | Cañas Vieja, Buena y Súper en las tres regiones, pesca surfeando |
| `SecretBaseMoveStress` | 28 | Tres bases secretas. La colocación de una decoración dibuja la pose de decorar de la apariencia |
| `AdventuraBikes` | 84 | Bicis Carrera y Acrobática |
| `AdventuraFlyDestinations` | 50 | Vuelo tradicional, aterrizajes, Guardar y Continuar |
| `AdventuraFieldAbilities` | 39 | Movimientos de campo, Excavar, Teletransporte y Dulce Aroma |
| `Phase9Appearance` (nueva) | 38 | Paleta de campo dentro y fuera, de día, de noche, con lluvia y con nieve. Ficha de entrenador. Armario con acompañante. Puertas reales |
| `PrivateGardenParty` (`teams`) | 25 | Uno a seis residentes en la parcela, menú del equipo y acompañante restaurado |
| `PrivateGardenParty` (`stress`) | 21 | Seis residentes grandes que pasean de día y de noche con lluvia |
| `PrivateGardenCrops` (`plots`) | 50 | Plantar y regar con la Regadera, crecimiento y cosecha en los 28 bancales |

Las seis apariencias recorrieron sus nueve poses: normal, Bici Carrera, Bici Acrobática, Surf, movimiento de campo, pesca, riego, buceo y decoración. Hubo entre 42.927 y 50.838 muestras por apariencia. La pose de decorar se comprueba en el sprite de la cámara de colocación, que es un objeto aparte del jugador.

`Phase9Appearance` compara la paleta cargada del jugador con la paleta de la apariencia en la ROM y comprueba su etiqueta. También verifica que la ficha de entrenador usa la paleta del retrato de la apariencia. El cambio en el armario aplica la nueva paleta al instante, y el acompañante conserva su especie y su objeto tras cambiar de apariencia y volver a la anterior. El reloj de tiempo jugado alterna día y noche con el tinte visible, y la lluvia y la nieve no alteran la paleta base.

### Partidas de prueba

La partida residencial de 6.9 y la de competición de 8.2 solo existían en la caché de una estación anterior. `Phase9Fixtures.lua` reconstruye tres puntos de partida a partir de la partida versionada `own-v16-story.raw.sav`:

| Partida | SHA-256 (131.072 B) | Preparación instrumental | Con entrada real |
|---|---|---|---|
| Chalé (2,8) | `85b22d28…0fc8900` | Banderas de isla, chalé y menú POKÉMON; teletransporte | Guardar |
| Huerto (10,4) | `c07158c5…4b568e0` | Igual que la anterior | Puerta norte y Guardar |
| Hub (7,8) | `e39a298f…b2e2a9d0` | Bandera del menú POKÉMON, equipo del menú de depuración; teletransporte | Guardar |

### Guardado

`VerifyPhase9Save.py` leyó el guardado que dejó `AdventuraFlyDestinations` en las seis apariencias. Cada slot tiene 14/14 sectores, v16, AMND y checksum regional válido. La generación nueva conserva el género y el valor canónico (18, 12 o 6). Al dañar el sector de la variable en la generación nueva, se recupera íntegra la anterior. El tamaño físico se mantiene en 131.072 B.

## Regresión de 9.1, 9.2 y 9.4 en la ROM de cierre

| Prueba | Resultado | Partida |
|---|---:|---|
| `PlayerAppearance`, seis casos con control real en la intro y los armarios | 252/252 | Nueva |
| `AppearanceLegacy`, valores 0, 3, 6, 9, 12, 17, 18, 23, 24 y 65535 | 30/30 | 9.4 |
| `AppearanceLegacy`, slot anterior tras dañar el reciente (Kanto) | 3/3 | 9.4 |
| `AdventuraStarterEgg`, chico y chica | 11/11 y 10/10 | Nueva |
| `AdventuraStarterEggSteps`, chico y chica, eclosión a los 100 pasos | 12/12 y 12/12 | Nueva |
| `HoennStart`, `HoennStartFemale` y `HoennStarter` | 17/17, 20/20 y 45/45 | Nueva |
| `HoennInternational`, corte 107/214 y ferri | 33/33 | Nueva |
| `PrivateIslandJirachi` | 23/23 | Chalé |
| `HeldItemTradeEvolution`, rutas de 9.2 y regionales | 76/76 y 40/40 | Hub |
| `LegendWorldGuards`, completo y Celebi, Sirfetch'd, Isla Suprema e Isla del Sur | 65/65, 6/6, 4/4, 8/8 y 9/9 | Hub |
| `RoamerContinue`, reintento | 6/6 | Hub |
| `PokedexAreaAfterBattle`, normal y hábitat de colección | 14/14 y 3/3 | Hub |
| `JohtoGiftReceipts`, `SpecialDexFormsNav`, `CatchSwapMailHolder` | 30/30, 12/12 y 14/14 | Hub |
| `NormaTangelaTrade`, `PokeblockFeedScene`, `Route41SurfArrival` | 9/9, 30/30 y 15/15 | Hub |
| `BankPC`, modo `services` | 14/14 | `own-v16-story` |

Las pruebas estáticas sobre el mismo árbol dan estos resultados:

- `AuditPokedex.py --require-complete` reproduce el censo de 9.2: 447 identificadores, 430 entradas y 426/426 obligatorias.
- `hoenn_dex_reachability.py`: 214 y 107.
- `AuditLegends.py --check`: 0 pendientes.
- `AuditWaterEncounters.py`: 83/83.
- `ValidateDeadEvoItems.py`, `ValidateEvoRoutes.py` y `ValidateScripts.py` superados.
- `ValidateMetatileBounds.py` sin hallazgos nuevos.
- `VerifyPrivateIsland.py` superado.
- ABI 85/85, constantes 26/26 y exclusión de Arceus con sus 17 formas.
- `ValidateMapEvents.py` mantiene los dos errores `CROSS-REGION-STATE` anteriores a la fase.
- `test/validate-host.py` da 33/44, con los mismos 11 fallos que la base 9.2 compilada en esta sesión. Entre ellos está el inventario de casos, que no clasifica las suites propias de Adventura.

## Hallazgos y ajustes

Ningún hallazgo afecta al juego. Los ajustes corrigen expectativas de prueba que no reflejaban el comportamiento aprobado:

- **HoennStart.** Se identificó la causa del 16/17 de 9.4. Con el selector de apariencia, los pulsos de arranque de la suite llegan a un nombre predefinido (EASTON) en lugar de escribir «A». Los diálogos de la madre incluyen el nombre y necesitan 36 pulsaciones de B a velocidad media, frente a 34 en 9.2 (compilada y medida en esta sesión). El límite de las tres suites de Hoenn pasa de 35 a 60. El criterio de llegada a casa no cambia.
- **Vuelo a Villa Raíz.** Una jugadora aterriza ante la casa de May (14,9), como indican `region_map.c` y `heal_locations.h`. La suite solo esperaba la casa de Brendan.
- **Pesca en Ciudad Carmín.** La tabla de la Súper Caña incluye Shellder y Psyduck. El oráculo de la suite no los listaba. Además, la suite acepta `PW_CASE_NAME`.
- **Paseo de los seis residentes.** Al recargar el mapa en el modo forzado, Lugia dio su primer paso a los 729 fotogramas, cuando la ventana era de 720. La ventana pasa a 1.440 fotogramas y el registro anota el primer paso de cada residente.
- **Armario en `VerifyPrivateIsland.py`.** El comprobador incluye el evento del armario que añadió 9.4 en (1,1). Confirma que los bloques del dormitorio no cambian.
- **Reproducción de 9.4.** `AppearanceLegacy` necesita `PW_EXPECT` explícito (0 Hoenn, 1 Johto, 2 Kanto). No toma por defecto la apariencia normalizada. Las partidas `female-*` de `MakeAppearanceFixtures.py` solo cambian el byte de género. Su objeto guardado sigue siendo el de Brendan, de modo que Continuar muestra la variante masculina. Una partida femenina real guarda el objeto de May. La ruta femenina con Guardar y Continuar se acredita en la matriz anterior y en `PlayerAppearance`.

## No repetido o no reproducible aquí

- `CollectionEncounters` necesita una partida con DexNav registrado. La partida de competición de 8.2 no está disponible.
- `PrivateChaletServices` (`main`) necesita la partida de 6.6 con seis Pokémon en el dormitorio.
- `RoamerContinue` completo necesita un Jolteon de nivel 100 de esa partida. El reintento pasa 6/6.
- `VerifyPrivateGarden.py` compara con la etiqueta local `adventura-7.1-parcela-revision-WIP`, que no está en el remoto.

Las campañas completas, la suite general y los máximos dinámicos globales siguen fuera del cierre dirigido, como en fases anteriores.

## Recursos y hashes

Se compiló con GNU Arm GCC 13.2.1 de Ubuntu, la misma cadena de 9.4. La ROM, el ELF y el mapa coinciden byte a byte con 9.4, por lo que ROM, EWRAM, IWRAM, SaveBlock2, VRAM, OBJ y paletas no cambian.

| Artefacto | SHA-256 |
|---|---|
| ROM | `3a089b757210e8f32e275a242d7a95332c68a1535cf2f5650ca49371d5e3c0c6` |
| ELF | `f83f0d6b041e8f9d4eef918fa1ee75de25329281a008f1eacb0a6c2da3b7c9ee` |
| Mapa | `065fa0be402b0b3f30083ac48307250ed6d40a06674985cd3af0100ee26d24fa` |

En un entorno sin acceso a lua.org, mGBA se compiló con la revisión `669817d0` y el parche del repositorio. Se usó Lua 5.4.6 de Ubuntu en lugar del Lua 5.4.8 fijado por `bootstrap.py`.

## Reproducción

Desde `game/`, con `MGBA_HEADLESS` apuntando al mGBA parcheado:

```sh
make modern -j4
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
b=.cache/phase9-5/bundle
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf \
  --symbols test/overworld/lua/symbols.lua --out "$b"
own=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
for m in chalet garden hub; do
  python3 test/overworld/NativeRunner.py run test/overworld/lua/Phase9Fixtures.lua "$b/pokemonworld.gba" "$own" \
    --bundle "$b" --out .cache/phase9-5/fix --case-name "fix-$m" --env "PW_FIXTURE=$m"
  dd if="$(ls -d .cache/phase9-5/fix/fix-$m-*)/emulator/Verify1.sav" of=".cache/phase9-5/$m.raw.sav" bs=131072 count=1
done
run() { # look suite save [env] [tag]
  python3 test/overworld/NativeRunner.py run "test/overworld/lua/$2.lua" ${3:+"$b/pokemonworld.gba" "$3"} \
    --bundle "$b" --out .cache/phase9-5/final --timeout 900 --case-name "$2${5:+-$5}_${1/:/_}" \
    --env "PW_APPEARANCE=$1" ${4:+--env "$4"}
}
for l in 0:0 0:1 0:2 1:0 1:1 1:2; do
  for s in WaterFieldMoves FishingAcrossRegions SecretBaseMoveStress; do run $l $s; done
  for s in AdventuraBikes AdventuraFlyDestinations AdventuraFieldAbilities; do run $l $s "$own"; done
  run $l Phase9Appearance .cache/phase9-5/chalet.raw.sav
  run $l PrivateGardenParty .cache/phase9-5/chalet.raw.sav PW_GARDEN_PARTY_CASE=teams teams
  run $l PrivateGardenParty .cache/phase9-5/chalet.raw.sav PW_GARDEN_PARTY_CASE=stress stress
  run $l PrivateGardenCrops .cache/phase9-5/garden.raw.sav PW_GARDEN_CROPS_CASE=plots plots
done
python3 test/overworld/VerifyPhase9Save.py \
  "$(ls -d .cache/phase9-5/final/AdventuraFlyDestinations_1_1-*)/emulator/Verify1.sav" \
  --gender 1 --look 12 --damaged-copy .cache/phase9-5/damaged.sav
```

Las pruebas de la regresión 9.1, 9.2 y 9.4 usan los comandos de sus informes y las partidas de la tabla anterior. `AppearanceLegacy` recibe `PW_RAW` y `PW_EXPECT`. Las capturas, partidas y registros quedan en `.cache/phase9-5` y no se versionan.
