## 9. Experiencia y dificultad

Conservar el reparto de experiencia existente y los multiplicadores configurables. Verificar su funcionamiento y persistencia.

Dificultad única y escalado de entrenadores siempre activo: eliminar selectores Fácil/Normal/Difícil/Experto y opción de desactivar este escalado. Reutilizar la inteligencia artificial original de cada entrenador; no crear IA nueva ni modificadores especiales por dificultad.

### 9.1. Escalado de entrenadores

Nivel de referencia N: el mayor nivel de los Pokémon del equipo activo, excluyendo huevos y espacios vacíos e incluyendo Pokémon debilitados. Si no existen Pokémon válidos, utilizar una alternativa segura basada en las reglas originales, sin permitir combates inválidos.

- Límite inferior: max(1, ceil(85 × N / 100)).
- Límite superior: min(100, floor(115 × N / 100)).
- Cada Pokémon adversario recibe un sorteo uniforme e independiente entre todos los enteros del intervalo inclusivo.
- Usar aritmética entera (inferior: (85*N+99)/100 con división entera; superior: (115*N)/100 con división entera) y respetar los niveles 1–100.
- Ejemplos: N=5 → 5–5; N=50 → 43–57; N=80 → 68–92; N=100 → 85–100.

Aplicar a entrenadores ordinarios, rivales, líderes, Alto Mando, campeones, revanchas, Battle Net y competiciones. Generar los niveles una sola vez al inicio de cada combate, no durante el combate; nuevos sorteos en cada revancha. No imponer el nivel original como mínimo. Conservar especies, composición y estrategia del equipo original o variante de revancha correspondiente; adaptar movimientos al nivel para que sean legales, reutilizar objetos apropiados y la IA existente. Si el nivel impide aumentar la dificultad, aprovechar los equipos, movimientos y objetos ya disponibles, sin inventar otro modo de dificultad. Resolver incompatibilidades argumentales con evidencias y autorización si afectan al diseño.

No aplicar el máximo del equipo ni el intervalo 85–115 % a encuentros salvajes: §10 conserva la media aritmética, el redondeo, la distribución y los límites evolutivos originales. Centralizar las funciones de ambos sistemas sin mezclar sus referencias ni modificar las tablas de encuentros individualmente.

