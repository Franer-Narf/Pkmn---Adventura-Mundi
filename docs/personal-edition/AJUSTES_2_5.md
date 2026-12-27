# Correcciones, dificultad y escalado de la 2.5

## Auditoría previa de A12 · RF-21

Se revisaron `game/src/wild_scaling.c`, `game/test/battle/wild_scaling.c`, [§10](v3.3/WILD_ENCOUNTERS.md) y [las decisiones de 4.3 y de comienzo de partida](DECISIONS.md) sobre la base `c7b8337b`. La revisión es anterior al cambio de código.

| Etapa permanente | Límites previos | A12 |
| --- | --- | --- |
| Primera no final | 1–15 | 1–15 |
| Segunda no final | 12–35 | 12–35 |
| Segunda final | 12–75 | 1–100 |
| Tercera final | 25–75 | 1–100 |
| Sin evolución | 1–75 | 1–100 |

La clasificación usa las evoluciones permanentes habilitadas, los predecesores y, cuando procede, la forma base de una variante. Los límites de las dos primeras filas prevalecen sobre cualquier sorteo. Para las demás filas se aplica el intervalo general aprobado. Con media 50 una tercera etapa final necesita poder salir tanto a 20 como a 80. Conservar 25–75 impediría ambos resultados.

La referencia sigue siendo la media del equipo activo redondeada al entero más próximo, con los medios hacia arriba. Cuenta a los debilitados. Excluye huevos, huecos, datos inválidos y cajas. Se conserva la alternativa local sin equipo válido. Con media inferior a 12 el techo es la media más la mayor de dos cantidades, 2 o la mitad entera de la media, respetando los límites de la especie. Con media 5 el techo es 7 para una especie sin mínimo superior. La referencia se ajusta al intervalo antes de sortear.

El sorteo previo reserva 2 % al centro, asigna peso 3 a las distancias 1–9 y 2 a 10–20. La distribución A12 conserva el centro, asigna peso 2 a 1–19 y 1 a 20–30 por lado. Suma 2 + 2 × (19 × 2 + 11) = 100. Con recortes, el 98 % se reparte en proporción a los pesos válidos, sin trasladar resultados inválidos al extremo. Con un único nivel se elige ese nivel sin sortear.

El código común se usa en los encuentros ordinarios, brotes, DexNav y los guiones que ya lo invocaban, como Rotom. La Sierpe y la Pirámide conservan `WILD_KEEP_ORIGINAL_LEVEL`. No se cambia qué encuentros entran al escalado ni qué especies se eligen.
