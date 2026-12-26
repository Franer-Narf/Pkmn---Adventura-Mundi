# 7.2 — Equipo activo en la parcela

## Cierre estable

La aprobación visual expresa del 2026-12-18 corresponde al commit `30b27d1b` (`adventura-7.2-pokemon-parcela-WIP`), sobre `34eed0b3` (`adventura-7.1-stable`). Se acepta el solapamiento visual ocasional de los Pokémon grandes con el movimiento y las colisiones ya acreditados. La etiqueta `adventura-7.2-stable` identifica el cierre documental de ese candidato.

Se verificaron los SHA-256 de la ROM, el ELF y el mapa de enlace contra la compilación validada. Los diez registros existentes corresponden a la misma ROM y suman 97/97 comprobaciones en mGBA. El cierre solo modifica documentación. La parcela de 20 × 16 y sus recursos mantienen la identidad de los archivos aprobados.

| Referencia | Alcance que cierra 7.2 | Evidencia |
|---|---|---|
| RF-24 | Representación de hasta seis Pokémon no huevo, identidad por ranura del equipo activo y movimiento libre con colisiones dentro de la pradera. | `teams`, `stress`, recorrido y recuperación en `PrivateGarden`. |
| V32-06 | Representación temporal del equipo activo, actualización tras cambios de equipo y restauración del acompañante. | `teams`, `pc`, `hatch`, `evolve`, `legacy` y `FollowerPartyReorder`. |

Las interacciones individuales y la oportunidad compartida de regalo tras 128 pasos válidos corresponden a 7.3, pendiente de autorización expresa.

## Comportamiento

En `MAP_PRIVATE_ISLAND_GARDEN` (0x6503, layout 1048), cada identificador temporal 128–133 corresponde a la ranura real del equipo activo. Se incluyen los Pokémon debilitados y se omiten los huevos. Dos Pokémon con el mismo PID, OT y rasgos gráficos siguen ocupando ranuras distintas. Se reutilizan `SpeciesToGraphicsInfo`, los sprites y paletas del acompañante y los sustitutos del motor. El censo conserva 565 entradas directas (550 de 32 × 32 y 15 de 64 × 64), 26 sustitutos y 70 tablas de variante femenina.

El movimiento autónomo del motor aplica pausas y colisiones en la pradera X 7–12, Y 8–11. La puerta, su llegada, el pozo y los perímetros de los bancales quedan fuera del área de movimiento. Hay 118 casillas transitables conectadas. Se conservan las 320 casillas del mapa y sus recursos. Los sprites grandes pueden solaparse visualmente durante el movimiento. Su colisión sigue ocupando una casilla por Pokémon.

En la parcela se suspende el acompañante ordinario y se conserva la selección en 0x93. Al salir se aplican las reglas originales, incluida la sustitución temporal de un Pokémon debilitado. Los objetos se reconstruyen al cargar la parcela y al volver al campo tras los cambios del equipo. Las posiciones de los objetos quedan fuera de la captura de guardado y se eligen de nuevo al continuar. El botón A sobre estos objetos carece de diálogo en 7.2.

## Validación dirigida en mGBA

| Caso | Resultado | Cobertura |
|---|---:|---|
| `teams` | 23/23 | Uno, tres y seis. Huevos, debilitados, duplicados exactos, variantes femenina, variocolor y regional, reordenación, selección del acompañante y retorno al chalet. |
| `stress` | 16/16 | Seis especies de 64 × 64 con seis paletas distintas, lluvia de día y noche, nieve, menú, movimiento, colisiones y vuelta completa a cada bancal y al pozo. |
| `pc` | 9/9 | Depósito y retirada desde el PC doméstico real. Correspondencia con las cajas, identidad del Pokémon retirado y actualización al volver a la parcela. |
| `hatch` y `evolve` | 4/4 y 7/7 | Eclosión por pasos y evolución de Pikachu con Piedra Trueno desde la bolsa. Actualización al volver al campo. |
| `legacy` | 2/2 | Partida propia de 7.1 guardada en la parcela, con saldo y selección conservados. |
| `PrivateGarden` | 24/24 | Recorrido de la parcela, Guardar/Continuar y regreso al chalet con el equipo reconstruido. |
| `PrivateGarden` (`recovery`, `locked`) | 5/5 y 3/3 | Recuperación de la generación anterior y acceso condicionado a la propiedad. |
| `FollowerPartyReorder` (`battle`) | 4/4 | Acompañante ordinario tras debilitarse en combate. |

ABI 63/63, constantes 26/26, exclusión de Arceus 18/18 y 14/14 sectores con checksums válidos por slot. La recuperación de las generaciones 17 y 18 acredita v16/AMND, ubicación, efectivo, banco, propiedades y equipo. El verificador compara además cajas, equipos regionales y los datos de la base secreta entre ambos slots. Los verificadores de la isla y de la parcela pasan sobre los recursos aprobados en 7.1. Se reutiliza la evidencia de 7.1 sobre la fachada, el pozo, los gráficos del chalet y sus servicios.

## Recursos

| Recurso enlazado | 7.2 | Diferencia frente a 7.1 |
|---|---:|---:|
| ROM | 23.176.588 B | +1.008 B |
| EWRAM | 239.484 B | 0 B |
| IWRAM | 28.204 B | 0 B |
| SaveBlock2 | 3.892 B | 0 B, margen de 76 B |
| Tiles, metatiles, paletas y sprites añadidos a la ROM | 0 | 0 |

| Escena con seis Pokémon de 64 × 64 | Heap (B) | Sprites | OAM | Tiles OBJ | Paletas OBJ | Tareas |
|---|---:|---:|---:|---:|---:|---:|
| Lluvia diurna | 11.520 | 42 | 18 | 454 | 8 | 4 |
| Lluvia nocturna | 11.520 | 42 | 19 | 454 | 8 | 4 |
| Menú principal | 12.532 | 50 | 24 | 870 | 9 | 5 |
| Nieve | 11.520 | 21 | 17 | 409 | 8 | 4 |

Los siete objetos del escenario de campo dejan nueve de las 16 ranuras ObjectEvent libres. Las escenas tabuladas usan hasta 50/64 sprites, 24/128 entradas OAM, 870/1.024 tiles OBJ, 9/16 paletas OBJ y 5/16 tareas. Son muestras de esos recorridos. El motor libera la reserva de paletas en campo en este recorrido y la prueba comprueba seis paletas diferentes entre los Pokémon. Sigue pendiente elegir y medir la representación de 28 plantas en 7.4. Las plantas, el jugador y seis Pokémon sumarían 35 objetos si se les asignara uno por casilla.

## Reproducción

Desde `game/`, con el compilador y mGBA Lua ya configurados. Los casos se ejecutaron con un fixture propio de 6.9 en el chalet (2,8), SHA-256 `d4c178f466f03678e55f778b1e7a3730efd6abb5d22c6590d695ce34d6b97bbf`. Para `legacy` usar los primeros 131.072 B del guardado final del recorrido estable de 7.1, SHA-256 `e6abe0efee2b08f69fb220cfe4fe31cc1caf5c64c533e5d6ccf43c90edb67832`. El equipo, el clima y el inventario se preparan en el emulador. Las puertas, el movimiento, los menús, las cajas, Guardar/Continuar, la eclosión y la evolución se ejecutan por sus rutas de juego.

~~~bash
make modern -j8
work=.cache/phase7-2
mkdir -p "$work"
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/current-release"
run_lua() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/current-release" \
    --out "$work/runs" --timeout 150 --case-name "$name" "$@" > "$work/$name.log"
}
party=test/overworld/lua/PrivateGardenParty.lua
garden=test/overworld/lua/PrivateGarden.lua
fixture=.cache/phase7-1/own-6.9.raw.sav
for mode in teams stress pc hatch evolve; do
  run_lua "$mode" --env "PW_GARDEN_PARTY_CASE=$mode" "$party" pokemonworld.gba "$fixture"
done
run_lua legacy --env PW_GARDEN_PARTY_CASE=legacy "$party" pokemonworld.gba "$work/own-7.1.raw.sav"
run_lua integration "$garden" pokemonworld.gba "$fixture"
saved="$(sed -n 's/^case-dir: //p' "$work/integration.log")/emulator/Verify1.sav"
python3 test/overworld/VerifyPrivateGardenSave.py "$saved" "$work/damaged.raw.sav"
oracle="$(sed -n 's/^GARDEN_ORACLE=//p' "$work/integration.log")"
run_lua recovery --env PW_GARDEN_CASE=recovery --env "PW_GARDEN_ORACLE=$oracle" "$garden" pokemonworld.gba "$work/damaged.raw.sav"
run_lua ownership --env PW_GARDEN_CASE=locked "$garden" pokemonworld.gba "$fixture"
run_lua followerbattle --env PW_FOLLOW_CASE=battle test/overworld/lua/FollowerPartyReorder.lua \
  pokemonworld.gba ../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
sha256sum pokemonworld.{gba,elf,map}
~~~

| Artefacto | SHA-256 |
|---|---|
| ROM | `5ed736b8c54dfa336a4b6074cd876933be427a4905db5f61921d1d914bd2dd0f` |
| ELF | `09a775dceb04a7195b7c7d1b7d1bd903fd6420e86346d1e92f06ca160b5b444d` |
| Mapa de enlace | `fa9489a3fd14582471c423f4c126ab0a64cf8efc94a7ac6da59c24f1f8ed27d0` |

Capturas nativas de mGBA a 240 × 160 y secuencia de movimiento en `/workspace/shared/Adventura-7.2/`.
