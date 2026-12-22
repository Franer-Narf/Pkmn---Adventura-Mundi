# 10.6 — Revisión del idioma

La revisión cubre los 33.251 textos de la ROM española. Se han corregido 640. Ahora se puede escribir con Ñ, Ü y vocales con tilde. Arceus sigue fuera de las dos ROM.

La ROM inglesa no cambia respecto a 10.5.

## Decisión de Franer

«Muy bien, se autoriza a la 10.5 y seguidamente de la 10.6.»

## Qué se ha corregido

La mayoría de los fallos venía de los textos reutilizados de Base Hispana, sobre todo en Hoenn.

| Tipo | Ejemplo |
|---|---|
| Tildes que la norma actual no usa | «sólo», «éste», «aquél» → «solo», «este», «aquel» |
| Erratas y concordancias | «no hay quién entrene» → «no hay quien entrene» |
| Frases que suponían que juega un chico | Reescritas sin género |
| Nombres distintos para la misma cosa | «Superball» y «Super Ball» → «Super Ball»; «Orbe Rojo» → «Esfera Roja» |
| Dobles espacios y signo de dinero | «¥500» → «500¥» en las frases; en las tablas de precios se queda delante para que las cifras queden alineadas |

Los nombres de los objetos coinciden ahora en la mochila, las tiendas y los diálogos. Torre Desafío (Kanto) y Colina Desafío (Hoenn) son dos lugares distintos y conservan sus nombres.

La revisión combinó un corrector ortográfico, búsquedas por patrones y lectura de los casos dudosos. No es una lectura completa de principio a fin por una persona. Las campañas de 10.8 siguen siendo la prueba definitiva del tono.

## Teclado

La pantalla para poner nombres de la ROM española añade:

- **Letras:** Ñ y Ü, en mayúscula y minúscula, en la última columna.
- **Símbolos:** Á É Í Ó Ú y á é í ó ú, a la derecha de los números.

También se recupera la Y en el teclado del chat de la Sala Unión, que faltaba en la versión española. El teclado de la ROM inglesa no cambia. Una partida con esos nombres se abre en la ROM inglesa y se ven bien; se ha comprobado con los dos nombres de la prueba.

`SpanishKeyboard.lua` escribe dos nombres de caja con esas teclas, guarda, reinicia y continúa: 7/7. Con la ROM de 10.5 la misma prueba falla, como debe.

## Control para que no vuelvan

`check.py` tiene una regla nueva, «estilo». Avisa de tildes antiguas, dobles espacios, signos de dinero mal colocados y nombres distintos del glosario. Encuentra 391 casos en los textos de 10.5 y ninguno en los actuales.

## Arceus

`tools/verify_arceus_exclusion.py` comprueba ahora también la ROM española con `--es` y busca el nombre dentro de cada ROM. Resultado en las dos: ninguna forma activa (18/18) y ningún texto que lo nombre.

## Campañas repetidas con la ROM española revisada

| Campaña | Resultado |
|---|---|
| Hoenn | 87/87 comprobaciones, 84 tramos, sin repetir ninguno |
| Kanto | 58/58 comprobaciones, 55 tramos, sin repetir ninguno (sin las Islas Sete) |

Las dos van desde una partida nueva hasta el final de la Liga. Se jugaron con una compilación que solo se distingue de la publicada en tres bytes: un número de línea que usa la depuración. Johto no se repitió: se validó en 10.5 y aquí cambian 8 de sus textos.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `check.py` con 10.2, 10.3, 10.4 y 10.5 exigidas | PASS, 0 infracciones |
| `widths.py` | PASS, 0 líneas fuera del cuadro |
| `inventory.py --es --verify-rom` | PASS, 0 textos fuera del inventario |
| Partida inglesa → española → inglesa, y al revés | Equipo, objetos, flags, dinero, nombre, posición y versión 16/AMND iguales en cada paso |
| `verify_arceus_exclusion.py`, en las dos ROM | PASS |
| `test/validate-host.py` | 33/44, los mismos 11 fallos que en 10.1; se tratan en 10.7 |

| Artefacto | SHA-256 |
|---|---|
| ROM inglesa (la de 10.5) | `4cf03933715a1b94b121f0132a98c3873939a149779b1e8812ee87c623776301` |
| ROM española | `494dcfc35c42d8fa482dc56918f2492ac013682ab42213cfbee0c8f557374964` |
| ELF español | `0891f94c03a3f167dbd29249dbf53eed372642633a528acf949ea3b653cd2df3` |
| Mapa español | `31629c1f8a0f52a4b636f51d79be8b462e6bef204fc2d83d5fab1331baaff616` |

## Reproducción

Desde `game/`:

```sh
make modern -j4
python3 tools/localization/build_es.py
python3 tools/localization/check.py --require 10.2 --require 10.3 --require 10.4 --require 10.5
python3 tools/localization/widths.py
python3 tools/verify_arceus_exclusion.py --es
```

La prueba del teclado usa los símbolos de `build/es`; su uso está en la cabecera de `test/overworld/lua/SpanishKeyboard.lua`.

Las ROM no se publican en el repositorio.
