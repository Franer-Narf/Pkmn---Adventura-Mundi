# 7.7 — Ahorro automático y servicio de premios bancarios

Base estable `a7479b89` (`adventura-7.6-stable`). Cierre en alcance dirigido con publicación autorizada tras la validación.

## Comportamiento y trazabilidad

| Referencia | Resultado |
|---|---|
| RF-26 y V32-09 | Cada victoria ordinaria contra entrenadores destina al banco hasta el 25 % de la recompensa final, después de los multiplicadores y con redondeo hacia abajo. El ajuste es global y se cambia desde el menú Banco de cualquier PC compatible. Se conserva el interés de 7.6. |
| V32-P04 | Servicio probado para abonar íntegramente 10.000.000 ₽ por un campeonato regional o 20.000.000 ₽ por uno mundial. Con cuenta ausente o inválida, o sin capacidad suficiente después de liquidar los intereses, el premio queda pendiente. La integración con los resultados de campeonatos corresponde a la Fase 8. |
| V32-P05 | Se mantienen los topes de 999.999.999 ₽ en el banco y 999.999 ₽ en la cartera. Se comprueban los límites del reparto, incluidos los abonos al borde de la capacidad. |
| D-07 | Se conserva el 2 % compuesto por día virtual, su redondeo, la saturación y el día del último abono. El interés se liquida antes de repartir el dinero de combate o acreditar un premio. |

El ahorro está activo por defecto al abrir una cuenta y en cuentas válidas de 7.6. El banco recibe el menor valor entre el 25 % redondeado y su capacidad libre. El resto llega a la cartera hasta su límite habitual. La pantalla de victoria muestra los importes realmente abonados. El punto de pago reutiliza el comando de recompensa del combate. Las batallas de entrenadores dobles y las revanchas usan ese mismo flujo. Las ventas, Día de Pago, transferencias, intereses y premios de campeonatos siguen sus propios flujos.

`Bank_TryCreditChampionshipPrize` devuelve abono, cuenta pendiente, capacidad pendiente o categoría inválida. El consumidor de la Fase 8 deberá verificar un derecho pendiente y marcarlo entregado solo tras el abono, en la misma operación síncrona. El saldo y la entrega deberán quedar en la misma generación de guardado. El método se valida con la ROM de pruebas C de mGBA. La ROM jugable de 7.7 carece de consumidores del servicio y el enlazador descarta esa función.

## Persistencia

`SaveBlock2.bankAccount` conserva su desplazamiento 0xF30 y sus 4 B. El saldo máximo cabe en 30 bits bajo la máscara `0x3FFFFFFF`. El bit 31 sigue indicando cuenta abierta. El bit 30 indica ahorro desactivado cuando vale uno. Una palabra cero indica cuenta cerrada. La auditoría de referencias a `bankAccount` identifica a `bank.c` como consumidor jugable y a los inspectores de partidas y pruebas como consumidores instrumentales. La escritura de saldo conserva ambos bits. Un bit 30 aislado, sin bit 31, se trata como dato inválido.

Se conservan v16/AMND, los offsets y el intervalo 0xF34–0xF3B del día de intereses, ambos slots y sus checksums. Una cuenta válida de 7.6 siempre tiene el bit 30 a cero. Si se carga en 7.6 un slot de 7.7 con ahorro desactivado, la versión anterior interpreta el bit 30 como parte del saldo y rechaza esa cuenta. Para regresar a 7.6 se puede usar un respaldo anterior a 7.7 o reactivar el ahorro y guardar en 7.7. Reactivarlo y guardar dos veces renueva ambas generaciones.

## Validación

| Pruebas Lua en mGBA | Resultado | Cobertura |
|---|---:|---|
| Combates ordinarios | 66/66 | Cuenta cerrada, ahorro activo y desactivado, Moneda Amuleto, capacidad bancaria limitada y cartera llena. Reparto, texto de victoria y ausencia de un segundo abono al volver al campo. |
| Dobles y revanchas | 44/44 | Combate real contra las gemelas, dos revanchas consecutivas y sus recompensas. |
| Día de Pago y venta | 14/14 | 80.100 ₽ de Día de Pago y 10.000 ₽ por dos Pepitas llegan íntegramente a la cartera con ahorro activo. |
| Preferencia, guardado y viajes | 25/25 | Menú real, depósitos y retiradas, interés con ahorro desactivado, Continuar desde 7.6 y desde 7.7, recuperación y rutas reales del Hub a las tres regiones. |
| Regresiones dirigidas | 157/157 | Banco 34, intereses 15, chalet 35, editor IV/EV 39, cultivos 23, compra 5 y coexistencia con base secreta 6. |
| Total en mGBA Lua | **306/306** | ROM jugable de 7.7. |

En mGBA se ejecutaron además **11/11 pruebas C** del banco. Cubren redondeo, saturación, cuentas inválidas, conservación de efectivo y preferencia, los importes completos de ambos campeonatos, capacidad insuficiente después de intereses y saldo exacto al tope. Las partidas instrumentales preparan importes, equipo y coordenadas iniciales. Los cobros de combate, las operaciones de PC, la venta y el guardado se ejecutan con los controles de juego.

ABI **72/72**, constantes **26/26**, exclusión de Arceus **18/18**. El inspector validó **14/14 sectores por slot**, AMND y checksums. La generación 25 contiene cartera 5.001 ₽, banco 1.022 ₽, ahorro activo y día 8.074. La generación 26 contiene cartera 5.002 ₽, banco 1.041 ₽, ahorro desactivado y día 8.075. Al alterar el bit de preferencia del slot reciente sin recomponer su checksum, el inspector y Continuar recuperaron la generación 25. El inspector comprobó también cultivos y equipo de esa misma generación. Pasaron las comprobaciones estáticas de la isla, el chalet y la parcela.

Capturas reales de mGBA disponibles en `/workspace/shared/Adventura-7.7/`.

## Recursos

| Recurso | 7.6 | 7.7 | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.183.184 B | 23.183.904 B | +720 B |
| EWRAM | 239.492 B | 239.492 B | 0 B |
| IWRAM | 28.204 B | 28.204 B | 0 B |
| SaveBlock2 | 3.900 B | 3.900 B | 0 B |
| Margen de SaveBlock2 | 68 B | 68 B | 0 B |
| Flash | 131.072 B | 131.072 B | 0 B |

La fila adicional usa 36 tiles BG y 1.152 B de heap adicionales en las muestras del menú de Pueblo Escaso. Se observaron 18.432 B de heap y 320 tiles BG en el menú, y 19.072 B y 340 tiles BG al confirmar una transferencia. En el recorrido se observaron 16 sprites, 12 entradas OAM, 70 tiles OBJ, seis paletas OBJ y cinco tareas en el menú. Estas cifras son muestras del recorrido de PC.

## Reproducción

Desde `game/`, con el compilador y mGBA Lua utilizados para 7.6. El fixture `.cache/phase7-6/bank-pair.raw.sav` se genera con el caso `save-pair` de [7.6](PHASE7_6.md#compilación-y-reproducción). Su SHA-256 es `f77233106df593ad76be43d3ca46411e460fb426d2ce42f257be923c32b9f2f6`.

~~~bash
make modern -j8
make check -j8 TESTS=test/bank.c \
  TEST_SRCS='test/bank.c test/test_runner.c test/test_runner_battle.c test/test_runner_args.c test/test_test_runner.c' \
  ROMTEST=/workspace/.adventura-tools/mgba-rom-test
work=.cache/phase7-7
story=../docs/personal-edition/phase1-1-fixtures/own-v16-story.raw.sav
legacy=.cache/phase7-6/bank-pair.raw.sav
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/VerifyPrivateGarden.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$work/review"
run_case() {
  local name=$1
  shift
  python3 test/overworld/NativeRunner.py run --bundle "$work/review" --out "$work/runs" \
    --timeout 200 --case-name "$name" "$@" >"$work/$name.log"
}
for scenario in closed enabled disabled coin bank-near-cap wallet-full; do
  run_case "reward-$scenario" --env PW_SEEKER_CASE=ordinary --env "PW_TRAINER_REWARD=$scenario" \
    test/overworld/lua/VsSeekerRematch.lua pokemonworld.gba "$story"
done
run_case reward-double --env PW_SEEKER_CASE=double --env PW_TRAINER_REWARD=double \
  test/overworld/lua/VsSeekerRematch.lua pokemonworld.gba "$story"
run_case reward-rematch --env PW_SEEKER_CASE=hoenn --env PW_TRAINER_REWARD=rematch \
  test/overworld/lua/VsSeekerRematch.lua pokemonworld.gba "$story"
run_case payday --env PW_PAYDAY_BANK=1 test/overworld/lua/PayDayMoneyText.lua pokemonworld.gba "$story"
run_case sale --env PW_ECON_BANK_SALE=1 test/overworld/lua/EconomyStress.lua pokemonworld.gba "$story"
run_case savings test/overworld/lua/BankSavings.lua pokemonworld.gba "$legacy"
save_path="$(sed -n 's/^case-dir: //p' "$work/savings.log")/emulator/Verify1.sav"
dd if="$save_path" of="$work/savings-pair.raw.sav" bs=131072 count=1 status=none
python3 test/overworld/VerifyBankSavingsSave.py "$work/savings-pair.raw.sav" "$work/savings-damaged.raw.sav"
run_case recovery --env PW_BANK_SAVINGS=recover test/overworld/lua/BankSavings.lua \
  pokemonworld.gba "$work/savings-damaged.raw.sav"
run_case travel --env PW_GARDEN_CROPS_CASE=travel --env PW_GARDEN_TRAVEL_PARTY=1 --env PW_GARDEN_TRAVEL_BANK=1 \
  test/overworld/lua/PrivateGardenCrops.lua pokemonworld.gba "$work/savings-pair.raw.sav"
sha256sum pokemonworld.{gba,elf,map}
~~~

Las regresiones reutilizan los recorridos y fixtures de 7.6. La prueba `interest-regression` ejecuta `BankInterest.lua` con `bank-pair.raw.sav` de 7.6.

| Artefacto | SHA-256 |
|---|---|
| ROM | `d008b3fc9bde5dee52058cf4561fd969f1dc85f0974e6c2ae185806869f6778a` |
| ELF | `d3f7ae5e338d4e9e7aa64adfd8c61ff6d1f8d055f6487cdf1c41828e4247d06d` |
| Mapa de enlace | `0e11b2f1a19d89778a64127dee0fddff3ae43badf8bc6f51c80d0b25adf3816d` |
