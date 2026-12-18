# 7.5 — Consola doméstica de IV y EV

Base de implementación `2ee8fe97` con `adventura-7.4-stable` en `79fc5d74`. El cierre automático de 7.5 se aplica por la autorización del 2026-12-18 y por la validación del editor existente. 7.6 queda pendiente de autorización.

## Acceso y edición

La consola del dormitorio se activa con A, mirando al norte desde (10,5) hacia el mueble en (10,4). Requiere el acceso a la vivienda adquirida. El objeto portátil conserva su entrega original a las 24 medallas y funciona desde la bolsa o como objeto registrado.

El selector del equipo y la ventana de EV/IV Changer conservan su plantilla. La consola muestra el valor actual y el objetivo en la misma ventana. Arriba y abajo eligen la estadística. Izquierda y derecha ajustan un punto por pulsación y diez al mantener. START o un botón lateral cambia entre EV e IV. SELECT en la página EV prepara 85 por estadística, 510 en total. A confirma ambos grupos de valores y B descarta los cambios de ese ejemplar. Los cambios ya confirmados se conservan al salir.

| Referencia | Alcance acreditado |
|---|---|
| RF-27 | Selección por ranura del equipo activo, exclusión de huevos y edición de las seis estadísticas. IV de 0 a 31, EV de 0 a 252 por estadística y 510 en conjunto. |
| V32-07 | Edición desde la consola, gratuita, instantánea e ilimitada. Se reutilizan el selector, la ventana y las rutinas del editor portátil. |
| D-08 y §5.3 | El editor sustituye al entrenamiento temporal. El reparto equilibrado es opcional, usa el presupuesto completo y requiere confirmación. 510 se divide exactamente entre seis. |

Los 12 objetivos permanecen en la tarea de menú hasta confirmar. Se escriben los IV brutos y los EV mediante `SetMonData` y se recalcula una vez con `CalculateMonStats`. La consola conserva las marcas de Hiperentrenamiento. Los PS actuales se mantienen hasta el nuevo máximo, con 0 para un Pokémon debilitado. La prueba compara todos los datos no editables del ejemplar. El evento añade interacción al mueble existente sin cambiar ninguna casilla, gráfico o colisión.

## Validación dirigida

129/129 comprobaciones en mGBA en la compilación de 7.5. Las 11/11 comprobaciones adicionales de la línea base 7.4 sirven de comparación del objeto portátil.

| Caso | Resultado | Cobertura |
|---|---:|---|
| `console` | 39/39 | Carga de 7.4, acceso real sin insignias de Hoenn ni el objeto, ambos extremos de IV y EV, tope total, redistribución, reparto de 85, cancelación EV e IV, exclusión del huevo, dos ejemplares con el mismo aspecto, especie, PID y OT, datos protegidos, PS reducidos, debilitamiento y Guardar/Continuar. |
| `pc` | 8/8 | Depósito del ejemplar editado en el PC del chalet, retirada con los mismos IV y EV y guardado. |
| `travel` | 10/10 | Puertas reales y viajes hacia Johto, Kanto y Hoenn. Los 28 cultivos persisten junto con los datos editados. El primer uso del Pase asigna las identidades regionales que faltaban y actualiza sus checksums. Los demás datos de los Pokémon coinciden y los viajes siguientes preservan completos sus registros. |
| `recovery` | 3/3 | Continuar restaura los IV y EV previos al invalidar el sector que contiene los datos más recientes. También se comprueba que la consola no se activa con la bandera del chalet desactivada. |
| `portable` | 11/11 | El conservador del hub retiene el objeto a las 23 medallas y lo entrega a las 24. Funcionan los accesos por bolsa y como objeto registrado. |
| `chalet-services` | 35/35 | Cama, acompañante, PC, almacenamiento, objetos, correo, banco y Hall de la Fama. |
| `garden-regression` | 23/23 | Los 28 cultivos maduros, seis Pokémon de 64 × 64, diálogo, luz, lluvia, nieve, recorridos y Continuar. |

ABI 67/67, constantes 26/26, Arceus 18/18. Los slots de las generaciones 20 y 21 tienen 14/14 sectores válidos, checksum regional correcto y v16/AMND. La recuperación del slot anterior se comparó con los cuatro bloques de esa generación. Se verificaron también la isla, los interiores, la parcela y la carga de recursos BG. Los casos preparan el equipo, clima, permisos y posición inicial de algunas pruebas en copias desechables. La edición, el PC, el guardado y las puertas regionales se usan mediante el mando. El retorno final a la parcela prepara la llegada en el chalet antes de atravesar su puerta.

Las capturas de mGBA a 240 × 160 se guardaron en `/workspace/shared/Adventura-7.5/`. Incluyen la consola del dormitorio, los límites de EV, la edición de IV, el reparto equilibrado, el PC y el editor portátil.

## Recursos

| Recurso | 7.4 | 7.5 | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.181.332 B | 23.182.784 B | +1.452 B |
| EWRAM | 239.484 B | 239.484 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |
| SaveBlock1 / SaveBlock2 | 14.752 B / 3.892 B | 14.752 B / 3.892 B | 0 B |

| Escenario medido | Heap (B) | Sprites | OAM | Tiles OBJ | Paletas OBJ | Tareas |
|---|---:|---:|---:|---:|---:|---:|
| Editor portátil, 7.4 | 45.132 | 18 | 8 | 350 | 10 | 1 |
| Editor portátil, 7.5 | 45.132 | 18 | 8 | 350 | 10 | 1 |
| Consola doméstica | 45.132 | 18 | 10 | 334 | 9 | 1 |
| Regreso al dormitorio | 11.520 | 8 | 4 | 38 | 3 | 4 |

La consola reutiliza la ventana BG de 10 × 13 tiles de 8 × 8 píxeles y la tarea del editor. No introduce recursos gráficos ni asignaciones de heap adicionales. Las cifras son muestras de los escenarios indicados.

## Compilación y reproducción

Desde `game/`, con el compilador de GBA y mGBA Lua de 7.4. La copia de partida inicial de 7.4 corresponde a los primeros 131.072 B del guardado del caso `plots`. SHA-256 `9d73264b32ecd0a71337fc32b67f342671063eb16f5b1442d4b8d0635ab40b3d`. Para la regresión del chalet se usa la copia propia de 6.6 usada en la validación del chalet, SHA-256 `b3fed2cfe78f8ab32596bae5bb0198b7350df5f285f567374c6b74727bb460ce`.

~~~bash
make modern -j8
work=.cache/phase7-5
mature=.cache/phase7-4/mature.raw.sav
bedroom=.cache/phase6-7/own-6.6.raw.sav
stats=test/overworld/lua/PrivateChaletStats.lua
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 test/overworld/VerifyPrivateGardenCrops.py bg
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/review"
run_case() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/review" --out "$work/runs" \
    --timeout 180 --case-name "$name" "$@" >"$work/$name.log"
}
extract_flash() {
  local source
  source="$(sed -n 's/^case-dir: //p' "$work/$1.log")/emulator/Verify1.sav"
  dd if="$source" of="$work/$2.raw.sav" bs=131072 count=1 status=none
}
run_case console "$stats" pokemonworld.gba "$mature"
extract_flash console candidate
python3 test/overworld/VerifyPrivateChaletStatsSave.py "$work/candidate.raw.sav" "$work/candidate-damaged.raw.sav"
run_case recovery --env PW_CHALET_STATS_CASE=recovery "$stats" pokemonworld.gba "$work/candidate-damaged.raw.sav"
run_case pc --env PW_CHALET_STATS_CASE=pc "$stats" pokemonworld.gba "$work/candidate.raw.sav"
extract_flash pc candidate-after-pc
run_case travel --env PW_GARDEN_CROPS_CASE=travel --env PW_GARDEN_TRAVEL_PARTY=1 \
  test/overworld/lua/PrivateGardenCrops.lua pokemonworld.gba "$work/candidate-after-pc.raw.sav"
run_case portable --env PW_CHALET_STATS_CASE=portable "$stats" pokemonworld.gba "$mature"
run_case chalet-services test/overworld/lua/PrivateChaletServices.lua pokemonworld.gba "$bedroom"
run_case garden-regression --env PW_GARDEN_PARTY_CASE=stress --env PW_GARDEN_CROP_STRESS=1 \
  test/overworld/lua/PrivateGardenParty.lua pokemonworld.gba "$mature"
sha256sum pokemonworld.{gba,elf,map}
~~~

Para la comparación del objeto portátil, ejecutar el mismo caso con el bundle verificado `.cache/phase7-4/approved-review` y su ROM, con la misma copia de partida de 7.4.

| Artefacto | SHA-256 |
|---|---|
| ROM | `1c502f14cb3c50510e4e073d8adb08f1e1c65f01b3454295cad6b1793adc608f` |
| ELF | `7b7db373a7b305159196703850251948633ad5e6b9943f22a4141826a56fc5d5` |
| Mapa de enlace | `1cee99c25e7c2f1dd3be7c580c71d4195be21b277aba8d960588845ddba88209` |
