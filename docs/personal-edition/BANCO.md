# Banco activo desde el inicio

> «El banco, vamos a cambiar la forma, va a comenzar activo desde el inicio de la partida, asi el jugador, aunque no lo consulte, podrá ir ahorrando (además de la isla, pociones y pokeballs van a ser necesarias); y el ahorro va a ser íntegro al banco. Solo tendrá efectivo cuando venda objetos o lo extraiga de la cuenta.»

Pedido por Franer el 23 de diciembre de 2026 para la v1.4. Está en las dos ROM.

## Cómo funciona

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

## Partidas empezadas

Al continuar una partida anterior se abre la cuenta si no lo estaba. El efectivo que llevaba el jugador sigue en su cartera, y puede ingresarlo cuando quiera. Quien había quitado el ahorro automático pasa también al ingreso íntegro.

## Pendiente de Franer

Que al perder un combate solo se pierda efectivo lo eligió Claude. La alternativa es cobrar del banco lo que falte.

## Datos técnicos

- `NewGameInitData()` llama a `Bank_StartNewGame()`. También borra el saldo de la partida anterior cuando se empieza una nueva encima, algo que antes no se hacía.
- `PlayTimeCounter_Start()` llama a `Bank_OpenAccount()`, que abre la cuenta de una partida anterior y liquida el interés.
- `Bank_CreditEarnings()` sustituye a `Bank_CreditTrainerReward()`. La usan los premios y Día de Pago. Las ventas siguen usando `AddMoney()`.
- El bit 30 de `bankAccount` se ignora. El formato de guardado no cambia.
- La partida automática sin ayudas retira dinero con `N.withdraw()` antes de comprar.

## Comprobaciones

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

## Tamaños y hashes

La ROM inglesa ocupa 23.150.292 B y la española 23.263.488 B. EWRAM 239.564 B e IWRAM 28.220 B, sin cambios.

| ROM de pruebas | SHA-256 |
|---|---|
| Inglesa | `14936e5d68ab919f610eb0aab2026bbe0f54d062efed41af079239ace5bd9193` |
| Española | `bb49cc83c89b66b90bbb033211a2937cbae7c02ad547f2fdfc94cf26b884b0f3` |
