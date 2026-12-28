# Tipo en los combates y pista del Pokéathlon (A11 y A02)

Versión 2.5. Franer aprueba el aspecto de los dos el 28 de diciembre de 2026: «Ambas aprobadas, perfecto.»

## A11. Tipo junto al nivel

Los iconos de tipo salen al elegir un ataque, como antes. Sus posiciones eran las del indicador original y con la barra actual quedaban debajo de ella: en los combates individuales apenas se veían y en los dobles salían cortados.

- **Sitio:** en la línea del nombre, fuera de la barra. En el rival van a la derecha del nivel. En el jugador, justo a su izquierda, porque ese nivel ya toca el borde de la pantalla. Se colocan según la anchura del nivel y siguen el balanceo del indicador.
- **Dibujo:** iconos completos de 11×11. Los anteriores eran medios iconos de 8 píxeles. Usan los símbolos de tipo que ya tenía el PC y los colores de siempre.
- **Nombres largos:** en el lado del jugador, un nombre de más de 50 píxeles, o de 45 al nivel 100, pasa a la letra estrecha que ya usaba el indicador. Caben todas las especies del juego. Un mote de doce letras de las más anchas toca el primer icono.
- **Sin cambios:** qué tipo se muestra, cuándo se oculta y el efecto de Ilusión. Al salir del menú los iconos desaparecen a la vez, sin deslizarse.

Código en `game/src/type_icons.c` y `game/src/bw_battle_ui.c`. Iconos en `game/graphics/types/battle_icons1.png` y `battle_icons2.png`.

## A02. Pista exterior

La puerta está en la columna 11 y las tres calles ocupaban cuatro casillas, de la 9 a la 12, así que su centro caía media casilla a la izquierda. Ahora ocupan tres, de la 10 a la 12, una por calle, y la del medio queda delante de la puerta. La casilla que sobra es arena, que ya se pisaba igual. No cambian la pista horizontal, el interior ni las pruebas.

## Pruebas

En mGBA, con ROM españolas e inglesas de prueba que empiezan ante la Carpa y lanzan combates preparados:

- Siete combates por idioma, tres individuales y cuatro dobles, con uno y dos tipos, niveles de 5 a 100, los dos sexos y sin sexo, estados, motes anchos y tormenta de arena. Sin superposiciones, salvo la del mote de doce letras anchas.
- Combate doble con los ocho iconos: 36 sprites, 286 teselas y 6 paletas de objetos libres, igual que antes del cambio. Tras 15 entradas y salidas del menú se recupera todo. Durante el turno no queda ningún icono.
- Pista: se llega a la puerta desde las casillas 10, 11 y 12, se entra y se vuelve a la casilla 11.
- `check.py`, `ValidateMapEvents.py` y `ValidateDoorAnims.py`.

Sin comprobar: combates en consola y en una partida de Franer. No cambia el guardado.
