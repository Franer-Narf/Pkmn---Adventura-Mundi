# 7.4 — Jardín y cultivo de bayas

## Cierre estable

El 2026-12-18 se autorizó publicar el candidato `d81fe785` como `adventura-7.4-stable`. La etiqueta estable y `adventura-7.4-cultivo-bayas-WIP` identifican el mismo commit validado, sobre `adventura-7.3-stable` (`9ac1344b`). El cierre documental queda en su commit posterior en `main`.

Se conservaron la implementación y los recursos gráficos. Se verificaron los tres SHA-256 de la compilación validada y se reutilizaron sus 192/192 comprobaciones de mGBA y las 50/50 del ciclo repetido con el RTC desactivado. [Criterios y resultados](#validación-dirigida)

## Cultivo y trazabilidad

| Referencia | Alcance aprobado |
|---|---|
| RF-25.a | El botón A frente a la tierra fértil abre el diálogo y el bolsillo original de bayas. Cada posición admite plantar, regar con la Regadera Wailmer, cosechar y volver a plantar. El consumo de semilla y el abono de la cosecha se confirman junto con el cambio del registro. Las cancelaciones y la falta de espacio en la mochila conservan los objetos y el cultivo. |
| RF-25.b | Las 28 plantas conservan su identidad, fase, tiempo pendiente, riego y rendimiento al cambiar de mapa, viajar entre regiones y guardar. Las plantas y la mochila se recuperan juntas al restaurar la generación anterior. |
| RF-25.c y D-06 | Se usan los tiempos y rendimientos de Gen 3, los cuatro tramos originales de riego y el servicio de minutos jugados de la Fase 2. La lluvia y la iluminación conservan el tratamiento gráfico del escenario. La configuración original carece de riego automático por lluvia. |
| RF-25.d | Cada planta madura permanece disponible hasta cosecharla. Se aplica la madurez indefinida del motor a los registros privados. Los cultivos regionales conservan su ciclo original. |

Las posiciones superiores son X 3–5 y 14–16, Y 5–6. Las inferiores son X 2–5 y 14–17, Y 9–10. Los 28 suelos fértiles siguen siendo sólidos y se alcanzan por sus perímetros. El pozo conserva su función ornamental. Los mapas, layouts, gráficos compartidos, colisiones y objetos de la parcela coinciden con 7.3.

En partidas de propietarios antiguas con el reloj de la habitación por configurar, el servicio central avanza el huerto con minutos jugados. Conserva la activación original del crecimiento regional. Un minuto igual o anterior al último procesado queda sin aplicar. Los saltos largos respetan el rendimiento calculado al madurar y la recogida puede hacerse en una visita posterior.

## Auditoría y asignación del guardado

Se cruzaron las constantes, todos los objetos de bayas en los mapas, las instrucciones `setberrytree` y la reconciliación al cargar. Los 120 IDs activos son 1–56 y 58–89 (Hoenn), 90–100 y 113–121 (Johto), 102–103, 105–112 y 123–124 (Kanto). Se preserva el contrato de los cinco IDs restantes 0, 57, 101, 104 y 122. La cola declarada libre contiene 125–127. En 7.3, `git grep reservedUnionRoomChat adventura-7.3-stable -- game` devuelve exclusivamente la declaración del campo. Los 212 B carecían de lectores, escritores y dependencias activas.

| Intervalo de SaveBlock1 | Uso | Bytes |
|---|---|---:|
| 0x1E84–0x1E9B | Tres registros nativos 125–127 | 24 |
| 0x38A0–0x3967 | 25 registros adicionales del mismo tipo `BerryTree` | 200 |
| 0x3968–0x396B | Marcador de inicialización `GRD4` | 4 |
| 0x396C–0x3973 | Reserva libre | 8 |

El acceso por índice se limita a 0–27. Al iniciar una partida o cargar un slot v16/AMND admitido sin `GRD4`, se ponen a cero los 28 registros y se inicializa el marcador en memoria. Una carga posterior conserva los cultivos válidos y descarta estados privados inválidos. La migración no escribe al archivo hasta que se guarda por el flujo normal. Se mantiene la reserva independiente del antiguo Record Mixing Gift de 16 B. [Inventario y retorno a versiones anteriores](SAVE_COMPATIBILITY.md)

## Validación dirigida

192/192 comprobaciones de mGBA, además de la repetición 50/50 con el RTC desactivado.

| Caso de mGBA | Comprobaciones | Cobertura |
|---|---:|---|
| Ciclo y migración | 50/50 | Carga de 7.3 con residuos, riego por diálogo y por Regadera registrada, 28 aproximaciones reales, Cheri y Lum en fases simultáneas, reloj repetido o atrasado, saltos de 120.000 minutos, cancelación, mochila llena, cosecha exacta, nueva plantación y Continuar desde el chalet. |
| RTC ausente | 50/50 | Repetición del ciclo anterior con hardware RTC desactivado en mGBA. La flash producida mide 131.072 B, sin datos de RTC anexos. |
| Guardado de plantación y cosecha | 4/4 y 4/4 | Guardado antes y después de operar en las dos zonas de almacenamiento, con el consumo de semillas y rendimiento exactos. |
| Recuperación de plantación y cosecha | 3/3 y 3/3 | Continuar restaura ambos registros y la mochila del slot anterior después de invalidar el sector más reciente. |
| Viajes | 6/6 | Pase del Hub y puertas reales a Johto, Kanto y Hoenn con las 28 plantas maduras. Se comparan los 224 B de los 28 registros del huerto. |
| Cultivo regional | 10/10 | Recolección y nueva plantación mediante los guiones originales de tres árboles de Hoenn, Johto y Kanto. Se verifica la independencia del huerto privado. |
| Parcela y seis Pokémon grandes | 24/24 y 23/23 | Recorrido de la parcela, 28 plantas maduras con seis especies de 64 × 64 y seis paletas distintas, perímetros transitables, reacciones, clima diurno y nocturno, nieve y Continuar. |
| Interacciones, regalos y acompañante | 11/11, 17/17 y 37/37 | Selección individual, oportunidades compartidas de regalo, regreso al chalet y comportamiento ordinario del acompañante. |

La prueba conduce con el mando para interactuar, plantar, regar, cosechar, atravesar puertas y guardar. Las copias desechables preparan bayas, equipo, clima, permisos de viaje, la aproximación a los árboles regionales y los minutos de prueba. En el retorno a Hoenn, la puerta regional se recorre en juego y se prepara la posición en el chalet antes de cruzar la puerta de la parcela. Las 50 aserciones del caso sin RTC repiten el mismo ciclo con otra configuración.

Sonda ABI 67/67, constantes 26/26, exclusión de Arceus 18/18. El verificador de parcela confirma 118 casillas conectadas, un perímetro de paso en cada bancal, acceso a cada posición ocupada y 24 casillas despejadas en la pradera. Cada slot comprobado conserva los 14/14 sectores, v16/AMND y checksums. Las generaciones 19 y 20 contienen el estado antes y después de plantar, con seis y cuatro bayas en la mochila respectivamente. Las 21 y 22 contienen el estado antes y después de cosechar, con cuatro y ocho bayas. En las copias dañadas, el inspector compara íntegros SaveBlock1, SaveBlock2, SaveBlock3 y las cajas con la generación anterior. La recuperación de la plantación invalida el sector de los tres registros de cola y la de la cosecha, el sector de la reserva reasignada.

## Gráficos y recursos

Se reutilizan los suelos de 7.1, los gráficos de brotes y arbustos de bayas del motor, y el tratamiento de luz y clima del mapa. Una hoja indexada local aporta el detalle de la semilla y seis colores de fruto según el tipo de baya. La tierra base conserva su metatile y las plantas se dibujan en su capa BG superior transparente. El dibujo consume 40 tiles de 8 × 8 a 4 bpp (1.280 B de VRAM BG) y una paleta local de 16 colores (32 B). La comprobación de VRAM cruza los índices 836–875 y la paleta 12 con todos los metatiles del jardín, sus bordes y las ventanas de animación. La iluminación y el clima tiñen la paleta base de los cultivos. Rustboro mantiene sus 500/512 metatiles. El huerto consume cero metatiles registrados, cero objetos, cero sprites, cero tiles o paletas OBJ y ninguna tarea adicional.

| Recurso enlazado | 7.3 | 7.4 estable | Diferencia |
|---|---:|---:|---:|
| ROM | 23.177.012 B | 23.181.332 B | +4.320 B |
| EWRAM | 239.484 B | 239.484 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |
| SaveBlock1 / SaveBlock2 | 14.752 B / 3.892 B | 14.752 B / 3.892 B | 0 B |

| Escenario con seis Pokémon de 64 × 64 | Heap (B) | Sprites | OAM | Tiles OBJ | Paletas OBJ | Tareas |
|---|---:|---:|---:|---:|---:|---:|
| Lluvia diurna | 11520 | 42 | 19 | 454 | 8 | 4 |
| Lluvia nocturna | 11520 | 42 | 18 | 454 | 8 | 4 |
| Interacción con lluvia diurna | 11568 | 43 | 22 | 458 | 9 | 7 |
| Interacción con lluvia nocturna | 11568 | 43 | 22 | 458 | 9 | 6 |
| Menú principal | 12532 | 50 | 22 | 870 | 9 | 5 |
| Nieve | 11520 | 21 | 17 | 409 | 8 | 4 |

La interacción registra el máximo observado por fotograma. Las filas de campo y menú registran muestras de los escenarios indicados. El límite del motor permanece en 16 ObjectEvent, 64 sprites, 128 OAM, 1.024 tiles y 16 paletas OBJ. Con las 28 plantas activas se observaron siete objetos de campo.

Las capturas originales de mGBA son de 240 × 160. Los montajes utilizan dos encuadres por hora para mostrar los cuatro bancales, ya que el ancho entre los extremos supera la pantalla nativa. Se guardan en `/workspace/shared/Adventura-7.4/` y las imágenes sueltas mantienen la resolución original.

## Compilación y reproducción

Desde `game/`, con el compilador de GBA y mGBA Lua anteriores. Preparar `own-7.3.raw.sav` copiando los primeros 131.072 B del guardado del caso `integration` de 7.3. Su SHA-256 es `05d00ba2aa9122ec33043dcd89836fe433fb0a603b017e8573e1f3843e20f6dd`. Para la regresión residencial se reutiliza la copia de 6.9 descrita en 7.1.

~~~bash
make modern -j8
work=.cache/phase7-4
legacy=test/overworld/VerifyPrivateGardenCrops.py
crops=test/overworld/lua/PrivateGardenCrops.lua
party=test/overworld/lua/PrivateGardenParty.lua
fixture=.cache/phase7-1/own-6.9.raw.sav
story=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateGarden.py
python3 "$legacy" bg
python3 "$legacy" legacy "$work/own-7.3.raw.sav" "$work/residual-7.3.raw.sav"
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_case() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" \
    --timeout 180 --case-name "$name" "$@" > "$work/$name.log"
}
extract_flash() {
  local source
  source="$(sed -n 's/^case-dir: //p' "$work/$1.log")/emulator/Verify1.sav"
  dd if="$source" of="$work/$2.raw.sav" bs=131072 count=1 status=none
}
run_case plots --env PW_GARDEN_RESIDUE=1 "$crops" pokemonworld.gba "$work/residual-7.3.raw.sav"
mkdir -p "$work/no-rtc/mgba"
printf '[override.BPEE]\nhardware=0\n' >"$work/no-rtc/mgba/config.ini"
(XDG_CONFIG_HOME="$(realpath "$work/no-rtc")" run_case no-rtc --env PW_GARDEN_RESIDUE=1 \
  "$crops" pokemonworld.gba "$work/residual-7.3.raw.sav")
extract_flash plots mature
run_case crop-stress --env PW_GARDEN_PARTY_CASE=stress --env PW_GARDEN_CROP_STRESS=1 \
  "$party" pokemonworld.gba "$work/mature.raw.sav"
run_case crop-travel --env PW_GARDEN_CROPS_CASE=travel "$crops" pokemonworld.gba "$work/mature.raw.sav"
run_case conventional-crops --env PW_GARDEN_CROPS_CASE=regional "$crops" pokemonworld.gba "$work/mature.raw.sav"
run_case planted --env PW_GARDEN_CROPS_CASE=plant "$crops" pokemonworld.gba "$work/residual-7.3.raw.sav"
extract_flash planted planted
python3 "$legacy" plant "$work/planted.raw.sav" "$work/damaged-plant.raw.sav"
run_case recover-plant --env PW_GARDEN_CROPS_CASE=recover-plant "$crops" pokemonworld.gba "$work/damaged-plant.raw.sav"
run_case harvested --env PW_GARDEN_CROPS_CASE=harvest "$crops" pokemonworld.gba "$work/planted.raw.sav"
extract_flash harvested harvested
python3 "$legacy" harvest "$work/harvested.raw.sav" "$work/damaged-harvest.raw.sav"
run_case recover-harvest --env PW_GARDEN_CROPS_CASE=recover-harvest "$crops" pokemonworld.gba "$work/damaged-harvest.raw.sav"
run_case integration test/overworld/lua/PrivateGarden.lua pokemonworld.gba "$fixture"
for mode in interactions gifts; do
  run_case "$mode" --env "PW_GARDEN_PARTY_CASE=$mode" "$party" pokemonworld.gba "$fixture"
done
run_case follower test/overworld/lua/FollowerInteractions.lua pokemonworld.gba "$story"
sha256sum pokemonworld.{gba,elf,map}
~~~

| Artefacto | SHA-256 |
|---|---|
| ROM | `8456df99d74f5e792892b7646bfdfc42782b50d692a92987c8f910b04a6ecfe0` |
| ELF | `b67a514280a74d5f63536bcc88bb4cbdd6fe4cf6cd8c94bcbd94e9697e21d045` |
| Mapa de enlace | `8c7c7bae04be3d51c02213b6953fa3c0f573423e09e908b6fdf7506b5311e673` |
