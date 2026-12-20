# 8.5 — Cierre de la Fase 8

La Fase 8 queda acreditada en alcance dirigido. La regresión parte de `adventura-8.4-stable` (`38c6663c`) y conserva byte por byte su ROM, ELF y mapa de enlace. El cierre incorpora pruebas y documentación. La base para comparar recursos es `adventura-7.9-stable` (`49d9697b`).

| Subtarea | Resultado y trazabilidad |
|---|---|
| 8.1 | RF-16, V32-11 y O-01. Battle Net ilimitado, con equipos completos y las reglas de cada modalidad. [Informe](PHASE8_1.md) |
| 8.2 | V32-12, O-06, V32-P04 y D-12. Motor eliminatorio común de 8 y 32 plazas, intentos diarios y premios bancarios persistentes. [Informe](PHASE8_2.md) |
| 8.3 | RF-31. Copas independientes de Hoenn, Johto y Kanto. Tres victorias y premio íntegro de 10.000.000 ₽ por copa. [Informe](PHASE8_3.md) |
| 8.4 | RF-32. Mundial tras las tres Ligas, con cinco victorias, 30.000.000 ₽ y los premios secundarios aprobados. Se puede finalizar el Mundial anterior en curso. [Informe](PHASE8_4.md) |
| 8.5 | Regresión integrada y compatibilidad desde 7.9. RF-26 incluye la entrega efectiva del premio bancario y su convivencia con el interés de D-07 y el ahorro ordinario de V32-09. |

## Regresión integrada

| Prueba nueva | Resultado | Cobertura |
|---|---:|---|
| Partida propia de 7.9 y cuatro competiciones | 30/30 | Guardar y Continuar a mitad del Mundial con tres premios pendientes, viajes reales por las tres regiones, acceso al Domo convencional y Battle Net con cuadro activo, guardado de los cuatro derechos, abonos íntegros, renovación e interés diario |
| Recuperación por slot en mGBA | 6/6 | Se recuperan a la vez el cuadro final, los cuatro intentos y premios pendientes, y la cuenta cerrada |
| Combates de Hoenn y Kanto con equipo legal | 5/5 y 7/7 | Mewtwo de nivel 45 con Psíquico desde una partida existente de 8.2. Una victoria en Kanto y dos derrotas entre ambas copas. El cuadro refleja cada resultado |
| Ahorro ordinario tras cobrar los torneos | 13/13 | Combate real sobre la partida del recorrido integrado. El interés se abona antes del combate. La recompensa ordinaria de 80 ₽ acredita 60 ₽ a la cartera y 20 ₽ al banco, con persistencia al guardar |
| Catálogos enlazados, ABI y exclusiones | 54/54 pares tipo/tamaño de Battle Net, 38 equipos regionales, 40 equipos mundiales, ABI 85/85, constantes 26/26, Arceus 18/18 | Las 40 variantes mundiales corresponden a 37 identidades por edición. Los catálogos sorteados filtran legendarios y singulares. Mewtwo del jugador pudo participar |
| Scripts de premios del Domo | 12/12 | Derechos heredados y entrega de Chapas |

En el recorrido integrado se usaron los mostradores y los menús reales para entrar, consultar y cobrar. Se prepararon las dos Ligas que faltaban en la partida, se simuló la cuenta cerrada y se registraron victorias instrumentales mediante los resultados del motor y sus tickets válidos. Se comprobó que un segundo registro con el mismo ticket se rechaza. Los combates completos de cada copa y del Mundial se acreditaron en 8.3 y 8.4 mediante entradas del jugador con aceleración instrumental.

El caso de ahorro necesitó ampliar el tiempo de espera del controlador de pruebas para completar la evolución normal de Chikorita antes de verificar el retorno al campo.

La prueba legal de Kanto ganó la primera ronda y perdió la segunda con el equipo original de la partida. Se usaron solo los controles durante el combate, con la dificultad y los equipos intactos. Se documenta una victoria de ronda. El ensayo exploratorio anterior con la partida de 7.9 se excluyó de la evidencia de victoria legal porque contenía un movimiento asignado para pruebas.

El recorrido de 7.9 conserva primero los 5.061 ₽ de cartera y los 12.367 ₽ de banco de la partida original. Con la cuenta cerrada de prueba acumula los cuatro premios en un solo día virtual y guarda el cuadro activo del Mundial tras su segunda ronda. Con ahorro activo, los cobros de 10.000.000, 10.000.000, 10.000.000 y 30.000.000 ₽ dejan **60.000.000 ₽** en el banco y la misma cartera. Se repite cada cobro para confirmar que el derecho se consumió. Ese día los intentos continúan usados tras liquidar los premios. Al cambiar de día se habilitan de nuevo las cuatro inscripciones y el interés se abona una sola vez, elevando el banco a **61.200.000 ₽**.

La cobertura reutilizada incluye 162/162 comprobaciones de Battle Net de 8.1 y 7/7 pruebas C del motor y 11/11 del banco de 8.2. En la misma ROM de este cierre se conservan las copas con 18/18, 16/16 y 14/14, los dos recorridos mundiales con 17/17 y 18/18, Domo convencional 23/23, Battle Net Nivel 50 8/8 y reanudación del Mundial anterior 12/12. Las partidas anteriores conservan sus Chapas pendientes y sus reglas de competición. [Detalle de 8.4](PHASE8_4.md)

## Guardado y recursos

La partida inicial de 7.9 cargó por Continuar con el registro competitivo vacío. El slot 1 de la generación 25 conserva las cuatro inscripciones consumidas y los cuatro derechos por cobrar. El slot 0 de la generación 26 conserva los 61.200.000 ₽ y el nuevo día de interés, con los derechos ya liquidados. Ambos slots tienen 14/14 sectores, checksum regional válido y v16/AMND. Ambas generaciones conservan el mismo equipo, cajas, cartera y cuadro. Al dañar un byte de competición de la generación 26, el comprobador y mGBA recuperaron la generación 25. Para retroceder a 7.9 o 8.1, conservar una copia propia anterior a usar el motor común, dado que las ROM antiguas pueden rechazar sectores con el registro de competición ya escrito.

| Ubicación | Uso vigente |
|---|---|
| SaveBlock2 0xF30–0xF33 | Cuenta. Bits 0–29 para saldo, bit 30 para ahorro desactivado y bit 31 para cuenta abierta |
| SaveBlock2 0xF34–0xF3B | Último día de interés procesado más uno, en 8 B |
| SaveBlock2 0xF3C–0xF53 | Registro de competición de 24 B, con día, semilla, catálogo, máscaras, ronda, racha, derechos auxiliares a Chapas y un byte interno reservado |
| SaveBlock2 0xF54–0xF7F | 44 B libres del sector 0. Se conservan las demás [reservas inventariadas en 7.9](PHASE7_CLOSE.md#guardado-y-recuperación) |

| Recurso medido en Debian | 7.9 | 8.4 / 8.5 | Diferencia de fase |
|---|---:|---:|---:|
| ROM enlazada | 23.184.448 B | 23.192.752 B | +8.304 B |
| EWRAM | 239.492 B | 239.552 B | +60 B |
| IWRAM | 28.204 B | 28.228 B | +24 B |
| SaveBlock2 | 3.900 B | 3.924 B | +24 B |
| Margen de SaveBlock2 | 68 B | 44 B | −24 B |
| SaveBlock1 / SaveBlock3 / cajas | 14.752 / 1.408 / 34.144 B | 14.752 / 1.408 / 34.144 B | 0 B |
| Flash | 131.072 B | 131.072 B | 0 B |

Se reutilizan los gráficos, escenarios y ventanas existentes. Las 22 plantillas de Battle Net usan 264 B de referencias. Las copas y el Mundial reconstruyen sus cuadros en memoria local. La muestra nueva de combate ordinario registró 97.876 B de heap y 13 sprites. Los máximos dinámicos globales, la suite general y las campañas completas siguen fuera de la cobertura del cierre dirigido.

| Artefacto | SHA-256 |
|---|---|
| ROM | `541d676d050aaa81f2e545f818e91bfc8239371dae7472ef408d7f2dd40adbbc` |
| ELF | `7a6c3d156b848c98c895ed5b29c6036b466581e9bf0e8ce268741857d66fe73c` |
| Mapa de enlace | `b66ff4cacb2df5129147dce4dd95fe54d0f9419d9480b0678ac8dad29f08b4d5` |

## Reproducción

Desde `game/`, con el compilador ARM y mGBA headless activados, reutilizar la ROM y el bundle de 8.4. Las copias de prueba en formato flash de 131.072 B son la de viajes de 7.9 (`502d98214e00f6811da65b15e325a6158460b7715d8fcd2fb29fee36a14beb87`) y la de competición de 8.2 (`6a2c2ee9af7631b6a3a935d05615847c2afd65806bdf17eac5bba35c970b4fea`).

```sh
set -o pipefail
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/VerifyRegionalCatalogs.py
python3 test/overworld/VerifyBattleNetTemplates.py
python3 test/overworld/TestChampionshipPrizes.py
python3 tools/verify_arceus_exclusion.py
work=.cache/phase8-5
bundle=.cache/phase8-4/bundle
mkdir -p "$work"
run_case() {
  name=$1
  suite=$2
  shift 2
  python3 test/overworld/NativeRunner.py run "test/overworld/lua/$suite.lua" "$bundle/pokemonworld.gba" \
    "$@" --bundle "$bundle" --out "$work/runs" --case-name "$name" --timeout 660
}
run_case phase8-integrated RegionalTournaments .cache/phase7-9-final/travel.raw.sav \
  --env PW_WORLD_MODE=phase8 | tee "$work/integrated.log"
case_dir="$(sed -n 's/^case-dir: //p' "$work/integrated.log")"
dd if="$case_dir/emulator/Verify1.sav" of="$work/phase8.raw.sav" bs=131072 count=1 status=none
python3 test/overworld/VerifyCompetitionSave.py --phase8 "$work/phase8.raw.sav" "$work/phase8-damaged.raw.sav"
run_case phase8-recovery RegionalTournaments "$work/phase8-damaged.raw.sav" --env PW_WORLD_MODE=phase8-recovery
run_case ordinary-savings VsSeekerRematch "$work/phase8.raw.sav" \
  --env PW_PHASE7_CHAIN=1 --env PW_SEEKER_CASE=ordinary --env PW_TRAINER_REWARD=enabled
for region in hoenn kanto; do
  run_case "legal-$region" RegionalTournaments .cache/phase8-2/competition.raw.sav \
    --env "PW_CUP=$region" --env PW_WORLD_MODE=natural --env PW_NATURAL_ROUNDS=3
done
```

Las capturas de mGBA del recorrido, del combate de Kanto y del reparto ordinario se conservan en `/workspace/shared/Adventura-8.5/`. Las partidas y los artefactos compilados quedan en la caché local.
