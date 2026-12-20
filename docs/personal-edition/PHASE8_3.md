# 8.3 — Torneos regionales

## Acceso y recorrido

Los terminales de los vestíbulos de la Liga de Ciudad Colosalia y de las dos Mesetas Añil ofrecen Battle Net y la copa de su región. Se conservan las entradas, rutas, guardias y servicios de historia. Cada copa se habilita con su propia Liga. El menú permite confirmar una inscripción, reanudar, ver los cruces y resultados por ronda, abandonar con confirmación y reclamar el premio.

Cada edición enfrenta al jugador y a siete entrenadores. Se requieren tres victorias individuales con el equipo activo. Un Pokémon utilizable permite entrar, sin límite extra sobre el equipo. Las batallas usan los entrenadores y el escalado normal del motor entre el 85 % y el 115 % del nivel de referencia, hasta el nivel 100. Conservan experiencia y evoluciones. El equipo se cura al regresar al terminal, incluso tras perder. Las rondas no abonan el premio ordinario de entrenador, Día de Pago o ahorro automático. La derrota deja al jugador en el vestíbulo y consume su inscripción.

## Catálogos

| Región | Catálogo v1 | Equipos candidatos | Procedencia |
|---|---:|---:|---|
| Hoenn | 0x101 | 13 | Alto Mando, Plubio, Máximo y siete líderes con equipos individuales |
| Johto | 0x102 | 13 | Alto Mando, Lance y los ocho líderes |
| Kanto | 0x103 | 12 | Alto Mando, Azul y siete líderes |

Los catálogos contienen índices de entrenadores, con su orden fijado por versión. Se usan los equipos individuales originales, incluidas las revanchas individuales seleccionados del Alto Mando. En Hoenn se emplean los equipos individuales de los líderes cuyas últimas revanchas son dobles. La selección de un catálogo requiere que todos sus equipos estén completos, tengan de uno a seis integrantes válidos y excluyan legendarios y singulares. Se materializa solo el rival de la ronda jugada. Las variantes argumentales de entrenadores usan sus rutas originales. La exclusión del catálogo no se aplica al equipo del jugador.

## Compatibilidad y premios

El motor de 8.2 conserva las reglas diarias, los cruces reproducibles, los resultados y el derecho de cobro. Se mantienen los 24 B de SaveBlock2, el formato v16/AMND y la estructura de ambos slots. Los 10.000.000 ₽ se abonan exclusivamente al banco. Si falta cuenta o capacidad, toda la cantidad queda pendiente. Solo su copa bloquea una reinscripción y un abono correcto consume el derecho. El mundial vigente conserva su acceso y reglas. Se mantiene la decisión de 30.000.000 ₽ para la futura integración mundial.

## Validación

| Prueba | Resultado | Cobertura |
|---|---:|---|
| Copa de Hoenn en mGBA | 18/18 | Equipo de seis con un legendario permitido, nivel 100, tres victorias, viajes por las tres regiones con cuadro activo, Guardar y Continuar, cambio de día, abono inmediato, abandono y derrota |
| Copa de Johto en mGBA | 16/16 | Tres victorias, experiencia, premio íntegro pendiente con cuenta cerrada, Guardar y Continuar sin perder el derecho, inscripción de Kanto independiente y cobro único |
| Copa de Kanto en mGBA | 14/14 | Tres victorias, experiencia, banco con capacidad insuficiente, conservación del premio completo, cobro único y persistencia |
| Domo convencional en mGBA | 23/23 | Cuatro rondas, reanudación, PB, equipo, acompañante y reinicio sin guardar |
| Battle Net Nivel 50 en mGBA | 8/8 | Roster, victoria, pago original y repetición. Hoenn también verificó el acceso desde su terminal |
| Catálogos enlazados | 38/38 | Hoenn 13, Johto 13 y Kanto 12. Identidades distintas por región y equipos individuales sin legendarios ni singulares |
| ABI, constantes y Arceus | 84/84, 26/26, 18/18 | Formato, offsets, tamaños y plantel |
| Scripts heredados de premios mundiales | 12/12 | Entregas y derechos de Chapas Doradas del mundial vigente |

En las tres partidas se verificaron los dos slots, con 14/14 sectores y checksum regional válido por slot. El formato físico se mantuvo en 131.072 B v16/AMND. En Johto, la generación 28 conserva la cuenta cerrada y el derecho pendiente. La generación 29 guarda los 10.000.000 ₽ abonados y el derecho consumido. La cartera se mantuvo en 5.061 ₽.

La primera prueba de combate detectó un identificador inválido en la ranura del segundo rival. La implementación final conserva el valor estándar de un combate individual. Los tres recorridos y ambas regresiones se probaron en la ROM final.

## Recursos y hashes

| Medición | 8.2 | 8.3 | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.187.688 B | 23.191.992 B | +4.304 B |
| EWRAM | 239.532 B | 239.552 B | +20 B |
| IWRAM | 28.228 B | 28.228 B | 0 B |
| SaveBlock2 | 3.924 B | 3.924 B | 0 B |
| Margen de SaveBlock2 | 44 B | 44 B | 0 B |
| Flash | 131.072 B | 131.072 B | 0 B |

El incremento de EWRAM corresponde al ticket de combate, al indicador de actividad y a su alineamiento. Los catálogos reutilizan equipos, retratos y escenarios de la ROM. Los terminales se añaden a los menús existentes sin assets gráficos nuevos.

| Artefacto | SHA-256 |
|---|---|
| ROM | `27ef5287e02a3ec3da78b28812e3c533c6703ccf90fb307e72d1466e66aafe76` |
| ELF | `11752e47c89d31a06a5bdcac2b15a60900a71b61e2eb0ff03a93d975fc1eb5c6` |
| Mapa de enlace | `477927120640c6d54616f6b6f17afe52c2f517d95ce58b955902a7d8b70c5d6d` |

## Reproducción

Desde `game/`, con el compilador ARM y mGBA headless activados. Las pruebas regionales usan el guardado propio de 8.2 en `.cache/phase8-2/competition.raw.sav` (SHA-256 `6a2c2ee9af7631b6a3a935d05615847c2afd65806bdf17eac5bba35c970b4fea`). El fixture prepara el equipo, las banderas de Liga y los saldos. Los cruces, las elecciones de menú, los combates y los resultados se ejecutan por la ruta jugable. Tras verificar las plantillas y el escalado, se aceleran los turnos de victoria reduciendo los PS del rival y preparando los parámetros de combate. En el caso de Johto se neutralizan los movimientos rivales para aislar la prueba del premio pendiente. El caso de derrota usa un movimiento de autosacrificio.

```sh
set -o pipefail
make modern -j8
python3 test/overworld/VerifyRegionalCatalogs.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/TestChampionshipPrizes.py

work=.cache/phase8-3
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_case() {
  name=$1
  suite=$2
  shift 2
  python3 test/overworld/NativeRunner.py run "test/overworld/lua/$suite.lua" pokemonworld.gba \
    "$@" --bundle "$work/bundle" --out "$work/runs" --case-name "$name" --timeout 660
}
for region in hoenn johto kanto; do
  run_case "cup-$region" RegionalTournaments .cache/phase8-2/competition.raw.sav \
    --env "PW_CUP=$region" | tee "$work/$region.log"
  case_dir="$(sed -n 's/^case-dir: //p' "$work/$region.log")"
  dd if="$case_dir/emulator/Verify1.sav" of="$work/$region.raw.sav" bs=131072 count=1 status=none
  python3 test/overworld/SavePatch.py "$work/$region.raw.sav"
done
run_case FrontierFacilityStress FrontierFacilityStress --env PW_CASE=dome
run_case battle-net BattleNetProcedural .cache/phase7-9-final/travel.raw.sav --env PW_BNET_ROOM=lv50
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
```

Las partidas instrumentales, ROM, ELF, mapa, capturas y logs de mGBA se conservan en la caché local.
