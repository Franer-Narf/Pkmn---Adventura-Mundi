# 7.1 — Parcela trasera del chalet

Candidato para aprobación visual sobre `e4099e67` (`adventura-6.9-stable`). Hoenn, Isla Privada. La parcela forma parte del chalet adquirido y reutiliza sus dos banderas de propiedad. El mapa es explorable y conserva al acompañante ordinario.

## Mapa y accesos

`MAP_PRIVATE_ISLAND_GARDEN` = `0x6503`, `LAYOUT_PRIVATE_ISLAND_GARDEN` = 1048. Sus **20 × 16 metatiles** dan 320 × 256 px y 320 casillas. La fila añadida al plano de 20 × 15 completa el remate de roca bajo el bosque y mantiene libre la franja de aproximación al sur de los bancales. Los planos usan coordenadas de mapa desde cero. El norte contiene la fachada de dos plantas, el centro contiene el jardín y el sur contiene el bosque y el límite de roca.

| Elemento | Coordenadas y comportamiento |
|---|---|
| Planta baja → parcela | Puerta norte (6,1), warp 2. Aproximación (6,2). Llega a (10,4), mirando al sur. |
| Parcela → planta baja | Puerta de madera (10,3), warp 0. Aproximación (10,4). Llega a (6,2), mirando al sur. |
| Bancal superior izquierdo | X 3–5, Y 5–6, 6 casillas. |
| Bancal superior derecho | X 14–16, Y 5–6, 6 casillas. |
| Bancal inferior izquierdo | X 2–5, Y 9–10, 8 casillas. |
| Bancal inferior derecho | X 14–17, Y 9–10, 8 casillas. |
| Pradera central despejada | Rectángulo X 7–12, Y 8–11, 24 casillas conectadas, además de los caminos contiguos. |
| Pozo de piedra | X 16–17, Y 2–3. Accesible desde (16,4) y (17,4). El cubo y la polea forman parte del dibujo. |
| Barrera inferior | Árboles completos en Y 12–13, remate de montaña en Y 14–15. |

Cada casilla de cultivo tiene al menos una aproximación cardinal conectada, incluso con las 28 casillas ocupadas. Los datos del mapa cierran todos los bordes. La parcela carece de encuentros, eventos de objeto, conexiones de borde y destinos de Vuelo o Teletransporte. El mapa exterior usa reloj, iluminación y meteorología de Hoenn.

La puerta norte de la planta baja conserva su blockdata cerrado. El script de carga le aplica el metatile animado de la otra puerta interior solo si `PrivateIsland_HasChalet()` confirma las dos propiedades. Los dos warps tienen un metatile de ancho y usan la animación original del motor. El PC, la cama, las otras puertas y los layouts existentes se conservan.

## Gráficos y capacidad

Se reutilizan GeneralNight, Rustboro, el juego de piedra, cristales, madera y tejas del chalet, los árboles originales completos, flores, césped, roca y las piezas de transición de camino de Isla Privada. La fachada posterior comparte materiales y ancho de nueve metatiles con la principal. Usa una vertiente larga, cuatro ventanas bajas con jardineras de madera y dos ventanas altas. El pozo, la tierra y las hojas animadas de la puerta son adaptaciones de 4 bpp. La tierra de bayas original se maneja como gráfico OBJ, por lo que la tierra preparada es un metatile de fondo sin objeto de cultivo. No se asignaron identificadores de plantas.

Rustboro pasa de 438 a 485 metatiles de 512. Se emplean 88 posiciones de 8 × 8 que estaban libres, con índice máximo BG 1006. Se conservan las definiciones, paletas y gráficos referenciados de los demás mapas. Quedan libres las ventanas de las animaciones de Rustboro y de puerta. Blockdata de 640 B y borde repetible de 8 B. Hay 846 B nuevos de definiciones y atributos antes del enlace y 768 B crudos para los tres fotogramas de la puerta. Los gráficos comparten las paletas existentes, incluida la paleta 6 del chalet.

**Previsión para 7.2 y 7.4.** El motor tiene 16 ranuras `ObjectEvent`, 64 sprites lógicos, 128 entradas OAM, 1.024 tiles OBJ de 4 bpp y 16 paletas OBJ físicas, algunas reservadas. Instanciar 28 plantas, seis Pokémon y el jugador como objetos independientes requeriría 35 ranuras simultáneas. Aun retirando al acompañante ordinario y sin contar otros efectos, quedarían como mucho nueve ranuras para plantas cuando estén activos los seis Pokémon y el jugador. La cámara puede mostrar la mayoría de los bancales a la vez. La futura decisión deberá separar el estado de las plantas de su representación y evaluar plantas en BG con interacción por coordenadas, o una cantidad acotada de objetos activos. Los 128 registros de bayas existentes requieren una auditoría de disponibilidad previa a asignar IDs. Validar equipos con especies grandes y paletas distintas, todas las plantas maduras, clima con partículas, cámara en el centro y efectos temporales. Las muestras de 7.1 no estiman un máximo de estos casos futuros.

## Resultados

- **26/26 aserciones mGBA específicas**. PrivateGarden 18/18, PrivateGardenLocked 3/3 y PrivateGardenRecovery 5/5. El recorrido, las puertas, el banco y Guardar/Continuar usaron controles del jugador. La prueba negativa preparó la ausencia de cada bandera e inició al jugador junto a la puerta. La prueba ambiental fijó dos valores del contador de tiempo y dejó que el motor calculara luz y clima. Durante el recorrido se observó el cambio ordinario de amistad por caminar. El estado íntegro del equipo se verificó entre guardado y reanudación dentro de cada generación.
- **17/17 aserciones mGBA de regresión** mediante PrivateChalet71 desde una partida 6.5. Se comprobaron los accesos originales, las puertas entre plantas, el paso del PC y el acompañante. La puerta nueva tiene su propia prueba. La cobertura de compras, ferri y bases secretas aprovecha las evidencias del cierre 6.9.
- VerifyPrivateGarden confirma 110 casillas de paso conectadas, 28 posiciones de cultivo accesibles, pozo abordable y límites sólidos. VerifyPrivateIsland preserva las 7.360 casillas exteriores, el solar, la costa, las colisiones, y los 260 registros de colisión y elevación de ambos interiores. ValidateMetatileBounds y ValidateScripts pasan sus comprobaciones sobre la referencia preexistente. ValidateDoorAnims cuenta 416 puertas estáticas animadas válidas, sin puertas animadas muertas. Sus ocho warps fuera de mapa ya estaban en la referencia. La puerta que se activa por script se comprobó en mGBA.
- ABI 63/63, constantes 26/26, exclusión compilada de Arceus 18/18. Dos slots con 14/14 sectores, checksums regionales y v16/AMND intactos. Se corrompió solo el sector bancario de la generación 18 para comprobar que mGBA recupera conjuntamente la generación 17.
- Generación 17 en planta baja (6,2), efectivo 5.001 ₽ y banco 799.999.998 ₽. Generación 18 en parcela (10,8), efectivo 5.002 ₽ y banco 799.999.997 ₽ tras una retirada por el PC doméstico. Ambas conservan propiedades, base decorada, decoración del dormitorio, equipo regional y cajas. El reloj y el acompañante se recuperan como parte de la misma generación.

## Reproducción

Desde `game/`. Preparar una copia desechable de 131.072 B del Verify1.sav final de Phase6Residential en 6.9, guardada como `$work/own-6.9.raw.sav`. La utilizada tiene SHA-256 `d4c178f466f03678e55f778b1e7a3730efd6abb5d22c6590d695ce34d6b97bbf`.

~~~bash
source /workspace/.adventura-tools/activate.sh
export MGBA_HEADLESS="$(cat /workspace/.adventura-tools/mgba-headless.path)"
work=.cache/phase7-1
mkdir -p "$work"
make modern -j8
sha256sum pokemonworld.{gba,elf,map}
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
for check in VerifyPrivateIsland VerifyPrivateGarden ValidateMetatileBounds ValidateScripts ValidateDoorAnims; do
  python3 "test/overworld/$check.py"
done
python3 test/overworld/RenderPrivateIsland.py "$work/parcela.png" --garden
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/release"
run_lua() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/release" --out "$work/runs" \
    --timeout 150 --case-name "$name" "$@" > "$work/$name.log"
}
lua=test/overworld/lua/PrivateGarden.lua
run_lua PrivateGarden "$lua" pokemonworld.gba "$work/own-6.9.raw.sav"
run_lua PrivateGardenLocked --env PW_GARDEN_CASE=locked "$lua" pokemonworld.gba "$work/own-6.9.raw.sav"
saved="$(sed -n 's/^case-dir: //p' "$work/PrivateGarden.log")/emulator/Verify1.sav"
python3 test/overworld/VerifyPrivateGardenSave.py "$saved" "$work/damaged.raw.sav"
oracle="$(sed -n 's/^GARDEN_ORACLE=//p' "$work/PrivateGarden.log")"
run_lua PrivateGardenRecovery --env PW_GARDEN_CASE=recovery --env "PW_GARDEN_ORACLE=$oracle" "$lua" pokemonworld.gba "$work/damaged.raw.sav"
run_lua PrivateChalet71 test/overworld/lua/PrivateChalet.lua pokemonworld.gba .cache/phase6-6/own-6.5.raw.sav
~~~

| Artefacto | SHA-256 |
|---|---|
| ROM | `c2ab0da3d267fdfa918ede1612df344c429b7bd2e59b4a4fa2c7030552821b1c` |
| ELF | `405c1381e01812152ab7ac930aaec502d8a7353e7bd045de06f88f8577830b1f` |
| Mapa de enlace | `44c2e7936132bfdfa46d05c5acdb9efd64ffce207fe3ee6b83b2d1c56cb5f4ee` |

Las capturas y la comparación esquemática con la lámina están en `/workspace/shared/Adventura-7.1/`. D-04 queda a la espera de la aprobación visual del mapa, su distribución y su conexión. La función del pozo y las mecánicas de las siguientes subtareas quedan pendientes.
