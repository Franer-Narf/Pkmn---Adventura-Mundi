# 7.3 — Interacción individual en la parcela

## Cierre estable

La aprobación visual y funcional del 2026-12-18 corresponde a `5275a62a` (`adventura-7.3-interacciones-parcela-WIP`), sobre `e215f0c0` (`adventura-7.2-stable`). `adventura-7.3-stable` identifica el cierre documental de ese candidato. La implementación, el mapa y los recursos gráficos conservan exactamente los archivos aprobados.

Se verificaron los SHA-256 de la ROM, el ELF y el mapa de enlace. Los 14 registros existentes de mGBA corresponden a esa ROM y suman 180/180 comprobaciones. El cultivo de 7.4 queda pendiente de autorización expresa.

## Interacción y trazabilidad

| Referencia | Alcance acreditado en 7.3 |
|---|---|
| RF-24 y V32-06 | El botón A se dirige al Pokémon que ocupa la casilla lógica frente al jugador. El identificador temporal del objeto resuelve su ranura del equipo activo, también si dos ejemplares tienen la misma especie, PID y OT. La representación y las reacciones siguen admitiendo Pokémon debilitados y excluyen huevos. |
| 5.7 y 5.8 | `ChooseFollowerAction` utiliza la amistad, la salud, el clima y el contexto con los mensajes y reacciones existentes. El objeto seleccionado recibe el icono y su animación. Al terminar el diálogo, el paseo autónomo se reanuda. |

El bloqueo y la liberación del diálogo usan el flujo original. Los movimientos, sus esperas y los iconos apuntan al identificador del objeto seleccionado. Dentro de la parcela, las reacciones que normalmente atraviesan una casilla vecina usan saltos, temblores o gestos en la propia casilla. Conservan el mensaje y el icono originales. El solapamiento gráfico ocasional de 7.2 se conserva y la selección se realiza por casilla lógica. Los archivos del mapa de 20 × 16, sus gráficos y colisiones coinciden con 7.2.

El contador de regalos es el mismo del acompañante y se satura a los 128 pasos válidos. La siguiente tirada cuesta la oportunidad completa, también cuando falla o la mochila no admite la baya. La probabilidad es del 5 % hasta 80 puntos, del 10 % entre 81 y 170 y del 15 % desde 171. Cambiar de equipo, pasar por la puerta o volver a hablar no genera crédito. Continuar reinicia el contador temporal, tal como en el acompañante original. El guardado conserva las bayas recibidas y la amistad aplica las reglas ordinarias del juego.

## Validación dirigida

180/180 comprobaciones en 14 casos de mGBA sobre la ROM de este candidato.

| Caso | Resultado | Cobertura |
|---|---:|---|
| Parcela, `interactions` | 11/11 | Dos Lugia inicialmente idénticos, solapamiento parcial, destino distinto de los iconos, apodos y veneno por ranura, animación en el sitio, reanudación, Rayquaza debilitado y equipo de tres con huevo. |
| Parcela, `gifts` | 17/17 | Umbrales de 5, 10 y 15 %, misma especie con distinta amistad, una tirada compartida, mochila llena, 128 pasos reales, cambios de escena y Save/Continue, crédito compartido con el acompañante al regresar. |
| Parcela, `teams`, `stress` | 23/23, 19/19 | Equipos de uno, tres y seis, selección y reordenación, clima diurno y nocturno con lluvia y seis sprites de 64 × 64, accesos a bancales y pozo. |
| Parcela, `pc`, `hatch`, `evolve` | 11/11, 4/4, 7/7 | Objetivos de diálogo después de depositar y retirar en el PC del chalet, actualización por eclosión y Piedra Trueno. |
| Parcela, `legacy73` | 2/2 | Continuar desde un guardado de 7.2, conservar saldos e interactuar con el equipo reconstruido. |
| Parcela, `integration`, `ownership`, `recovery` | 24/24, 3/3, 5/5 | Recorrido, acceso por propiedad, ambos slots y recuperación de la generación anterior. |
| Acompañante, `conventional`, `context`, `followerbattle` | 37/37, 13/13, 4/4 | Diálogo, regalos, clima, contextos y sustitución del compañero ordinario tras debilitarse. |

Las puertas, caminatas, interacciones, cambios del equipo y guardados se ejecutan por sus rutas de juego. Los casos preparan el equipo, el clima, los valores próximos a los umbrales de amistad y las tiradas deterministas en copias desechables. Los 128 pasos del recorrido se introducen con el mando. El ABI registra 63/63 comprobaciones y las constantes 26/26. Ambos slots tienen 14/14 sectores con checksums válidos. La generación 17 se recupera íntegra tras dañar el sector bancario de la generación 18. El formato v16/AMND se conserva y la exclusión de Arceus pasa 18/18. Pasan los verificadores de la isla, la parcela y las reacciones.

## Memoria y recursos

| Recurso enlazado | 7.2 | 7.3 WIP | Diferencia |
|---|---:|---:|---:|
| ROM | 23.176.588 B | 23.177.012 B | +424 B |
| EWRAM | 239.484 B | 239.484 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |
| SaveBlock2 | 3.892 B | 3.892 B | 0 B |

| Escena con seis Pokémon de 64 × 64 | Heap (B) | Sprites | OAM | Tiles OBJ | Paletas OBJ | Tareas |
|---|---:|---:|---:|---:|---:|---:|
| Lluvia diurna, interacción | 11.568 | 43 | 22 | 458 | 9 | 6 |
| Lluvia nocturna, interacción | 11.568 | 43 | 22 | 458 | 9 | 5 |
| Parcela, menú principal | 12.532 | 50 | 24 | 870 | 9 | 5 |

Las filas de interacción recogen el máximo por recurso medido fotograma a fotograma durante la reacción y la presentación del diálogo. El menú es una muestra adicional, con 870 de 1.024 tiles OBJ. Fuera de la parcela se observaron hasta 38 entradas OAM bajo la lluvia durante la regresión del acompañante. Los máximos corresponden a los escenarios ejecutados. El límite de cada recurso del motor se conserva.

## Compilación y reproducción

Desde `game/`, con el compilador de GBA y mGBA Lua configurados. Usar la copia propia de 6.9 de [7.2](PHASE7_2.md#reproducción) para las pruebas de la parcela. Para `legacy73`, copiar los primeros 131.072 B del guardado de integración de 7.2, SHA-256 `05d00ba2aa9122ec33043dcd89836fe433fb0a603b017e8573e1f3843e20f6dd`.

~~~bash
make modern -j8
work=.cache/phase7-3
mkdir -p "$work"
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 test/overworld/AuditFollowerReactions.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_case() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" \
    --timeout 150 --case-name "$name" "$@" > "$work/$name.log"
}
party=test/overworld/lua/PrivateGardenParty.lua
garden=test/overworld/lua/PrivateGarden.lua
follower=test/overworld/lua/FollowerInteractions.lua
fixture=.cache/phase7-1/own-6.9.raw.sav
story=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
for mode in interactions gifts teams stress pc hatch evolve; do
  run_case "$mode" --env "PW_GARDEN_PARTY_CASE=$mode" "$party" pokemonworld.gba "$fixture"
done
run_case legacy73 --env PW_GARDEN_PARTY_CASE=legacy73 "$party" pokemonworld.gba "$work/own-7.2.raw.sav"
run_case integration "$garden" pokemonworld.gba "$fixture"
saved="$(sed -n 's/^case-dir: //p' "$work/integration.log")/emulator/Verify1.sav"
python3 test/overworld/VerifyPrivateGardenSave.py "$saved" "$work/damaged.raw.sav"
oracle="$(sed -n 's/^GARDEN_ORACLE=//p' "$work/integration.log")"
run_case recovery --env PW_GARDEN_CASE=recovery --env "PW_GARDEN_ORACLE=$oracle" "$garden" pokemonworld.gba "$work/damaged.raw.sav"
run_case ownership --env PW_GARDEN_CASE=locked "$garden" pokemonworld.gba "$fixture"
run_case conventional "$follower" pokemonworld.gba "$story"
run_case context --env PW_FOLLOW_AUDIT=1 "$follower" pokemonworld.gba "$story"
run_case followerbattle --env PW_FOLLOW_CASE=battle test/overworld/lua/FollowerPartyReorder.lua pokemonworld.gba "$story"
sha256sum pokemonworld.{gba,elf,map}
~~~

| Artefacto | SHA-256 |
|---|---|
| ROM | `f8651f32bb7ca72d47bd73d06d5fabca9d62983e5b764cab539fe59afae64750` |
| ELF | `4ad1b87f4f9eeeee1249caf6733a554441bccea20dee6509662bcf2ba387cd58` |
| Mapa de enlace | `53728e4f453eee16bb82afca774edc388c7d3bcc6447de4a67c5283ad53378b9` |

Las capturas de 240 × 160 y el GIF de mGBA están en `/workspace/shared/Adventura-7.3/`.
