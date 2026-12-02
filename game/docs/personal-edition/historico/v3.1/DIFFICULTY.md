## 9. Experiencia y dificultad

Conservar el reparto de experiencia existente y los multiplicadores configurables.

Verificar su funcionamiento y persistencia.

Implementar dificultad modificable durante la partida y escalado activable o desactivable.

Utilizar la media aritmética de los niveles del equipo activo, excluyendo huevos e incluyendo Pokémon debilitados.

Si el equipo no contiene Pokémon válidos para calcular la media, utilizar una alternativa segura basada en las reglas originales del juego.

### 9.1. Entrenadores comunes

- Normal: niveles aleatorios entre el 85 % y el 110 % de la media del equipo.
- Difícil: niveles aleatorios entre el 95 % y el 120 % de la media del equipo.

Cada Pokémon enemigo recibirá un sorteo independiente y uniforme entre los niveles enteros válidos.

Calcular el límite inferior redondeando hacia arriba y el superior redondeando hacia abajo.

Respetar los límites 1–100.

Si el intervalo no contiene un entero válido, utilizar el nivel entero válido más próximo.

Generar los niveles una sola vez al comenzar cada combate.

No recalcular durante el combate.

Generar niveles nuevos en cada revancha.

No aplicar como mínimo obligatorio el nivel original de los entrenadores comunes.

Mantener las especies originales durante los combates argumentales, salvo cambios autorizados.

Adaptar sus movimientos al nivel generado.

Cuando el límite de nivel impida aumentar más la dificultad, utilizar inteligencia artificial, movimientos, objetos equipados y composición de equipos.

Las dificultades Fácil y Experto y los modificadores especiales de líderes, rivales y campeones deberán implementarse únicamente después de validar sus parámetros con el usuario.

