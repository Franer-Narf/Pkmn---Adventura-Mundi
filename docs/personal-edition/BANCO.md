# Banco y efectivo

> «Para la 1.7 vamos a simplificar y que también se pueda pagar con el banco, tiene prioridad el efectivo en los oagos y lo que no se pueda solo con efectivo, se complementa con el banco. Se modifica la dinámica, lo que se gana en combate va en efectivo.»

Pedido por Franer el 24 de diciembre de 2026 para la v1.7. Está en las dos ROM. Cambia lo que la v1.4 hacía con los premios, que se cuenta más abajo.

## Cómo funciona desde la v1.7

| | De la v1.4 a la v1.6 | Desde la v1.7 |
|---|---|---|
| Cuenta | Abierta desde el principio | Igual |
| Dinero inicial | 3000 ₽ en el banco | 3000 ₽ en efectivo |
| Premios de combate y Día de Pago | Banco | Efectivo |
| Pagos | Solo efectivo, salvo la isla y la casa | Primero el efectivo y el resto del banco |
| Isla y casa | Solo banco | Primero el efectivo y el resto del banco |
| Premios de los campeonatos | Banco | Igual |
| Interés del 2 % por día de juego | Igual | Igual |
| Al perder un combate | Se pierde efectivo | Se pierde efectivo. El banco no se toca |

La regla de pago vale para tiendas, máquinas de bebidas, guarderías, zonas safari, museos, fichas del casino, peluqueros, vendedores ambulantes y el peaje del Team Rocket. En la tienda, la cantidad máxima cuenta el efectivo y el banco juntos.

El recuadro de dinero de las tiendas y de los demás pagos tiene una segunda línea con el saldo del banco. El vendedor de la isla enseña el precio, el efectivo y el saldo.

Si la cartera llega a su tope de 999.999 ₽, lo que se gana de más va al banco y el mensaje lo dice.

## La tienda de la Liga de Hoenn

> «Ahh, perdona, si puedes, añade ambos, que el precio del revivir máximo sea más caro, por estar en la liga propiamente, de hecho, que los objetos de la liga sean más caros.»
>
> «Que los precios suban un 115% en total, decir, 1.15 del precio original.»

Desde la v1.7 vende también Revivir Máximo, y todo cuesta 1,15 veces su precio normal. Las demás tiendas no cambian. El precio lo calcula `GetMartItemPrice()`, en `src/shop.c`.

| Objeto | Normal | En la Liga |
|---|---|---|
| Ultra Ball | 800 ₽ | 920 ₽ |
| Hiperpoción | 1500 ₽ | 1725 ₽ |
| Poción Máxima | 2500 ₽ | 2875 ₽ |
| Restaurar Todo | 3000 ₽ | 3450 ₽ |
| Cura Total | 400 ₽ | 460 ₽ |
| Revivir | 2000 ₽ | 2300 ₽ |
| Revivir Máximo | 4000 ₽ | 4600 ₽ |
| Repelente Máximo | 900 ₽ | 1035 ₽ |

`HoennLeagueShop` comprueba los ocho precios, la compra de un Revivir Máximo y que Ciudad Calagua sigue cobrando el precio normal: 16 de 16 en la ROM española.

## Menú del PC

> «Hay que mejorar el menú de ingreso de dinero (las acciones).»

Pedido por Franer el 24 de diciembre de 2026, después de probar la v1.7. Antes había que escribir la cantidad cifra a cifra, desde las unidades, y confirmarla.

- Después de «Ingresar» o «Retirar» se elige «Todo», «La mitad», «Otra cantidad» o «Volver». Las dos primeras enseñan su importe y se hacen al pulsar A.
- Si no cabe todo en la cartera o en el banco, la primera opción se llama «Máximo».
- «Otra cantidad» enseña solo las cifras necesarias y empieza en la más alta. SELECT sigue poniendo el máximo.
- Al terminar, los saldos cambian a la vez que sale el mensaje con el importe, y el cursor se queda en la última acción.
- Si el banco paga interés con el menú abierto, los importes se actualizan.

### Acceso

> «Lo que era incómodo era el acceso y los movimientos dentro del menú»

«Banco» está ahora en la primera lista del PC, debajo del PC del jugador, y se abre al pulsar A, sin mensajes en medio. Antes había que entrar en el PC del jugador, leer dos mensajes y buscarlo allí. Al salir del banco se vuelve a la primera lista. En los PC de dormitorio, que abren directamente la lista del jugador, el banco sigue en ella.

La lista la dibuja `CreatePCMultichoice()`, en `src/script_menu.c`, y el guion `EventScript_AccessBank` llama a `BankPC()`, en `src/bank_menu.c`.

### Comprobaciones

Con el acceso nuevo, `BankPC` pasa 38 de 38 en las dos ROM, y su modo `services`, 18 de 18: orden de la lista antes y después de la Liga, almacenamiento, objetos, correo, banco, Hall de la Fama y apagado. Pasan otros 22 recorridos de PC, cajas, banco y textos en la inglesa y 23 en la española. `validate-host.py` pasa 44 de 44, y `check.py` y `widths.py` pasan. `PrivateGarden`, `phase6_residential` y `BankInterest` se han adaptado al menú, pero no se han ejecutado, porque dependen de partidas que no están en el repositorio. No se ha repetido la lista completa.

Con la v1.8 completa pasan en la ROM española los 423 recorridos obligatorios, la compra de la isla y los cinco campeonatos. [Resultados](REVISION_ESPANOL.md#resultado-de-los-recorridos)

## Decisiones de Claude

- Los 3000 ₽ iniciales vuelven a ser efectivo, como los premios.
- Al perder un combate se pierde solo efectivo. Ingresar dinero sirve para protegerlo y para cobrar interés.
- El peaje del Team Rocket también cobra del banco si falta efectivo.

## Partidas empezadas

El guardado no cambia. Al continuar se conservan el efectivo y el saldo.

## Datos técnicos

- `Bank_GetSpendable()`, `Bank_CanPay()` y `Bank_Pay()`, en `src/bank.c`, son la única regla de pago. Las usan `checkmoney`, `removemoney`, `src/shop.c`, `src/coins.c`, las guarderías y `src/private_island.c`.
- `Bank_CreditEarnings()` llena primero la cartera y pasa el resto al banco.
- `PrintBankBalanceInMoneyBox()`, en `src/money.c`, dibuja la segunda línea. El recuadro mide cuatro casillas de alto. En los casinos, el de las fichas baja una casilla.
- La cantidad máxima de la tienda se calcula en 32 bits, porque con el banco puede pasar de 65.535. Los totales admiten más de seis cifras.

## Comprobaciones de la v1.7

| Prueba | Resultado |
|---|---|
| 112 recorridos que tocan dinero, tiendas, banco o PC en la ROM española | 112 de 112, antes de unir la miniatura de Night y el número de versión |
| 24 de esos recorridos en la ROM inglesa | 24 de 24, igual |
| 10 recorridos de dinero en las dos ROM definitivas | 10 de 10 en cada una |
| `MoneySinkEdges`: cada pago con parte en efectivo y el resto en el banco | PASS |
| `EconomyStress`: tienda con efectivo, con banco, con los dos y con el banco lleno | PASS |
| `PrivateIslandPurchase`, modo `interest`, en la ROM española | 5 de 5 |
| Pruebas C de banco, pagos, isla, casa, campeonatos, Día de Pago y derrota | 35 de 35 |
| `validate-host.py` | 44 de 44 |
| `check.py` y `widths.py` | PASS |

En `MoneySinkEdges`, las compras que no se pueden repetir (guarderías, safaris, museo de Ciudad Plateada y el vendedor de Magikarp) solo se prueban con efectivo y banco, no con el importe justo en efectivo.

Con la v1.7 definitiva, que añade el armario de Villa Raíz y los precios de la Liga, pasan los 422 recorridos obligatorios en la ROM española (`85ffcbaf…`). Antes de añadir eso, y con el mismo código de pagos, pasaron en `3f2812d1…`:

| Prueba con una partida preparada | Resultado |
|---|---|
| `PrivateIslandPurchase`, modos `funded` y `exact` | 20 de 20 cada uno |
| `RegionalTournaments`: Hoenn, Kanto, Johto, mundial y mundial con premio pendiente | 18, 14, 16, 17 y 18, todas |

El modo `fresh` de la isla, que empieza una partida nueva, pasa 2 de 2 en la definitiva.

Una partida guardada en la v1.6 continúa en la ROM para jugar con el mismo equipo, efectivo y saldo. La partida automática cuenta el banco como dinero disponible con `N.spendable()`, pero no se ha ejecutado.

La ROM inglesa ocupa 23.301.292 B y la española 23.414.500 B. EWRAM 239.564 B e IWRAM 28.216 B.

| ROM de pruebas | SHA-256 |
|---|---|
| Inglesa | `be6c50198671c36e5aa21b56f53f70108a1f925b2f4ab6887cb6cb43bcb7e668` |
| Española | `3f2812d199015f6d5b591f04061c096a893554a76de9d1170cfa754b57119c4b` |

# Versión 1.4: banco activo desde el inicio

> «El banco, vamos a cambiar la forma, va a comenzar activo desde el inicio de la partida, asi el jugador, aunque no lo consulte, podrá ir ahorrando (además de la isla, pociones y pokeballs van a ser necesarias); y el ahorro va a ser íntegro al banco. Solo tendrá efectivo cuando venda objetos o lo extraiga de la cuenta.»

Pedido por Franer el 23 de diciembre de 2026 para la v1.4. Está en las dos ROM.

## Cómo funciona en la v1.4

| | Hasta la v1.3 | Desde la v1.4 |
|---|---|---|
| Cuenta | Había que abrirla en un PC | Abierta desde el principio |
| Dinero inicial | 3000 ₽ en efectivo | 3000 ₽ en el banco y nada en efectivo |
| Premios de combate | 25 % al banco y el resto en efectivo | Todo al banco |
| Día de Pago | Efectivo | Banco |
| Ventas en tiendas y al pescador del Lago de la Furia | Efectivo | Efectivo |
| Ahorro automático | Se podía quitar en el PC | Ya no existe la opción |
| Interés del 2 % por día de juego | Igual | Igual |
| Al perder un combate | Se pierde efectivo | Se pierde efectivo. Sin efectivo no se pierde nada |

El dinero se retira en el PC del dormitorio, disponible desde el primer momento, y en el de cualquier Centro Pokémon.

Después de cada victoria, el mensaje dice cuánto se ha ganado y que ya está en el banco. Si no hay efectivo que perder, el juego se salta el mensaje de «Le diste 0 ₽ al ganador». Si el banco llega a su tope de 999.999.999 ₽, lo que no cabe va a la cartera.

## Partidas empezadas en la v1.4

Al continuar una partida anterior se abre la cuenta si no lo estaba. El efectivo que llevaba el jugador sigue en su cartera, y puede ingresarlo cuando quiera. Quien había quitado el ahorro automático pasa también al ingreso íntegro.

## Datos técnicos en la v1.4

- `NewGameInitData()` llama a `Bank_StartNewGame()`. También borra el saldo de la partida anterior cuando se empieza una nueva encima, algo que antes no se hacía.
- `PlayTimeCounter_Start()` llama a `Bank_OpenAccount()`, que abre la cuenta de una partida anterior y liquida el interés.
- `Bank_CreditEarnings()` sustituye a `Bank_CreditTrainerReward()`. La usan los premios y Día de Pago. Las ventas siguen usando `AddMoney()`.
- El bit 30 de `bankAccount` se ignora. El formato de guardado no cambia.
- La partida automática sin ayudas retira dinero con `N.withdraw()` antes de comprar.

## Comprobaciones en la v1.4

| Prueba | Resultado |
|---|---|
| 21 recorridos de dinero, PC, tiendas, derrota y revanchas en la ROM inglesa y en la española | 21 de 21 en cada una |
| Los 408 recorridos obligatorios restantes en la ROM española | Pasan. Se hicieron antes de unir el cambio de IV y EV, salvo `Companions` |
| `BankPC` y `VsSeekerRematch` con una partida v16 anterior: normal, banco casi lleno, cartera llena, moneda y ahorro automático quitado | PASS, antes de unir el cambio de IV y EV |
| Pruebas C de banco, campeonatos, premios, Día de Pago, partida nueva, derrota y entrenadores | 87 de 87 |
| `PrivateIslandPurchase` en la ROM española: compra normal, importe justo e intereses | 2/2, 20/20, 20/20 y 5/5 |
| `RegionalTournaments` en la ROM española: Hoenn, Kanto, Johto y mundial con y sin premios pendientes | 18/18, 14/14, 16/16, 17/17 y 18/18 |
| `validate-host.py` | 44 de 44 |
| `check.py` y `widths.py` | PASS |

Seis recorridos fallaron al principio porque contaban con los 3000 ₽ en efectivo, con el premio en la cartera o con la cuenta cerrada: `InstantTextStress`, `FrontierLobbyContinue`, `LeaderRematchRegions`, `BattleYesNoFrames`, `PrivateChaletServices` y `PrivateChaletStats`. Se corrigieron las pruebas, no el juego. `Companions` necesita más de los 300 s habituales y se repitió con `--timeout 1200`.

La partida automática sin ayudas llega a retirar dinero y a comprar, pero no se ha completado: se paró mientras perdía en el gimnasio de Petra. No se han ejecutado las pruebas C de la isla privada ni `BankInterest.lua` y `BankPersistence.lua`, que dependen de partidas que no están en el repositorio.

`BankSavings.lua` prueba la opción retirada y solo sirve para ROM hasta la v1.3. `RegionalTournaments.lua` y `PrivateIslandPurchase.lua` necesitan una partida que no está en el repositorio. Se ejecutaron con una preparada para la prueba: medallas, viajes internacionales, Pase Hub y visita guiada del Hub ya hecha.

`RegionalTournaments.lua` esperaba la cuenta cerrada después de guardar y continuar. Ahora comprueba los premios pendientes con el banco casi lleno, que es el único caso en el que un premio queda sin cobrar. Se corrigió la prueba, no el juego. No se han repetido `phase8`, `phase8-recovery`, `pending-retry` ni `recovery`, que siguen contando con una cuenta cerrada.

## Tamaños y hashes en la v1.4

La ROM inglesa ocupa 23.150.292 B y la española 23.263.488 B. EWRAM 239.564 B e IWRAM 28.220 B, sin cambios.

| ROM de pruebas | SHA-256 |
|---|---|
| Inglesa | `14936e5d68ab919f610eb0aab2026bbe0f54d062efed41af079239ace5bd9193` |
| Española | `bb49cc83c89b66b90bbb033211a2937cbae7c02ad547f2fdfc94cf26b884b0f3` |
