# Pokéathlon

Pedido por Franer entre el 25 y el 26 de diciembre de 2026, probado por él en diez ROM aparte y aprobado para la v2.4: «Y se puede ya pasar a 2.4, no hace falta otra Rom, buen trabajo.»

## Dónde está

La Carpa Pokéathlon queda al oeste de la Ruta 35 de Johto, por un camino de arena. Fuera tiene una pista con Pokémon corriendo y un podio. En la planta baja están los mostradores de las dos carreras, una batidora de Pokécubos y un anciano que regala el Tubo Pokécubos a quien no lo tenga. Por la escalera se sube a las gradas.

## Carreras

Corren tres, cada uno en una calle al azar que avanza con su corredor. Cada equipo tiene su color en la barra de arriba, en la sombra y en los resultados. Al llegar a la meta, A salta la espera de los demás.

- **Saltaobstáculos:** un Pokémon, y A para saltar. Saltar justo antes de la valla da velocidad, y chocar la quita. Hay 15, 20 o 25 vallas según el nivel, y algunas son dobles.
- **Carrera Relevos:** tres Pokémon. Arriba y abajo esquivan, A salta el barro y B da el relevo. L y R también lo dan. Correr y saltar cansan, y esperar recupera. El relevo sobre una franja azul da velocidad.

## Competir y entrenar

Se compite una vez por día de juego, entre las dos carreras. Entrenar es gratis y no tiene límite.

| Nivel | Cuota | Premio del 1.º |
|---|---|---|
| Fácil | 3000 | 6000 |
| Normal | 3000 | 12500 |
| Difícil | 3000 | 30000 |

El primero recupera también la cuota, el segundo solo la cuota y el tercero la pierde.

Correr sube la amistad de los que participan, también al entrenar:

| Nivel | Sin chocar (1.º / 2.º / 3.º) | Chocando (1.º / 2.º / 3.º) |
|---|---|---|
| Fácil | 15 / 10 / 5 | 5 / 3 / 1 |
| Normal | 30 / 20 / 10 | 7 / 5 / 3 |
| Difícil | 50 / 30 / 10 | 10 / 7 / 5 |

## Estrellas

Cada especie tiene de 0 a 5 estrellas en Velocidad, Salto, Precisión, Resistencia y Fortaleza. Parten de las de HeartGold y SoulSilver con una menos. Las condiciones suben hasta cuatro, sin pasar de cinco: Dulzura para Velocidad, Belleza para Salto, Ingenio para Precisión, Dureza para Resistencia y Carisma para Fortaleza. Los datos están en `game/src/data/pokeathlon_performance.h`.

Un Pokémon come todos los Pokécubos que se le den. El lustre ya no pone límite, tampoco para los concursos.

## Apuestas

En las gradas se elige una carrera, después por quién apostar y después cuánto: 500, 1000, 2000, 5000 o 10000, o solo mirar. Los tres participantes los lleva el juego y no hay límite diario. Si gana el elegido, se cobra la apuesta por su cuota. La cuota sale de las estrellas de cada uno, va de 1,1 a 9,9 y deja a la casa alrededor de un 10 %. B salta al final de la carrera.

Los Pokémon que corren en la pista de las gradas y el que anima cambian en cada visita.

## Datos técnicos

- Código en `game/src/pokeathlon.c`, guiones en `game/data/scripts/pokeathlon.inc` y en los mapas `PokeathlonDome`, `PokeathlonDome_Lobby` y `PokeathlonDome_Stands`.
- El formato de la partida guardada no cambia. La competición del día usa `FLAG_DAILY_POKEATHLON_COMPETED`, que antes estaba libre.
- Las cuotas se ajustaron con miles de carreras simuladas. En el emulador, 392 carreras apostadas dieron las victorias esperadas con un margen normal, y el dinero cuadró en todas.
