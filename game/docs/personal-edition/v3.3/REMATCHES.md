## 11. Revanchas y Buscapelea

Permitir revanchas ilimitadas contra entrenadores derrotados mediante un dispositivo recargable con pasos.

Estudiar implementaciones compatibles del Buscapelea antes de crear un sistema nuevo.

Configuración aprobada:

- Recarga: 100 pasos válidos.
- Probabilidad de aceptación: 50 % independiente por entrenador elegible y activación.
- Alcance: todos los entrenadores elegibles visibles en pantalla.
- Ubicación: todos los lugares compatibles, incluyendo exteriores, interiores, cuevas y gimnasios.
- Consumir la carga incluso cuando ningún entrenador acepte.
- Número máximo de revanchas: ilimitado.

No incluir entrenadores que todavía no hayan sido derrotados.

Objetivo: todos los entrenadores previamente derrotados pueden ofrecer revanchas, incluidos líderes, rivales, Alto Mando y entrenadores argumentales. Separar el combate de los eventos únicos y conservar las restricciones de contexto y seguridad del motor. No repetir scripts argumentales ni generar adversarios alternativos innecesarios. Si un entrenador concreto no puede habilitarse con seguridad, documentar el caso y solicitar decisión antes de recortar cobertura.

Reutilizar gRematchTable y las variantes progresivas existentes donde correspondan: seleccionar según la progresión original (medallas, Liga y registros existentes); tras derrotar todas las variantes, reutilizar la última disponible. Si no existen variantes, utilizar el equipo original sin crear equipos nuevos. No almacenar niveles de cada combate ni un historial nuevo por entrenador.

Mostrar de forma clara qué entrenadores aceptan o rechazan la revancha.

Otorgar experiencia y recompensas económicas normales cuando corresponda.

No repetir entregas únicas, medallas, desbloqueos o acontecimientos argumentales.

Generar nuevamente los niveles de los Pokémon adversarios en cada combate conforme a §9: 85–115 % del mayor nivel del equipo activo, con sorteo independiente y límites 1–100.

Guardar persistentemente la carga del Buscapelea.

Queda pendiente definir su momento de obtención, persistencia de solicitudes aceptadas y los mecanismos seguros de acceso a revanchas de líderes, rivales y Alto Mando; su inclusión es un requisito, no una cuestión de alcance pendiente.

