# 7.8 — Guarderías y crianza tradicional

## Cierre estable y regla de 100 pasos

La autorización posterior recupera la eclosión del huevo inicial de Latios o Latias al completar exactamente 100 pasos válidos. La implementación parte de `a19bd2e8` (`adventura-7.8-guarderias-WIP`). El estado de la guardería y las reglas de crianza del checkpoint se conservan.

### Identidad, migración y guardado

- La partida nueva marca el único huevo generado por el inicio de Adventura. Se reutiliza el bit 3 del byte 0x13 de `BoxPokemon`, antes `blockBoxRS`. En la referencia tenía una declaración y carecía de lectores y escritores. El objeto completo se mueve entre equipo y PC, de modo que la marca y el contador siguen al ejemplar aunque cambie de ranura. La eclosión crea el Pokémon final sin esa marca.
- El campo `friendship` de un huevo ya era un contador de incubación. Para el huevo marcado mide pasos restantes de 100 a 0. Para los demás sigue midiendo ciclos y admite las habilidades aceleradoras. El contador especial se actualiza en el recorrido normal de pasos de crianza. No avanza en el PC, al esperar, al intentar caminar contra un obstáculo ni por el propio cambio de mapa. Si dos huevos están listos en el mismo paso, la escena del inicial tiene prioridad en el paso 100.
- La migración usa el bit 3 de `SaveBlock2` en 0x92, la primera de las cinco posiciones de `regionBitsUnused`. En el checkpoint solo se escribían juntas a cero en partida nueva. Los otros cuatro bits quedan en reserva. La detección se ejecuta tras cargar una generación propia v16/AMND aceptada y comprueba la firma histórica en el equipo y las cajas. Exige huevo intacto, especie de inicio, OT del jugador, naturaleza Seria, nivel de encuentro de huevo, IV 31 y EV 85 en las seis estadísticas. Se marca un ejemplar único y se inicializa a 100. Ante más de una coincidencia, se evita asignar la marca a un individuo ambiguo. Los ejemplares eclosionados quedan excluidos.
- El guardado ordinario conserva el bit de migración, la marca y el progreso sin ampliar los bloques. Una ROM anterior a esta revisión interpreta el contador de un huevo marcado como ciclos. Para conservar el progreso exacto se usa esta ROM o una posterior compatible mientras el huevo esté pendiente.

### Validación del ajuste

| Escenario de mGBA en la ROM final | Resultado |
|---|---:|
| Latios y Latias desde partida nueva. Mueble sólido, pausa con el huevo en el PC, retirada a la segunda ranura y eclosión en el paso 100 | 12/12 y 12/12 |
| Migración de partidas de 7.7 con huevo en equipo, en caja y con Latios ya eclosionado | 7/7, 8/8 y 2/2 |
| Copia instrumental con la misma identidad y sin la marca. Slugma acelera el ciclo ordinario y el inicial conserva sus pasos | 8/8 |
| Pase y puertas reales a Johto, Kanto y Hoenn. Conservación del contador en cada transición y eclosión en el paso 100 | 12/12 |
| Recuperación de la generación anterior con el inicial en caja y 64 pasos pendientes | 2/2 |
| Eclosión ordinaria, eclosión del huevo de guardería, generación por pasos y viaje con ambas guarderías ocupadas | 15/15, 14/14, 9/9 y 18/18 |
| Total en la ROM final | **119/119** |

Las tres preparaciones de partidas propias en la ROM 7.7 suman **22/22** y quedan separadas del total. Se reutiliza el resultado de las pruebas de 7.8 descritas más abajo para los recorridos que mantienen sus dependencias. Se comprobaron ABI **82/82**, constantes **26/26**, exclusión de Arceus **18/18** y ambos slots con **14/14 sectores** y su checksum regional. El inspector y Continuar restauran la generación 1 con el huevo aún en caja al invalidar la generación 2 donde ya ha eclosionado.

| Recurso | ROM final | Cambio frente al checkpoint |
|---|---:|---:|
| ROM enlazada | 23.184.448 B | +544 B |
| EWRAM | 239.492 B | 0 B |
| IWRAM | 28.204 B | 0 B |
| SaveBlock2 | 3.900 B | 0 B |
| Flash | 131.072 B | 0 B |

| Artefacto final | SHA-256 |
|---|---|
| ROM | `e3c960a2ca9847dd59af90bf91254739ba116be1db1a0e1026ecf9d0b2ec612b` |
| ELF | `8f02d26f21451643d10c36c819f74fd43fffd9fc0b0ed99fae9534053120ae18` |
| Mapa de enlace | `340f13bf6018c4a05e4de9ace4f894ff3347ace64ec2bc45ca1eb0c586d3dd10` |

### Reproducción del ajuste

Los fixtures antiguos se generan con el bundle de 7.7 antes del build. Los comandos se ejecutan desde `game/` con las mismas herramientas de mGBA.

~~~bash
work=.cache/phase7-8-100
lua=test/overworld/lua
mkdir -p "$work"
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/baseline"
run_case() {
  local name=$1 bundle=$2
  shift 2
  python3 test/overworld/NativeRunner.py run --bundle "$bundle" --out "$work/runs" \
    --timeout 200 --case-name "$name" "$@" >"$work/$name.log"
}
extract_save() {
  local dir
  dir="$(sed -n 's/^case-dir: //p' "$work/$1.log")"
  dd if="$dir/emulator/Verify1.sav" of="$work/$2.raw.sav" bs=131072 count=1 status=none
}
for mode in party box; do
  run_case "prepare-$mode" "$work/baseline" --env "PW_STARTER_STEPS=prepare-$mode" \
    "$lua/AdventuraStarterEggSteps.lua" "$work/baseline/pokemonworld.gba"
  extract_save "prepare-$mode" "legacy-$mode"
done
run_case prepare-hatched "$work/baseline" --env PW_EGG_SAVE_LEGACY_HATCHED=1 \
  "$lua/AdventuraEggHatch.lua" "$work/baseline/pokemonworld.gba"
extract_save prepare-hatched legacy-hatched
make modern -j8
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/review"
run_case fresh-latios "$work/review" "$lua/AdventuraStarterEggSteps.lua" pokemonworld.gba
run_case fresh-latias "$work/review" --env PW_STARTER_FEMALE=1 "$lua/AdventuraStarterEggSteps.lua" pokemonworld.gba
for mode in party box; do
  run_case "migrate-$mode" "$work/review" --env "PW_STARTER_STEPS=migrate-$mode" \
    "$lua/AdventuraStarterEggSteps.lua" pokemonworld.gba "$work/legacy-$mode.raw.sav"
done
run_case legacy-hatched "$work/review" --env PW_STARTER_STEPS=legacy-hatched \
  "$lua/AdventuraStarterEggSteps.lua" pokemonworld.gba "$work/legacy-hatched.raw.sav"
for mode in mixed travel; do
  run_case "$mode" "$work/review" --env "PW_STARTER_STEPS=$mode" "$lua/AdventuraStarterEggSteps.lua" pokemonworld.gba
done
extract_save fresh-latios candidate-pair
python3 test/overworld/VerifyStarterEggSave.py "$work/candidate-pair.raw.sav" "$work/damaged.raw.sav"
run_case recover-box "$work/review" --env PW_STARTER_STEPS=recover-box \
  "$lua/AdventuraStarterEggSteps.lua" pokemonworld.gba "$work/damaged.raw.sav"
run_case ordinary "$work/review" --env PW_EGG_ORDINARY=1 "$lua/AdventuraEggHatch.lua" pokemonworld.gba
run_case hatch-daycare "$work/review" --env PW_EGG_FROM_DAYCARE=1 \
  "$lua/AdventuraEggHatch.lua" pokemonworld.gba .cache/phase7-8/collected.raw.sav
run_case daycare-lifecycle "$work/review" --env PW_DCFULL_RELEASE=1 --env PW_DCFULL_LIFECYCLE=1 \
  "$lua/DaycareFullWithdraw.lua" pokemonworld.gba .cache/phase7-7/savings-pair.raw.sav
run_case daycare-travel "$work/review" --env PW_GARDEN_CROPS_CASE=travel --env PW_GARDEN_TRAVEL_PARTY=1 \
  --env PW_GARDEN_TRAVEL_BANK=1 --env PW_GARDEN_TRAVEL_DAYCARE=1 \
  "$lua/PrivateGardenCrops.lua" pokemonworld.gba .cache/phase7-8/pending.raw.sav
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
sha256sum pokemonworld.{gba,elf,map}
~~~


Base de la validación de guarderías `8915d35b` (`adventura-7.7-stable`). El cierre incorpora la regla de 100 pasos autorizada después del checkpoint.

## RF-37 y V32-08

| Componente | Evidencia |
|---|---|
| Hoenn y Johto | Ruta 117 y Ruta 34 usan las dos plazas de `SaveBlock1.daycare` y comparten el huevo pendiente. Se puede depositar un padre en cada mostrador y recoger el huevo en Johto. La guardería de Isla Prima reutiliza esas mismas plazas. |
| Ruta 5, Kanto | Usa una plaza de entrenamiento independiente en `SaveBlock3.region.route5DayCareMon`. No interviene en la producción de huevos. La aceptación y la retirada mantienen su flujo original. |
| Reglas de crianza | Se conservan grupos huevo, Ditto, formas regionales, herencia de IV, naturaleza, habilidad y movimientos huevo. Se comprueba que las parejas incompatibles y los legendarios Latios y Latias no producen huevos con Ditto. Se mantienen los ritmos y las probabilidades del motor. |
| Experiencia y cobro | A 99 ₽ se rechaza la tarifa base de 100 ₽. Una prueba prepara 400 pasos acumulados para un Rattata de nivel 5. La retirada real lo devuelve a nivel 8 y cobra 400 ₽. La prueba se aplica a los cuatro mostradores. |
| Identidad y acceso | El depósito retira el ejemplar del equipo o PC por el flujo original. Se comprobó el censo del equipo y de las 420 posiciones del PC, la reasignación visual del acompañante al caminar y el acceso de la consola y la parcela limitado al equipo activo. |
| Paso y viajes | Los pasos de campo alimentan los contadores de ambos registros y los ciclos de huevos. Permanecer quieto o cargar con el RTC adelantado no añade pasos. Las tres rutas regionales conservan padres, correo, posiciones, huevo pendiente y contadores de paso. |

La prueba Lua prepara los contadores justo antes de la tirada de producción. La tirada se ejecuta al caminar y conserva la probabilidad vigente. La entrega del huevo, las retiradas y los pagos se realizan con el mando. En las pruebas de eclosión se prepara el tramo final del contador y un paso activa la escena real. Un huevo recogido en la guardería aguanta 100 pasos reales y eclosiona por el mecanismo ordinario al agotarse su ciclo.

### Huevo inicial

La ROM 7.7 aplica los ciclos de eclosión a Latios y Latias. La decisión del 5 de diciembre de 2026 registrada en [DECISIONS.md](DECISIONS.md) sustituyó el límite histórico de 100 pasos por la eclosión original. Las regresiones de 7.8 acreditan esa implementación y los datos especiales del huevo inicial. Esa era la regla del checkpoint. El cierre aplica la autorización posterior descrita arriba.

## Validación dirigida en el checkpoint de guarderías

| Prueba Lua en mGBA | Comprobaciones | Cobertura |
|---|---:|---|
| `counters` | 58/58 | Depósitos y retiradas en Hoenn, Johto, Ruta 5 e Isla Prima. Equipo y PC completos, efectivo insuficiente, subida de nivel y tarifa. |
| `lifecycle` y `collect` | 9/9 y 23/23 | Padres y tercer ejemplar en bancos separados, actualización del acompañante, generación por pasos, recogida rechazada con seis Pokémon y entrega del mismo huevo al liberar una plaza. |
| `travel` | 18/18 | Pase del Hub y puertas reales a Johto, Kanto y Hoenn con ambos bancos ocupados y el mismo huevo pendiente. |
| `offline` y `recovery` | 4/4 y 4/4 | RTC adelantado al año 2100 y retorno al slot anterior, con contadores, huevo, dinero y ambos bancos de guardería intactos. |
| `hatch-daycare` y `ordinary` | 14/14 y 15/15 | Eclosión del Pidgey criado con Ditto y regresión de un huevo ordinario del motor. |
| `starter-male` y `starter-female` | 14/14 y 15/15 | Regresión de Latios y Latias con ambas variantes de partida nueva. |
| `console`, `garden` y `chalet-regression` | 9/9, 3/3 y 35/35 | Exclusión de depósitos del editor y residentes, y regresión desde el PC global, banco, cama y acompañante. |
| Total Lua | **221/221** | Trece escenarios sobre la ROM jugable de 7.7. |

Pruebas C de guardería **13/13** en mGBA, incluidas las dos añadidas de incompatibilidad y herencia. La suite heredada `test/regional_travel.c` dio 6/29. Su preparación omite el desbloqueo internacional y parte de sus casos espera reconstruir equipos regionales al viajar, una mecánica sustituida por el equipo global en la propia base. Se conservan esas aserciones heredadas. La regresión de viajes de esta subtarea utiliza las puertas y el equipo global de 7.7.

## Guardado y recursos del checkpoint

ABI **80/80** con ocho sondas nuevas para los registros de guardería, sus contadores y la bandera de huevo. **26/26** constantes y **18/18** comprobaciones de exclusión de Arceus. Se mantienen v16/AMND, offsets y checksums. La generación 27 guarda el huevo pendiente, 5.002 ₽ de efectivo y 1.041 ₽ en banco. La generación 28 guarda el mismo huevo entregado, 5.003 ₽ y 1.040 ₽, tras una retirada de 1 ₽ en el PC. Ambos slots tienen **14/14 sectores** y su checksum regional válido. El inspector y Continuar seleccionan la generación 27 tras dañar un byte del campo del huevo pendiente del slot más reciente. El inspector compara los cuatro bloques recuperados con los de la generación anterior.

| Recurso | 7.8 | Variación desde 7.7 |
|---|---:|---:|
| ROM enlazada | 23.183.904 B | 0 B |
| EWRAM | 239.492 B | 0 B |
| IWRAM | 28.204 B | 0 B |
| SaveBlock2 | 3.900 B | 0 B |
| Margen de SaveBlock2 | 68 B | 0 B |
| Flash | 131.072 B | 0 B |

| Artefacto | SHA-256 |
|---|---|
| ROM | `d008b3fc9bde5dee52058cf4561fd969f1dc85f0974e6c2ae185806869f6778a` |
| ELF | `d3f7ae5e338d4e9e7aa64adfd8c61ff6d1f8d055f6487cdf1c41828e4247d06d` |
| Mapa de enlace | `0e11b2f1a19d89778a64127dee0fddff3ae43badf8bc6f51c80d0b25adf3816d` |

## Reproducción del checkpoint

Desde `game/`, con las herramientas de 7.7. El fixture `.cache/phase7-7/savings-pair.raw.sav` se genera en [7.7](PHASE7_7.md#reproducción). Su SHA-256 es `7ec89853687741abb47a89380fdc4ab4a65675f913baf03ddd40413bc2512f19`. El cliente de mGBA debe usar copias desechables de la batería.

~~~bash
work=.cache/phase7-8
stable=.cache/phase7-7/savings-pair.raw.sav
lua=test/overworld/lua
mkdir -p "$work"
sha256sum pokemonworld.{gba,elf,map}
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
make check -j8 TESTS=test/daycare.c \
  TEST_SRCS='test/daycare.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c' \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/review"
run_case() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/review" --out "$work/runs" \
    --timeout 200 --case-name "$name" "$@" >"$work/$name.log"
}
extract_save() {
  local dir
  dir="$(sed -n 's/^case-dir: //p' "$work/$1.log")"
  dd if="$dir/emulator/Verify1.sav" of="$work/$2.raw.sav" bs=131072 count=1 status=none
}
run_case counters --env PW_DCFULL_RELEASE=1 "$lua/DaycareFullWithdraw.lua" pokemonworld.gba "$stable"
run_case lifecycle --env PW_DCFULL_RELEASE=1 --env PW_DCFULL_LIFECYCLE=1 \
  "$lua/DaycareFullWithdraw.lua" pokemonworld.gba "$stable"
extract_save lifecycle pending
run_case collect --env PW_DAYCARE_PENDING_SAVE=1 "$lua/DaycareFullPartyEgg.lua" pokemonworld.gba "$work/pending.raw.sav"
extract_save collect collected
python3 test/overworld/VerifyDaycareSave.py "$work/collected.raw.sav" "$work/damaged.raw.sav" >"$work/slots.log"
state="$(sed -n 's/^DAYCARE_RECOVERY //p' "$work/slots.log")"
run_case recovery --env PW_DAYCARE_PENDING_SAVE=1 --env "PW_DAYCARE_RECOVERY=$state" \
  "$lua/DaycareFullPartyEgg.lua" pokemonworld.gba "$work/damaged.raw.sav"
run_case offline --rtc 4102444800 --env PW_DAYCARE_PENDING_SAVE=1 --env "PW_DAYCARE_RECOVERY=$state" \
  "$lua/DaycareFullPartyEgg.lua" pokemonworld.gba "$work/pending.raw.sav"
run_case hatch-daycare --env PW_EGG_FROM_DAYCARE=1 "$lua/AdventuraEggHatch.lua" pokemonworld.gba "$work/collected.raw.sav"
run_case travel --env PW_GARDEN_CROPS_CASE=travel --env PW_GARDEN_TRAVEL_PARTY=1 \
  --env PW_GARDEN_TRAVEL_BANK=1 --env PW_GARDEN_TRAVEL_DAYCARE=1 "$lua/PrivateGardenCrops.lua" pokemonworld.gba "$work/pending.raw.sav"
run_case console --env PW_CHALET_STATS_CASE=daycare "$lua/PrivateChaletStats.lua" pokemonworld.gba "$work/pending.raw.sav"
run_case garden --env PW_GARDEN_PARTY_CASE=daycare "$lua/PrivateGardenParty.lua" pokemonworld.gba "$work/pending.raw.sav"
run_case starter-male "$lua/AdventuraEggHatch.lua" pokemonworld.gba
run_case starter-female --env PW_EGG_FEMALE=1 "$lua/AdventuraEggHatch.lua" pokemonworld.gba
run_case ordinary --env PW_EGG_ORDINARY=1 "$lua/AdventuraEggHatch.lua" pokemonworld.gba
run_case chalet-regression "$lua/PrivateChaletServices.lua" pokemonworld.gba .cache/phase6-7/own-6.6.raw.sav
~~~
