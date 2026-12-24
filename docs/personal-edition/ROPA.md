# Ropa de «censurado» y «censurada»

Pedida y aprobada por Franer el 23 de diciembre de 2026 para la v1.5. Cambian dibujos y paletas, y qué paleta usan los créditos, el icono del mapa y el Pase Frontera. No cambian las partidas guardadas.

## «censurado»

Es el aspecto masculino de Johto.

- Gorra toda negra, sin Poké Ball ni franja amarilla.
- Chaqueta negra y pantalón largo negro. En el mapa el pantalón apenas cambia, porque el corto ya llegaba a las zapatillas.

## «censurada»

Es el aspecto femenino de Hoenn.

- Ropa y pantalón largo blancos, con cinturón y bolsa negros.
- Chaleco con el ribete oscuro donde el original lo llevaba blanco: la línea del centro, que se curva por el pecho y tiene el tono de los bordes del pantalón, y los bordes de abajo, en negro. En las miniaturas de frente solo se ve la línea.
- Pañuelo blanco con una banda negra en el borde y un toque negro en las puntas.
- Pelo castaño muy oscuro y algo rizado. En las miniaturas del mapa los rizos son solo reflejos alternos.

## A quién afecta

Los colores van con el aspecto, no con el nombre. Quien elija el aspecto masculino de Johto o el femenino de Hoenn lleva esta ropa, y también Eco y Aura cuando aparecen con esos aspectos. Cambian los retratos de combate y las poses de caminar, correr, bicicleta, surf, pesca, riego, decoración y movimientos de campo. También cambian la bicicleta de los créditos, el icono del mapa y la cara del Pase Frontera. Las figuras de buceo no cambian.

Los créditos, el icono del mapa y el Pase Frontera usaban siempre al protagonista de Hoenn. Con el aspecto masculino de Johto usan ahora sus mismos dibujos en negro: `johto_brendan_credits.pal`, `region_map/johto_brendan_icon.pal` y `frontier_pass/map_heads_johto_male.pal`.

`object_events/palettes/may.pal` la usan también otros dibujos del mapa, así que no se ha tocado: las miniaturas de «censurada» cambian de índice de color dentro de la misma paleta.

## Comprobaciones

En la ROM española, con el emulador:

| Prueba | Resultado |
|---|---|
| `PlayerAppearance`, como «censurado» y como «censurada» | 42 de 42 cada una |
| `AdventuraBikes` («censurada») | 84 de 84 |
| `WaterFieldMoves` («censurada») | 74 de 74 |
| `Companions`, pulsera, como «censurado» y como «censurada» | 108 de 108 cada una |
| `Companions`, huevo, chico y chica | 14 de 14 cada una |
| `Companions`, lugares, como «censurada» | 108 de 108 |
| `FishingAcrossRegions`, con el chaleco definitivo | 164 de 164 |
| `test/validate-host.py` | 44 de 44 |
| `tools/localization/check.py` | Sin errores |

`FishingAcrossRegions` da dos fallos en el texto del consejero si se lanza sin `PW_TEXT_MAP`, porque compara con el inglés. Los diálogos españoles son los correctos: Elm en Pueblo Primavera y Papá en la Ruta 104. `Companions` contaba los colores de «censurado» y Eco sin el intercambio de aspecto de `rival_variant.c`, y se ha corregido la prueba.

El riego, la decoración, la bici de los créditos, el icono del mapa y el Pase Frontera se han visto en el emulador como «censurado» y como «censurada».

La ROM inglesa compila, pero no se ha probado en el emulador con este cambio. Falta la prueba de Franer en partida.
