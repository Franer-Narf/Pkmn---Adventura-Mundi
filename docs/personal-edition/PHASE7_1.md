# 7.1 — Parcela trasera del chalet

## Cierre estable

El usuario aprobó visualmente `7ecfebc9` el 2026-12-14. `adventura-7.1-stable` conserva el código, los datos, los gráficos y los artefactos de ese candidato. El cierre añade el registro de aprobación y reutiliza la compilación validada. D-04 queda resuelta en dimensiones, distribución y conexión de la parcela. La función del pozo y las subtareas 7.2–7.9 siguen pendientes.

- Verificación final de la ROM sobre los archivos de salida. SHA-256 `8d2b79f0227e3ea38263b96ec85f955bfdbb6e1bf9abf195503922ca85df739e`. ELF `8f52bc1ea39d391337f1d2d4dcdc2a268f8116c30951aa0bb185739962f80d78`. Mapa de enlace `d0ba6d573d5e5188b5877152cdcf2e91a6aa1d949b5f4eba419283ddce7d0897`.
- ROM enlazada 23.175.580 B, EWRAM 239.484 B e IWRAM 28.204 B. Guardado v16/AMND sin bytes añadidos. Se verificaron 28 posiciones accesibles, la puerta y el tejado, 24/24 comprobaciones del recorrido en mGBA, ABI 63/63 y exclusión de Arceus 18/18. Se reutilizan las comprobaciones de recuperación y de compatibilidad de las revisiones anteriores.
- Plano y capturas aprobados en `/workspace/shared/Adventura-7.1-Sombras/`. Las etiquetas WIP históricas se conservan.

## Sombreado de la fachada posterior

Candidato local `adventura-7.1-parcela-sombras-WIP`, sobre `b9483163`. En ambos laterales se usaron tonos de teja y piedra de la propia paleta para aclarar el contorno oscuro. La comparación del mapa renderizado limita los cambios a 488 píxeles de los dos bordes. Se conservan la huella gráfica de seis filas, el mapa jugable, los accesos del huerto y las paletas. Se reutilizan las definiciones de metatiles existentes.

Compilación incremental. ROM enlazada 23.175.580 B (+96 B), EWRAM 239.484 B e IWRAM 28.204 B. El coste de guardado y la cantidad de metatiles se mantienen. Verificadores de la isla y la parcela superados y 24/24 comprobaciones del recorrido en mGBA. Comparativa, mapa y captura real en `/workspace/shared/Adventura-7.1-Sombras/`. Pendiente de aprobación visual.

## Altura de la fachada y acceso a los bancales

Candidato local `adventura-7.1-parcela-altura-WIP`, sobre `261bb6cf`. La fachada posterior recupera la huella gráfica de **9 × 6 metatiles** de la principal aprobada. El tejado gana dos filas y conserva la inclinación, los aleros de teja y la chimenea de piedra. La chimenea queda a la izquierda al mirar la cara opuesta del chalet. El mapa jugable sigue en **20 × 16**. Las dos filas añadidas solo se dibujan en el margen norte, que es intransitable. Por eso el plano completo con el margen mide 320 × 288 px. La puerta, el pozo y las cuatro superficies de cultivo conservan los metatiles y coordenadas del candidato anterior.

Cada bancal tiene un perímetro continuo de un metatile, libre de vegetación y conectado con el chalet. Al oeste y este de los bancales inferiores se abrieron ocho casillas, en X 1 y X 18, Y 8–11. Los árboles cercanos ocupan ahora la columna exterior y se retiraron flores o arbustos de las franjas de aproximación. Se mantienen las 28 posiciones y las 24 casillas despejadas del prado, con 118 casillas de paso conectadas en total.

- mGBA 24/24 en el recorrido, incluidas las vueltas completas a los cuatro bancales, la carga del tejado, la puerta y Guardar/Continuar. Compatibilidad con el candidato anterior 3/3 y recuperación del slot anterior 5/5. Ambos slots conservan 14/14 sectores. ABI 63/63 y exclusión de Arceus 18/18.
- Se comprobó el perímetro de cada bancal con todas las posiciones de plantación bloqueadas por la colisión del suelo. Se conservan las pruebas anteriores de acceso con propiedad y de regresión del chalet que mantienen sus dependencias.
- ROM enlazada **23.175.484 B** (+496 B). EWRAM 239.484 B, IWRAM 28.204 B y guardado v16/AMND sin variación. El tejado usa 36 B de disposición para el margen. Rustboro pasó de 488 a 500 metatiles y de 71 a 81 posiciones gráficas añadidas respecto a 6.9. Paletas y muestras de heap, sprites, OAM y tareas conservadas.

Compilación incremental con `make modern -j8`. Repetir PrivateGarden.lua con los pasos de reproducción de esta ficha. Para el caso `art-legacy` se usaron los primeros 131.072 B del guardado final del recorrido en `261bb6cf`.

| Artefacto | SHA-256 |
|---|---|
| ROM | `a49d0d52d65c7e48805e726d95e03dbcf293684843fcc42702a233ecd3895561` |
| ELF | `44a7be956bb5353d2c093b0973c5e0973e873de5c8269cca80fcddee8420f6df` |
| Mapa de enlace | `b27b5116415d1bee532573255e2756cd708a953d0755a6f99937bdace75bb0b9` |

Comparativa de altura, plano de accesos y capturas reales en `/workspace/shared/Adventura-7.1-Altura/`. La aprobación visual y D-04 quedan pendientes.

## Revisión gráfica del candidato

Candidato local `adventura-7.1-parcela-revision-WIP`, sobre `565df032`. Reutiliza el dibujo de las tejas, las contraventanas, los cristales y la hoja de la fachada principal aprobada en 6.5. La piedra trasera forma hiladas continuas con esquinas y zócalo. Las cuatro jardineras se dibujan en una capa sobre la piedra, conservando el color de los cristales. La puerta de un metatile conserva su comportamiento, coordenadas y animación de campo. Su imagen cerrada coincide píxel a píxel con el primer fotograma.

Los bancales usan seis combinaciones de cuadrantes de tierra y césped de los metatiles 0x14B–0x14D de GeneralNight. 0x14C es el metatile de tierra fértil que usa la Ruta 104. El gráfico original forma las superficies de 3 × 2 y 4 × 2, con bordes invertidos al sur. Las seis combinaciones son decorativas y las 28 casillas siguen siendo sólidas y accesibles desde sus aproximaciones. El mapa mantiene 20 × 16 y su pozo conserva los mismos metatiles y píxeles.

Una partida guardada en la primera versión de 7.1 restauraba su antigua vista cacheada sobre las combinaciones nuevas. La revisión extiende a la parcela el tratamiento ya existente de los interiores fijos. Al continuar usa la disposición gráfica de la ROM y recupera la posición y demás datos del guardado. La prueba `art-legacy` reprodujo el defecto antes del ajuste y pasó después.

- Pruebas sobre la ROM revisada: recorrido dirigido de la parcela 18/18 y Continuar desde el primer candidato 3/3. Slots 14/14 + 14/14 y ABI 63/63. Se comprobaron las colisiones y elevaciones de las 320 casillas, el aislamiento de las dos zonas editadas y la equivalencia del primer fotograma con la puerta cerrada. Pasaron los comprobadores de isla, metatiles y puertas, y la exclusión de Arceus.
- Se reutilizan las demás evidencias del primer candidato: 3/3 de acceso restringido, 5/5 de recuperación en mGBA y 17/17 de regresión del chalet. El recorrido 18/18 se repitió para verificar la animación, las colisiones, el acompañante, el ciclo día/noche y la carga del mapa con los nuevos recursos.
- Rustboro pasa de 485 a 488 metatiles, 3 más y 54 B de definiciones y atributos. Las posiciones de tiles que ocupa la parcela desde la base 6.9 bajan de 88 a 71. La animación conserva tres fotogramas de 16 × 32 y las paletas no cambian.
- ROM enlazada 23.174.988 B (−336 B respecto al primer candidato) por la compresión y el mayor uso de piezas existentes. EWRAM 239.484 B, IWRAM 28.204 B y guardado v16/AMND sin incremento. La muestra de lluvia en la pradera registró 11.520 B de heap, 32 sprites, 10 entradas OAM, 86 tiles OBJ, 3 paletas OBJ y 4 tareas, igual que el primer candidato.

Compilación incremental con `make modern -j8`. Los comandos de la sección de reproducción siguen siendo válidos. Para la prueba adicional, copiar los primeros 131.072 B del Verify1.sav final de PrivateGarden del primer candidato y ejecutar el mismo Lua con `PW_GARDEN_CASE=art-legacy`. SHA-256 de la copia usada `66be440fb732065819a3cd78987742a3e229117d61b3465515c494f22b5ceccf`.

| Artefacto revisado | SHA-256 |
|---|---|
| ROM | `b96b8e7ae96f59b85448ea86aafced60ec64c6e6028a4f7274d76b2b135930a1` |
| ELF | `565dd115dd8afc2e1e5f451186dda6dc23425632800239cf78b4fc24fc3c479c` |
| Mapa de enlace | `6b4362a07b5cecb034c3b565cbfdc67f0e3a49b736732e755f85313435beea17` |

Mapa, comparativas y capturas reales en `/workspace/shared/Adventura-7.1-Revision/`. La aprobación visual y D-04 quedan pendientes.

## Primer candidato — referencia histórica

Candidato para aprobación visual sobre `9aeedc99` (`adventura-6.9-stable`). Hoenn, Isla Privada. La parcela forma parte del chalet adquirido y reutiliza sus dos banderas de propiedad. El mapa es explorable y conserva al acompañante ordinario.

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
