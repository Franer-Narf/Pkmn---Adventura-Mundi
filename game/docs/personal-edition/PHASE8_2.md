# 8.2 — Motor común de competiciones eliminatorias

## Cuadros y resultados

Los torneos regionales tienen ocho entrantes, incluido el jugador, y requieren superar la Liga de su región. El mundial tiene 32 y requiere las tres Ligas. El motor conserva el criterio de emparejamiento del Domo: las parejas adyacentes se enfrentan y sus ganadores alimentan la siguiente ronda. La entrada guarda un identificador de catálogo, su tamaño y una semilla. Cada catálogo deberá asociar sus índices a participantes distintos y permanecer estable mientras una partida pueda referenciarlo. El sorteo elige los índices sin reemplazo y coloca al jugador en una posición del cuadro. El motor solo devuelve el índice del próximo adversario del jugador, que la futura integración podrá resolver a su equipo completo.

Los enfrentamientos entre NPC usan el RNG local del motor. Cada cruce toma una tirada aunque falte por conocer un participante, de modo que registrar un resultado del jugador no cambia las tiradas de los NPC. Los cuadros se reconstruyen al consultarlos desde la semilla y el número de rondas ganadas. Tras terminar una edición se conserva su cuadro hasta comenzar otra. El ticket del combate identifica el día de inscripción, competición, catálogo, ronda y rival. Solo se acepta el resultado de la ronda actual.

## Intentos y premios

Consultar si se puede entrar no registra ningún intento. Confirmar la inscripción consume el intento de esa competición para el día virtual del reloj de la Fase 2. Derrota y abandono cierran la edición. Guardar y continuar recupera el cuadro y la ronda en curso, incluso cuando el jugador acaba cruzando el límite de día virtual. La competición activa retiene el día en que empezó. Entrar en una edición posterior permite renovar el conjunto de intentos, con protección frente a retrocesos del reloj.

Una victoria final crea el derecho y trata de abonar íntegramente 10.000.000 ₽ para una regional o 30.000.000 ₽ para la mundial. El banco liquida antes los intereses. Un abono exitoso consume el derecho en la misma operación. Si falta cuenta o capacidad, se puede reclamar más tarde. Solo se bloquea una inscripción en esa competición mientras siga pendiente su premio. Las regionales no conceden premios secundarios. La victoria mundial concede el título original, una Chapa Dorada y los PB de la tabla del Domo. El motor mantiene su propia racha para consultar esa tabla y conserva las rachas convencionales. Si la mochila está llena, usa el registro original de Chapas pendientes. Una cuenta auxiliar cubre los casos en que ese registro se llena entre la inscripción y la final. Los derechos se consumen al entregar efectivamente la Chapa.

Los campeonatos del Domo que estén guardados en curso continúan por sus scripts y sus reglas originales. Sus cuadros, rachas y entregas pendientes de Chapas se conservan. Esos resultados antiguos no se reinterpretan como derechos de dinero del motor común.

## Guardado

El registro de 24 B se sitúa en SaveBlock2, 0xF3C–0xF53, en el mismo sector y generación que el saldo y la fecha de intereses. El registro contiene día de 64 bits, semilla, identificador y tamaño del catálogo, máscaras independientes de intentos y premios, competición, progreso, estado, racha mundial, derechos auxiliares de Chapas y un byte reservado. Quedan libres 44 B en 0xF54–0xF7F. Las escrituras anteriores ponían a cero esa cola del sector. Los 24 B adicionales son cero al leer esos slots y no modifican la suma de comprobación acumulada. Al escribir el registro, el mismo algoritmo de checksums cubre el nuevo intervalo.

El guardado físico conserva sus 131.072 B, la alternancia de ambos slots, v16/AMND y todos los offsets anteriores. Una ROM anterior calcula el checksum sobre un intervalo más corto y puede rechazar una generación con datos de competición. Para regresar a 8.1 se utiliza una copia propia anterior a entrar al nuevo motor.

## Integración pendiente

Los puntos de entrada C y los especiales permiten comprobar la inscripción, consultar cruces, solicitar el siguiente rival, registrar la victoria o derrota y reclamar premios. En 8.2 se ejercitan desde scripts instrumentales sobre la ROM y desde pruebas C. Podrán usarse posteriormente en mostradores, mapas e interfaces, con catálogos y combates reales. Los scripts de mapa, recursos gráficos y listas de entrenadores existentes siguen usando sus rutas acreditadas.

## Validación

| Prueba | Resultado | Cobertura |
|---|---:|---|
| Motor en C | 7/7 | Variantes de catálogo y semilla, intento y derrota, premios, interés, día de 64 bits, mochila llena y desbordamiento de Chapas |
| Banco en C | 11/11 | Saldos, límites, transferencias, interés, ahorro y premios de 10 y 30 millones |
| Motor en mGBA | 16/16 | Partida propia de 8.1, ambos tamaños, Liga y cancelación, cambio de día, premios íntegros, Guardar y Continuar |
| Recuperación en mGBA | 2/2 | Daño en el cuadro de la generación 26 y recuperación de la 25 con saldo, intentos y premio coherentes |
| Domo convencional en mGBA | 23/23 | Cuatro rondas con descanso, reanudación, PB, equipo y acompañante. Reinicio sin guardar en el cuadro, sin PB |
| Battle Net de Nivel 50 en mGBA | 8/8 | Rival, victoria, pago original, repetición y Guardar y Continuar |
| Scripts originales de premios mundiales | 12/12 | Registro previo, Chapas pendientes, mochila llena y cobros |
| ABI, constantes y Arceus | 84/84, 26/26, 18/18 | Offsets y tamaños, formato v16/AMND y exclusión compilada |
| Slots y checksum regional | 14/14 sectores por slot | Generaciones 25 y 26, saldo y equipo coherentes |

El caso heredado del Domo reproducía el fallo también en 8.1. La partida nueva tiene un huevo inicial y la prueba esperaba empezar con el equipo vacío. Se corrigió la preparación instrumental antes de entregar los cuatro Pokémon de la prueba. El caso completo superó las 23 comprobaciones y el marcador se auditó con el nombre canónico `FrontierFacilityStress`. El reinicio recuperó la partida de guardado y cerró el desafío como en la versión convencional.

## Recursos y hashes

| Medición | 8.1 | 8.2 | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.185.560 B | 23.187.688 B | +2.128 B |
| EWRAM | 239.492 B | 239.532 B | +40 B |
| IWRAM | 28.228 B | 28.228 B | 0 B |
| SaveBlock2 | 3.900 B | 3.924 B | +24 B |
| Margen de SaveBlock2 | 68 B | 44 B | −24 B |
| Flash | 131.072 B | 131.072 B | 0 B |

Los 40 B de EWRAM corresponden a SaveBlock2 y al ticket de 16 B del puente de scripts. El sorteo usa un vector local de 32 posiciones y como máximo 31 referencias de intercambio. No añade tiles, sprites, tareas, mapas ni equipos. La entrega de la Chapa usa la rutina ordinaria de la mochila.

| Artefacto | SHA-256 |
|---|---|
| ROM | `cfe12ce26484bf94aaf12470aaed7b4abc826c132b7d9ada71a94293d7a4faf4` |
| ELF | `f4eb4e552d5e92a223558ee0c26ef8b00f39d0e0c8ead081f6212f5f21d1b582` |
| Mapa de enlace | `fde2b7368704fa69938f14e23a30f779acd8ba21d4403f100fd19e24aa09877f` |

La compilación incremental final produjo una ROM y un ELF idénticos a los del bundle probado en mGBA.

## Reproducción

Desde `game/`, con el compilador ARM y mGBA activados. El recorrido integrado usa la partida propia de 8.1 `.cache/phase8-1/final-level50.raw.sav`, SHA-256 `ad79e8dc8f9536b60c64e5cfb10bdfe0ea7d15dfef2215dc2a6b8b52427fbfe8`. Conserva la posición de Battle Net y el saldo inicial. La prueba prepara las otras dos Ligas, los estados de cuenta y el cruce de día. La inscripción, los cruces, los resultados y los cobros pasan por los especiales originales de la compilación. Guardar y Continuar usa el menú normal del juego.

```sh
make modern -j8
make check -j4 TESTS=test/competition.c \
  TEST_SRCS='test/competition.c test/bank.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c' \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
make check -j4 TESTS=test/bank.c \
  TEST_SRCS='test/competition.c test/bank.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c' \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/TestChampionshipPrizes.py
work=.cache/phase8-2
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_case() {
  name=$1
  suite=$2
  shift 2
  python3 test/overworld/NativeRunner.py run "test/overworld/lua/$suite.lua" \
    pokemonworld.gba "$@" --bundle "$work/bundle" --out "$work/runs" --case-name "$name"
}
run_case competition CompetitionEngine .cache/phase8-1/final-level50.raw.sav | tee "$work/competition.log"
case_dir="$(sed -n 's/^case-dir: //p' "$work/competition.log")"
dd if="$case_dir/emulator/Verify1.sav" of="$work/competition.raw.sav" bs=131072 count=1 status=none
python3 test/overworld/VerifyCompetitionSave.py "$work/competition.raw.sav" "$work/competition-damaged.raw.sav"
run_case recovery CompetitionEngine "$work/competition-damaged.raw.sav" --env PW_COMPETITION=recovery
run_case FrontierFacilityStress FrontierFacilityStress --timeout 660 --env PW_CASE=dome
run_case battle-net BattleNetProcedural .cache/phase7-9-final/travel.raw.sav --env PW_BNET_ROOM=lv50
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
```
