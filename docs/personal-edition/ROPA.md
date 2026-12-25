# Ropa de «censurado» y «censurada»

Pedida y aprobada por Franer el 23 de diciembre de 2026 para la v1.5. El 24 de diciembre pidió además a «censurada» de negro con gabardina, y que las apariencias normales de Aura y Eco volvieran a la selección junto a las nuevas.

## Las nueve apariencias

| Selector | Chica | Chico |
|---|---|---|
| Hoenn | Aura, con su ropa original | Bruno |
| Johto | Lira | Eco, con su ropa original |
| Kanto | Hoja | Rojo |
| Cuarta | Summer: «censurada» de blanco | Night: «censurado» de negro |
| Quinta | Winter: «censurada» de negro con gabardina | No hay |

Franer puso los nombres Summer, Winter y Night, que son iguales en las dos ROM. Solo salen en el selector: el rival se sigue llamando «censurada» o «censurado».

## «censurado» (Night)

Es la cuarta opción de un chico. Parte del dibujo de Eco.

- Gorra toda negra, sin Poké Ball ni franja amarilla.
- Todo lo demás también es negro: chaqueta, camiseta, cuello, puños, zapatillas, mochila y pantalón largo. El cuello, los puños, las zapatillas y la mochila son algo más claros que la chaqueta para que las prendas se distingan, y el bajo de la camiseta es casi como el pantalón.
- Pelo castaño oscuro, que asoma bajo la gorra por delante y por la nuca.
- Barba completa y perfilada del mismo castaño: patillas, mandíbula y barbilla, con la nariz y la boca despejadas. En las miniaturas de frente sigue el trazo que dibujó Franer para la v1.7: patillas junto a las orejas, parte baja de las mejillas, mandíbula y barbilla, con un píxel más de piel junto al ojo. Los píxeles granates que quedaban de la ropa de Eco en las piernas, las mangas y la espalda son negros.

## «censurada» de blanco (Summer)

Es la cuarta opción de una chica. Parte del dibujo de Aura.

- Ropa y pantalón largo blancos, con cinturón y bolsa negros.
- Chaleco con el ribete oscuro donde el original lo llevaba blanco: la línea del centro, que se curva por el pecho y tiene el tono de los bordes del pantalón, y los bordes de abajo, en negro. En las miniaturas de frente solo se ve la línea.
- Pañuelo blanco con una banda negra en el borde y un toque negro en las puntas.
- Pelo castaño muy oscuro y algo rizado. En las miniaturas del mapa los rizos son solo reflejos alternos.

## «censurada» de negro (Winter)

Es la quinta opción de una chica.

- Gabardina negra larga y abierta por delante, con cinturón gris, y pantalón, botas y guantes negros. No lleva pañuelo.
- Pelo largo y rizado, que también cae por detrás de la cabeza. Franer pidió estrecharlo por los lados y, en el retrato, rellenar el hueco a la altura de los oídos.
- Tiene todos los dibujos de un protagonista: retrato de frente y de espaldas, caminar, correr, las dos bicis, surf, movimientos de campo, pesca, riego, decoración, buceo, bici de los créditos, icono del mapa y cara del Pase Frontera.

## Al hacer surf y al bucear

Pedido por Franer el 24 de diciembre, tras probar la ROM.

**Surf.** La montura es el dibujo del Pokémon que acompaña al jugador. Antes el personaje iba siempre a la misma altura y la mitad de abajo del Pokémon se pintaba encima, así que parecían dos dibujos superpuestos. Ahora cada especie tiene medido el sitio del lomo:

- De lado, el personaje va sentado detrás de la cabeza, con las piernas a la vista.
- De frente, la cabeza del Pokémon va delante y el personaje asoma por detrás.
- De espaldas, el personaje va delante y se le ve entero.
- Con un Pokémon alto, como Gyarados, el personaje sube poco a poco al montar y baja antes de saltar a tierra.

`tools/surf_mounts/generate_seats.py` mide las 1216 especies con dibujo propio y escribe `src/data/object_events/surf_mount_seats.h`. Las formas sin dibujo propio usan una posición común. Hay que ejecutarlo si cambia el dibujo de un Pokémon en el mapa. El código está en `src/field_effect_helpers.c`.

**Buceo.** Night, Eco, Bruno, Summer, Lira y Aura buceaban con la silueta azul de Bruno o de Aura, y Rojo, Hoja y Winter con una silueta azul propia. Ahora las nueve apariencias tienen su dibujo (`underwater.png`) y su paleta (`underwater.pal`), con la ropa de cada una oscurecida por el agua. Salen de los dibujos de surf con `tools/player_outfits/build_dive.py`.

**Armario.** Los de Villa Raíz, el chalé y el Hub ya no mencionan que sea gratis.

## Quién la lleva

La elige quien juega, al empezar o en un armario. El nombre solo decide el aspecto del rival (`src/rival_variant.c`):

- Un chico llamado «censurado» tiene de rival a «censurada», vestida de negro con la gabardina.
- Una chica llamada «censurada» tiene de rival a «censurado», vestido de negro.
- Con cualquier otro nombre, Aura y Bruno llevan su ropa original.

Eco conserva su ropa original y ya no se cambia el aspecto con «censurado».

Las partidas no cambian de formato. `VAR_PLAYER_PALETTE` guarda 24 para la cuarta opción y 30 para la quinta. Una partida que ya usaba a la chica de Hoenn o al chico de Johto vuelve a mostrar a Aura o a Eco, y «censurada» de blanco y «censurado» se eligen en el armario. Hay armarios en la habitación del protagonista en Villa Raíz, desde la v1.7, en el Hub, al que se llega tras ganar la Liga de Hoenn, y en el chalé.

El armario de Villa Raíz ocupa el sitio del mapa de la pared, que no se podía leer. La habitación del rival tiene otro, que solo muestra un texto. Los dos son personajes del mapa (`OBJ_EVENT_GFX_WALL_WARDROBE` desde la v2.0, con el mismo dibujo del Hub), así que no cambian los gráficos de la casa.

## Retoques de la v2.0

Pedidos por Franer el 25 de diciembre de 2026.

**Armarios de Villa Raíz.** Se pintaban dentro de la casilla de la pared, así que quedaban colgados por encima del suelo y rozaban el techo. `OBJ_EVENT_GFX_WALL_WARDROBE` usa el mismo dibujo, 8 píxeles más abajo y sin sombra, y las patas quedan a la altura del televisor y la mesa. La casilla que ocupa y la forma de usarlo no cambian. El del Hub está en medio de la sala y sigue igual. Una partida guardada dentro de la habitación con la v1.9 enseña el armario en su sitio antiguo hasta que se sale y se vuelve a entrar, porque el juego guarda los personajes del mapa.

**Pantalla del nombre.** El muñeco que camina junto al nombre salía de los gráficos del rival, que no conocen las apariencias, y siempre era Bruno o Aura. Ahora sale de los del jugador (`NamingScreen_CreatePlayerIcon`, en `src/naming_screen.c`).

| Prueba, en la ROM española | Resultado |
|---|---|
| `NamingScreenLook` (nueva), las nueve apariencias: teclado, pantalla de Abedul y primer mapa | 81 de 81, también en la ROM para jugar. En la v1.9 fallan las siete que no son de Hoenn |
| `PlayerAppearance`, las nueve apariencias | 55 de 55 cada una |
| `PersonalNameTyped`, `HubWardrobeSprite`, `VerifyBedroomPC` | 48 de 48, 9 de 9 y 77 de 77 |
| `OutfitPickerStress`, `OutfitTransitionMash`, `HoennIntroClock` | 18 de 18, 52 de 52 y 8 de 8 |
| `FrontEndSoftReset`, `StoryProgress`, `SmokeBoot` | 74 de 74, 31 de 31 y 10 de 10 |
| Partida de la v1.9 guardada en la habitación: continuar, guardar y volver a continuar | Conserva nombre, apariencia y equipo |

También se ha visto en el emulador responder «No» al nombre y elegir otro género y otra apariencia. La lista completa de recorridos no se ha repetido con este cambio.

## Dónde está

- `graphics/player_outfits/`: los dibujos, con una carpeta por cada apariencia nueva. Los de Aura y Eco son otra vez los originales.
- `src/player_outfit.c`: la lista, los nombres y los gráficos. `src/player_outfit_picker.c` muestra cuatro o cinco filas en la misma ventana, así que se quitó la línea «Ver» de las flechas.
- `src/intro_credits_graphics.c`, `src/region_map.c` y `src/frontier_pass.c`: la bici de los créditos, el icono del mapa y la cara del pase.

`object_events/palettes/may.pal` la usan también otros dibujos del mapa, así que no se ha tocado. «censurada» de blanco usa esa misma paleta con otros índices, y «censurada» de negro tiene la suya. «censurado» también tiene su paleta de mapa (`franer/ow.pal`), así que la de Eco no cambia.

La ROM española ocupa 22.864 KB de 32 MB. La memoria de trabajo no cambia.

## Comprobaciones

Del surf, el buceo y el armario, en la ROM española y con el emulador:

| Prueba | Resultado |
|---|---|
| `WaterFieldMoves`, con Night y con Winter: surf, cascadas de las tres regiones y buceo | 74 de 74 cada una |
| `WaterFieldMoves`, surf con otro acompañante y surf desde la bici | 54 de 54 y 53 de 53 |
| `ContinueOddMoments`, guardar y continuar en surf y bajo el agua, con Summer | 71 de 71 |
| `FishingAcrossRegions`, también pescando en surf, con `PW_TEXT_MAP` | 164 de 164 |
| `Route41SurfArrival` y `OweSurfLedgeFuzz` | 15 de 15 y 18 de 18 |
| `PlayerAppearance`, Bruno, Night, Aura y Winter | 55 de 55 cada una |
| `Phase9Appearance`, Night | 38 de 38 |
| `WaterFieldMoves` en la ROM inglesa, con Night | 74 de 74 |
| `test/sprite_exhaustion_field_effects.c` | 70 de 70 |

Las nueve apariencias se han visto bucear en el emulador. En surf se han visto diecisiete Pokémon en las cuatro direcciones, de Poliwag a Wailord. Los 143 dibujos de Pokémon activos en el juego que pueden usar Surf se han revisado uno a uno en láminas hechas con los mismos dibujos y posiciones, y se subió la montura de los que dejaban al personaje en el aire.

### Las nueve apariencias

Con las nueve apariencias, en la ROM española y con el emulador:

| Prueba | Resultado |
|---|---|
| `PlayerAppearance`, las cinco de chica y las cuatro de chico | 43 de 43 cada una. Con el armario de Villa Raíz, 55 de 55 con Night y con Winter |
| `Phase9Appearance`, «censurada» de negro, «censurada» de blanco, «censurado» y Aura | 38 de 38 cada una |
| `WaterFieldMoves`, «censurada» de negro, «censurada» de blanco y «censurado» | 74 de 74 cada una |
| `AdventuraBikes`, «censurada» de negro, «censurada» de blanco y «censurado» | 84 de 84 cada una |
| `Companions`, nombres y aspectos del rival, chico y chica | 66 de 66 cada una |
| `Companions`, huevo, como «censurado» y como «censurada» | 14 de 14 cada una |
| `Companions`, pulsera, como «censurado» | 108 de 108 |
| `OutfitPickerStress` y `OutfitTransitionMash` | 18 de 18 y 52 de 52 |
| `AppearanceLegacy`, valores 12, 18, 24, 30 y 36 en partidas de chico | 3 de 3 cada una |
| `test/validate-host.py` | 44 de 44 |
| `tools/localization/check.py` | Sin errores |

El riego, la decoración, el icono del mapa, el mapa del Frente Batalla y los créditos se han visto en el emulador con «censurada» de negro, «censurada» de blanco y «censurado». En los créditos también se han visto «censurado» y «censurada» de negro como rivales. `Phase9Appearance` buscaba el armario y la puerta del chalé donde estaban antes de la reforma, y se han corregido sus coordenadas.

La ROM inglesa compila, pero no se ha probado en el emulador con este cambio. `FishingAcrossRegions` pasa entero con `PW_TEXT_MAP`. Sin esa tabla compara los textos del consejero con el inglés y da dos fallos. Falta la prueba de Franer en partida.
