# 8.4 — Campeonato mundial

## Acceso, combates y cuadro

El encargado original del vestíbulo del Domo habilita el Mundial tras superar las tres Ligas. El menú permite confirmar o cancelar la inscripción, jugar o reanudar, consultar las cinco rondas, abandonar y reclamar premios. Participan 32 entrenadores, con cinco victorias individuales para el campeón y un intento por día virtual. La competición activa se conserva al cambiar de día y al guardar. El motor común resuelve los cruces NPC a partir de la semilla. Cualquier entrenador sorteado puede alcanzar la final.

Se usa el equipo activo de hasta seis Pokémon, con al menos uno apto para luchar. El escalado del 85–115 % tiene un máximo de nivel 100. Se conservan experiencia, evoluciones y curación tras la ronda. La derrota vuelve al mostrador y consume el intento. Los premios ordinarios del combate y el ahorro del 25 % quedan fuera de las rondas.

## Catálogo persistente

El catálogo mundial `0x104` contiene 37 identidades por edición. Referencia los 38 equipos de Hoenn, Johto y Kanto. Bruno, Lance y Koga comparten una plaza por personaje, con una de sus dos variantes determinada por la semilla. Rojo y Jessie completan la lista con equipos individuales completos de la ROM. En total hay 40 equipos reutilizables para 37 plazas. El sorteo elige 31 adversarios distintos por edición. El orden, las variantes y el identificador de catálogo forman parte del contrato de Guardar y Continuar.

Se comprueban los equipos antes de inscribir al jugador. La selección exige combates individuales, especies habilitadas y ausencia de legendarios, singulares y Arceus. Los equipos se cargan al entrar en combate. Los catálogos y los entrenadores de historia conservan sus datos. La restricción del catálogo mundial permite al jugador participar con sus legendarios habilitados.

## Premios y compatibilidad

La inscripción admite cuentas cerradas. Ganar genera un derecho a 30.000.000 ₽ íntegros al banco, además del título mundial, una Chapa Dorada y PB según la racha de 8.2. Una cuenta cerrada o con capacidad insuficiente conserva el derecho completo y bloquea la siguiente inscripción mundial. La Chapa se guarda como derecho pendiente si falta espacio en la mochila. El mostrador admite el cobro posterior del dinero y de las Chapas.

El Domo conserva el estado, los callbacks y los premios del Mundial anterior para partidas que ya lo tenían en curso. El mostrador original inicia las nuevas ediciones con el motor común. El Mundial previo acredita sus premios con las reglas de su edición. Se conservan las Chapas anteriores pendientes y el Domo convencional sigue su ruta habitual.

El registro común sigue ocupando 24 B de SaveBlock2 en 0xF3C. El formato físico mantiene v16/AMND, 131.072 B y sus offsets. Las generaciones 30 y 31 obtuvieron 14/14 sectores por slot y checksum regional válido. La primera conservó la cuenta cerrada, el premio bancario y tres Chapas pendientes. La segunda conservó el abono íntegro y los derechos consumidos, con 5.061 ₽ en la cartera en ambas. Al dañar un byte de competición de la generación 31, el juego recuperó el cuadro, el banco y los derechos de la generación 30.

## Validación dirigida

| Prueba | Resultado | Cobertura |
|---|---:|---|
| Mundial, abono inmediato | 17/17 | Tres Ligas, 32 nombres, nivel 100 con equipo de seis y un legendario, cinco rondas, reanudación, cambio de día, abono único, derrota y abandono |
| Mundial, premio pendiente | 18/18 | Cinco rondas con cuenta cerrada, mochila llena, título/PB, Chapas antiguas y nueva, falta de un Pokéyen de capacidad, abono exacto y cobro único |
| Combate de nivel 100 sin ajustes de combate | 6/6 | Se usó un equipo del guardado y se verificó la derrota y su efecto en el cuadro |
| Recuperación en mGBA | 3/3 | Continuar desde el slot anterior y consultar los premios pendientes en el mostrador |
| Reanudación del Mundial anterior | 12/12 | Partida pausada en 8.3, tres rondas restantes, título, dos Chapas, PB y acompañante |
| Interacción con el encargado | 16/16 | Aproximación real por cuatro lados, cancelación, posición del jugador y registros intactos |
| Copas de Hoenn, Johto y Kanto | 18/18, 16/16 y 14/14 | Combates, viaje, curación, experiencia, guardado y premios |
| Domo convencional y Battle Net Nivel 50 | 23/23 y 8/8 | Experiencia, rondas, restauración, pausas, reinicios y repetición según la modalidad |
| Catálogos enlazados | 38 regionales y 40 mundiales | 37 identidades para cada una de las ocho combinaciones de variantes mundiales |
| ABI, constantes y exclusión de Arceus | 85/85, 26/26 y 18/18 | Guardado, offsets y especies enlazadas |
| Scripts de premios del Domo | 12/12 | Conservación de derechos y entrega de Chapas |

Las diez victorias de los dos recorridos completos se obtuvieron con entradas reales del jugador y aceleración instrumental tras verificar los equipos de los rivales y sus niveles. Se redujeron los PS de los rivales y se ajustaron los parámetros de los turnos para aislar las pruebas de cuadro, guardado y premios. La partida del Mundial anterior se reprodujo en 8.3 tras poner su modo de inscripción en el fixture y guardar después de jugar la primera ronda. En los recorridos con el equipo de nivel 100 del guardado de 8.3, se usaron únicamente los controles durante el combate. Esas partidas terminaron en derrota y confirmaron la eliminación en el cuadro. Las victorias acreditadas corresponden a los recorridos acelerados. Se conservó la evidencia previa de 7/7 pruebas C del motor común de 8.2, cuyo código permanece intacto.

## Recursos y hashes

| Medición | 8.3 | 8.4 | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.191.992 B | 23.192.752 B | +760 B |
| EWRAM | 239.552 B | 239.552 B | 0 B |
| IWRAM | 28.228 B | 28.228 B | 0 B |
| SaveBlock2 | 3.924 B | 3.924 B | 0 B |
| Margen de SaveBlock2 | 44 B | 44 B | 0 B |
| Flash | 131.072 B | 131.072 B | 0 B |

Los combates reutilizan los recursos del motor. El cuadro usa un búfer local de 16 partidos para la ronda inicial. Se reutilizan los mapas, gráficos, sprites y ventanas de texto existentes.

| Artefacto | SHA-256 |
|---|---|
| ROM | `541d676d050aaa81f2e545f818e91bfc8239371dae7472ef408d7f2dd40adbbc` |
| ELF | `7a6c3d156b848c98c895ed5b29c6036b466581e9bf0e8ce268741857d66fe73c` |
| Mapa de enlace | `b66ff4cacb2df5129147dce4dd95fe54d0f9419d9480b0678ac8dad29f08b4d5` |

## Reproducción

Desde `game/`, con el compilador ARM y mGBA headless activados. El fixture de Kanto se obtiene de la ejecución de 8.3 y su SHA-256 es `d4e342d86c6da9c508a871dcf0433676e6a15362ea9db9e5c793b643aa660f69`. Se mantienen en la caché local las ROM, partidas, capturas y logs.

```sh
set -o pipefail
make modern -j8
python3 test/overworld/VerifyRegionalCatalogs.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/TestChampionshipPrizes.py
work=.cache/phase8-4
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/bundle"
run_case() {
  name=$1
  suite=$2
  shift 2
  python3 test/overworld/NativeRunner.py run "test/overworld/lua/$suite.lua" pokemonworld.gba \
    "$@" --bundle "$work/bundle" --out "$work/runs" --case-name "$name" --timeout 660
}
for mode in paid pending; do
  run_case "world-$mode" RegionalTournaments .cache/phase8-3/kanto.raw.sav \
    --env PW_CUP=world --env "PW_WORLD_MODE=$mode" | tee "$work/$mode.log"
done
pending_dir="$(sed -n 's/^case-dir: //p' "$work/pending.log")"
dd if="$pending_dir/emulator/Verify1.sav" of="$work/world-final.raw.sav" bs=131072 count=1 status=none
python3 test/overworld/VerifyCompetitionSave.py --world "$work/world-final.raw.sav" "$work/world-final-damaged.raw.sav"
run_case world-recovery RegionalTournaments "$work/world-final-damaged.raw.sav" \
  --env PW_CUP=world --env PW_WORLD_MODE=recovery
old=.cache/phase8-3/bundle-v2
python3 test/overworld/NativeRunner.py run test/overworld/lua/DomeLegacyWorld.lua "$old/pokemonworld.gba" \
  --bundle "$old" --out "$work/runs" --case-name legacy-export --timeout 660 \
  --env PW_LEGACY_WORLD=export | tee "$work/legacy-export.log"
legacy_dir="$(sed -n 's/^case-dir: //p' "$work/legacy-export.log")"
dd if="$legacy_dir/emulator/Verify1.sav" of="$work/legacy-paused.raw.sav" bs=131072 count=1 status=none
run_case legacy-resume DomeLegacyWorld "$work/legacy-paused.raw.sav"
PYTHONPATH=test/overworld python3 - <<'PYTHON'
from pathlib import Path
from SavePatch import ID_SB2, SECTOR_SIZE, Save
save = Save('.cache/phase8-3/hoenn.raw.sav')
assert save.active == 0 and save.slots[1]['status'] == 'OK'
save.flash[save.holder[ID_SB2] * SECTOR_SIZE] ^= 1
Path('.cache/phase8-4/natural.raw.sav').write_bytes(save.flash)
PYTHON
run_case world-unmodified RegionalTournaments "$work/natural.raw.sav" \
  --env PW_CUP=world --env PW_WORLD_MODE=natural --env PW_NATURAL_WAIT=97
for region in hoenn johto kanto; do
  run_case "cup-$region" RegionalTournaments .cache/phase8-2/competition.raw.sav --env "PW_CUP=$region"
done
run_case DomeRegistrarWalk DomeRegistrarWalk
run_case FrontierFacilityStress FrontierFacilityStress --env PW_CASE=dome
run_case battle-net BattleNetProcedural .cache/phase7-9-final/travel.raw.sav --env PW_BNET_ROOM=lv50
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
```
