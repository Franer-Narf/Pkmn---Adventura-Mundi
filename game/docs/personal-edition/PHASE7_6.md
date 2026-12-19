# 7.6 — Intereses bancarios

Base estable `0e7e7aed` (`adventura-7.5-stable`). La autorización del 2026-12-18 incluye el cierre y publicación automáticos tras la validación. 7.7 requiere autorización para comenzar.

## Reglas y trazabilidad

| Referencia | Alcance de 7.6 |
|---|---|
| RF-26 | Se liquida el interés antes de consultar, ingresar, retirar o pagar desde la cuenta. Se conservan el banco global, la apertura explícita, los pagos residenciales y las reglas de efectivo. RF-26 sigue parcial mientras falten el ahorro automático y los premios. |
| V32-09 | Interés compuesto del 2 % por día virtual, con tope de 999.999.999 ₽. |
| D-07 | Se abona al cruzar el límite de un día de 30 minutos jugados. Se redondea hacia abajo cada día. No se abonan intereses por tiempo offline ni por días previos a la primera carga de una partida anterior. El exceso sobre el tope se descarta. |

La cuenta nueva empieza a contar desde el día de apertura. Cuando el reloj cruza un límite de día, el servicio de tiempo de la Fase 2 llama al banco. La consulta y las operaciones liquidan también cualquier día pendiente. La ventana y el selector de importes actualizan el importe cuando cambia el saldo. El precio de la isla y el de su chalet no cambian.

`bank.c` obtiene el día con `AdventuraTime_GetDay()`. Para cada día pendiente suma la división entera del saldo entre 50 y aplica el tope antes de pasar al siguiente. El saldo intermedio cabe en `u32`. Con menos de 50 ₽ el abono es cero. Desde 50 ₽, el caso más lento alcanza el máximo en 878 iteraciones. El registro avanza hasta el día actual incluso si el saldo es cero, el interés redondea a cero o el saldo se satura. Si el reloj jugado retrocede, se conserva el último día procesado y se espera hasta el siguiente día aún sin liquidar.

## Auditoría y compatibilidad del guardado

La sonda y el historial de `SaveBlock2` sitúan el saldo al final del bloque de 7.5, en 0xF30–0xF33. El escritor anterior ponía a cero todo el sector antes de copiar los 3.892 B existentes y no hay consumidores de la cola de 76 B. Se verificó que los 8 B seleccionados estaban a cero en los slots válidos de las copias de 7.5, 7.4 y v16 anteriores utilizadas. La tabla incorpora únicamente el tramo autorizado.

| Intervalo de SaveBlock2 | Uso | Bytes |
|---|---|---:|
| 0xF30–0xF33 | Cuenta existente | 4 |
| 0xF34–0xF3B | Último día procesado + 1, en dos palabras `u32` | 8 |
| 0xF3C–0xF7F | Cola reservada del sector | 68 |

Cero representa un registro sin inicializar. Al continuar una partida anterior, después de inicializar el reloj del juego, el banco fija el día vigente sin acreditar días históricos. El saldo y el nuevo campo están en el mismo sector y se guardan juntos. Los ocho bytes a cero del escritor anterior mantienen el checksum al ampliar la longitud comprobada. El algoritmo, los offsets previos, ambos slots, sus 14 sectores y los 131.072 B físicos de la flash se conservan.

Una ROM anterior valida un tramo más corto y puede rechazar un slot de 7.6 con el nuevo registro. Para regresar a 7.5 se usa una copia anterior a 7.6. Se acredita la carga de partidas propias anteriores hacia 7.6.

## Validación dirigida

288/288 comprobaciones superadas de mGBA en la compilación final. Los dos casos sin RTC repiten 20 comprobaciones en otra configuración y se registran aparte.

| Caso | Resultado | Cobertura |
|---|---:|---|
| `fresh`, `closed` | 2/2 y 10/10 | Partida nueva, cuenta cerrada, cancelación, apertura y saldo cero. 49 ₽ redondean a cero y 50 ₽ abonan 1 ₽. |
| `cycle` | 15/15 | Carga de 7.5, último fotograma previo y cruce exacto, consulta con el PC abierto, depósitos y retiradas antes y después, composición por varios días y retroceso sin duplicación. |
| `long` | 7/7 | Salto superior a 2³⁴ días, saturación, retirada sin recuperar excedentes previos, fecha completa y cuenta inválida. |
| `save-pair`, `rtc-future`, `recovery` | 5/5, 3/3 y 3/3 | Guardar y Continuar, RTC adelantado hasta 2100 entre procesos y recuperación de la generación anterior al dañar el día del slot reciente. |
| `no-rtc`, `no-rtc-save` | 15/15 y 5/5 | Ciclo completo y persistencia con el hardware RTC de mGBA deshabilitado. Flash de 131.072 B sin sufijo RTC. |
| `travel` | 13/13 | Pase del Hub y puertas reales a Johto, Kanto y Hoenn. Conserva el saldo, día procesado, datos editados del equipo y los 28 cultivos. |
| `purchase` | 5/5 | La isla queda inicialmente fuera del alcance del saldo. La cotización del puerto liquida días pendientes y el cobro posterior descuenta 50.000.000 ₽ del saldo abonado. |
| `bank-regression`, `chalet-regression` | 34/34 y 35/35 | PC, transferencias, límites, cancelación, invalidación, acompañante, PC doméstico, banco, cama y guardado. |
| `editor-regression`, `crop-regression` | 39/39 y 23/23 | Consola de IV/EV, identidad individual, Guardar y Continuar, 28 cultivos maduros junto a seis Pokémon y recorrido de la parcela. |
| `coexistence` | 6/6 | Una base decorada conserva su estado al visitar el chalet y regresar en ferri. |
| `base-terrain` | 88/88 | Creación y traslado entre cuevas originales, decoración, retorno regional, Guardar y Continuar, y desmantelamiento. |

Las operaciones se ejecutaron con el mando. Las copias desechables preparan saldos, tiempos jugados, clima, permisos y coordenadas iniciales. La prueba de compra adelanta el tiempo jugado sin pasar por un fotograma de cambio de día para comprobar la liquidación en la propia cotización. El retorno de Hoenn prepara la posición en el chalet después del viaje y antes de atravesar su puerta real.

ABI 69/69, constantes 26/26, Arceus 18/18. Las generaciones 23 y 24 conservan v16/AMND, los checksums y 14/14 sectores por slot. La 23 contiene 1.001 ₽ y el día 8.073. La 24 contiene 1.021 ₽ y el día 8.074. Se dañó exclusivamente un byte del registro de día de la 24 en una copia. El inspector y Continuar confirmaron que los cuatro bloques recuperados pertenecen a la 23. Se conserva la isla, el chalet y la parcela.

La captura de mGBA con el saldo justo después del cambio de día está en `/workspace/shared/Adventura-7.6/abono-al-cambiar-de-dia.png`.

## Recursos

| Recurso | 7.5 | 7.6 | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.182.784 B | 23.183.184 B | +400 B |
| EWRAM | 239.484 B | 239.492 B | +8 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |
| SaveBlock2 | 3.892 B | 3.900 B | +8 B |
| Tamaño físico del guardado | 131.072 B | 131.072 B | 0 B |

El menú y selector del PC de Pueblo Escaso conservan la muestra de 17.280 B de heap, dos ventanas, 284 tiles BG, 16 sprites, 12 OAM, 70 tiles OBJ, seis paletas OBJ y cinco tareas. Los valores corresponden al recorrido ejecutado. Se reutilizan las ventanas y los datos de las tareas existentes.

## Compilación y reproducción

Desde `game/`, con el compilador de GBA y mGBA Lua de 7.5. La partida de entrada es `.cache/phase7-5/candidate-after-pc.raw.sav`, SHA-256 `7a2d8b9b0c5fa3ed4cb046c3c6f1da490fb3ff6280238aa367b4f8807d4e9f46`. Las partidas históricas corresponden a las copias citadas en 6.2–7.5.

~~~bash
make modern -j8
work=.cache/phase7-6
interest=test/overworld/lua/BankInterest.lua
legacy=.cache/phase7-5/candidate-after-pc.raw.sav
story=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
bedroom=.cache/phase6-7/own-6.6.raw.sav
mature=.cache/phase7-4/mature.raw.sav
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/review"
run_case() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/review" --out "$work/runs" \
    --timeout 180 --case-name "$name" "$@" >"$work/$name.log"
}
run_case fresh --env PW_BANK_INTEREST_CASE=fresh "$interest" pokemonworld.gba
run_case closed --env PW_BANK_INTEREST_CASE=closed "$interest" pokemonworld.gba "$story"
run_case cycle "$interest" pokemonworld.gba "$legacy"
run_case long --env PW_BANK_INTEREST_CASE=long "$interest" pokemonworld.gba "$legacy"
run_case save-pair --env PW_BANK_INTEREST_CASE=save "$interest" pokemonworld.gba "$legacy"
save_path="$(sed -n 's/^case-dir: //p' "$work/save-pair.log")/emulator/Verify1.sav"
dd if="$save_path" of="$work/bank-pair.raw.sav" bs=131072 count=1 status=none
initial_day="$(sed -n 's/^BANK_GENERATIONS day=//p' "$work/save-pair.log")"
python3 test/overworld/VerifyBankInterestSave.py "$work/bank-pair.raw.sav" "$work/bank-damaged.raw.sav" "$initial_day"
run_case recovery --env PW_BANK_INTEREST_CASE=recover --env "PW_EXPECT_BANK_DAY=$initial_day" \
  --env PW_EXPECT_SAVE_COUNTER=23 "$interest" pokemonworld.gba "$work/bank-damaged.raw.sav"
run_case rtc-future --rtc 4102444800 --env PW_BANK_INTEREST_CASE=continue \
  --env "PW_EXPECT_BANK_DAY=$((initial_day+1))" --env PW_EXPECT_SAVE_COUNTER=24 \
  "$interest" pokemonworld.gba "$work/bank-pair.raw.sav"
mkdir -p "$work/no-rtc/mgba"
printf '[override.BPEE]\nhardware=0\n' >"$work/no-rtc/mgba/config.ini"
(XDG_CONFIG_HOME="$(realpath "$work/no-rtc")" run_case no-rtc "$interest" pokemonworld.gba "$legacy")
(XDG_CONFIG_HOME="$(realpath "$work/no-rtc")" run_case no-rtc-save \
  --env PW_BANK_INTEREST_CASE=save "$interest" pokemonworld.gba "$legacy")
run_case travel --env PW_GARDEN_CROPS_CASE=travel --env PW_GARDEN_TRAVEL_PARTY=1 --env PW_GARDEN_TRAVEL_BANK=1 \
  test/overworld/lua/PrivateGardenCrops.lua pokemonworld.gba "$work/bank-pair.raw.sav"
run_case purchase --env PW_ISLAND_PURCHASE=interest test/overworld/lua/PrivateIslandPurchase.lua \
  pokemonworld.gba .cache/phase6-3/own-6.2.raw.sav
run_case bank-regression test/overworld/lua/BankPC.lua pokemonworld.gba "$story"
run_case chalet-regression test/overworld/lua/PrivateChaletServices.lua pokemonworld.gba "$bedroom"
run_case editor-regression test/overworld/lua/PrivateChaletStats.lua pokemonworld.gba "$mature"
run_case crop-regression --env PW_GARDEN_PARTY_CASE=stress --env PW_GARDEN_CROP_STRESS=1 \
  test/overworld/lua/PrivateGardenParty.lua pokemonworld.gba "$mature"
run_case coexistence --env PW_ISLAND_CASE=secret-base-coexistence test/overworld/lua/PrivateIsland.lua \
  pokemonworld.gba .cache/phase6-8/decorated.raw.sav
run_case base-terrain --env PW_SB_TEXT=3 test/overworld/lua/SecretBaseTerrains.lua \
  pokemonworld.gba .cache/phase6-7/services.raw.sav
sha256sum pokemonworld.{gba,elf,map}
~~~

| Artefacto | SHA-256 |
|---|---|
| ROM | `00d6bbc7dfeeb0e1c18e56408089d3f4473d511b4a4ca881d78895152f64159d` |
| ELF | `46c5268bab325c3635e3bb0716221727e435ec7accd09ec8ebbd8d4a1697a11c` |
| Mapa de enlace | `6cfcbc20439c103872c8d264b80547834f779210e149b397328f40b6fcec3440` |
