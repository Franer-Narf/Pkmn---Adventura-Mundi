# Movimientos de tutor

Pedido por Franer el 30 de diciembre de 2026 para la 2.6: «amplía los movimientos tutor a todos aquellos que no se consigan con mt, desbloqueables según aprendizaje medio de nivel».

## Qué cambia para el jugador

En los datos del Pokémon, la opción de recordar movimientos tiene cuatro páginas, que se cambian con SELECT. La de tutor pasa de 34 movimientos a 373.

- **Qué ofrece.** Todos los movimientos de las cuatro primeras generaciones que no enseña ninguna MT ni MO, siempre que ese Pokémon o alguno del que evoluciona los aprenda en algún juego. Los que ya ofrecía siguen, también los diez que ahora además son MT de Sinnoh.
- **Cuándo.** Cada uno aparece cuando el Pokémon llega al nivel medio al que las especies lo aprenden por nivel. También vale para los que ya ofrecía, que antes salían desde el principio.
- **Orden.** Por nivel de desbloqueo, así que los nuevos salen al final.
- **Sin repetir.** No salen los que ese Pokémon ya puede recordar en la página de nivel o en la de huevo.

| Movimiento | Nivel |
|---|---|
| Bofetón Lodo | 9 |
| Golpe Cabeza | 17 |
| Puño Fuego y Puño Trueno | 29 |
| Golpe Cuerpo | 30 |
| Doble Filo | 46 |
| Danza Dragón | 48 |
| Enfado | 53 |
| Placaje Eléctrico | 55 |
| Cometa Draco | 57 |
| Anillo Ígneo, Planta Feroz e Hidrocañón | 67 |

Los tutores repartidos por el mapa no cambian: enseñan lo mismo y piden lo mismo, sin mirar el nivel. Las páginas de nivel, huevo y MT tampoco cambian. Los movimientos huevo siguen sin límite de nivel.

## Decisiones técnicas

- **Nivel medio.** Es el mismo cálculo que ya usan los entrenadores, de `make_move_natural_levels.py`: la media en las cuatro primeras generaciones, sin contar el nivel 1. Un movimiento que solo se conoce al nivel 1, como Salpicadura, se desbloquea al 1.
- **Los que nadie aprende por nivel** toman el nivel de su equivalente: Anillo Ígneo, Planta Feroz e Hidrocañón, el de Hiperrayo; Cometa Draco, el de Lluevehojas; Placaje Eléctrico, el de Envite Ígneo; Trapicheo, el de Truco; y Treparrocas, el de Puño Mareo.
- **Compatibilidad.** Se toma de los juegos principales. No cuentan Leyendas: Arceus ni Leyendas: Z-A, que rehacen los movimientos de cada especie, y el segundo mezcla las formas regionales con las normales.
- **Los rivales no los usan.** Los movimientos nuevos van en una segunda parte de cada lista de `teachable_learnsets.h`, detrás del primer `MOVE_UNAVAILABLE`, y solo la lee `move_relearner.c`. `CanLearnTeachableMove()`, `GetSpeciesTeachableLearnset()` y `gTutorMoves` dan lo mismo que antes.
- **Tope de la lista.** `MAX_RELEARNER_MOVES` sube de 60 a 180. Mew es quien más necesita, 173. Si una lista no cabe, la compilación falla.
- **Alternativa descartada.** Repartir tutores nuevos por el mapa habría exigido personajes, diálogos y precios que Franer no ha pedido.

## Pruebas

| Prueba | Resultado |
|---|---|
| `RelearnerTutorPage.lua`, en las dos ROM: la lista exacta de Raichu al 54 y al 55, los 162 de Mew al 100 hasta el final, y aprender el último | 22/22 en cada una |
| `RelearnerLongLearnset`, `SummaryRelearnPrompts`, `RelearnerHeartsMash`, `PyramidSummaryRelearn` y `CapeBrinkUltimateMoves`, en la inglesa | Pasan |
| Pruebas del motor que empiezan por «The», con las dos nuevas de `test/teachable_regional_forms.c` | 14/14 |
| `test/validate-host.py` | 45/46. El fallo era que faltaba apuntar la prueba nueva en `cases.tsv`. Apuntada, `TestCaseInventory.py` pasa |

La ROM inglesa ocupa 25.567.160 B y la española 25.633.712 B, con unos 52 KB de listas nuevas. EWRAM 242.084 B e IWRAM 28.220 B, sin memoria fija nueva. El menú pide 1,2 KB más mientras está abierto. El formato de la partida no cambia.
