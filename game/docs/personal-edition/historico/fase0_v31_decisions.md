# Registro de decisiones

Estado inicial: pendiente de consulta y aprobación del usuario. Ninguna propuesta adicional es un requisito aprobado. Las reglas completas siguen en los extractos y en DESIGN_MASTER.md.

## Pendientes expresamente indicados en v3.1

| ID | Fuente | Decisión pendiente | Estado |
|---|---|---|---|
| D-01 | §5.2 | Naturaleza neutra concreta | Pendiente |
| D-02 | §9.1 | Dificultades Fácil y Experto; modificadores de líderes, rivales y campeones | Pendiente |
| D-03 | §11 | Obtención del Buscapelea; persistencia de solicitudes; líderes, rivales y Alto Mando | Pendiente |
| D-04 | §12.1 | Precios, localizaciones, dimensiones y sistema de mudanza | Pendiente |
| D-05 | §13 | Si entrenamiento y crianza consumen plazas de residentes | Pendiente |
| D-06 | §14 | Fórmulas de crecimiento y rendimiento de cultivos | Pendiente |
| D-07 | §15 | Tipo de interés diario, simple/compuesto, saldo máximo remunerado, redondeo, periodos sin jugar, momento de abono | Pendiente |
| D-08 | §16 | Ritmo de ganancia EV, entrenamientos simultáneos, coste, coste/ritmo de reducción, progreso con juego cerrado, cancelación/recogida anticipada | Pendiente |
| D-09 | §18.3 | Fecha de referencia estacional y efectos concretos | Pendiente |
| D-10 | §19 | Alternativa gráfica a capas dinámicas si existen límites GBA (validación previa) | Condicional |
| D-11 | §21.2 | Nombre, obtención y zonas especiales de restricción del objeto PC remoto | Pendiente |
| D-12 | §23.2 | Formatos, participantes, horarios de renovación, restricciones, recompensas, repetir torneo perdido en el día | Pendiente |

## Cuestiones adicionales propuestas en el análisis (no aprobadas)

| ID | Cuestión | Estado |
|---|---|---|
| P-01 | Plantel definitivo y alcance de formas/evoluciones | Por estudiar |
| P-02 | Compatibilidad con guardados de Pokémon World y entre versiones propias | Por estudiar |
| P-03 | Comportamiento seguro sin RTC y avances/retrocesos temporales | Por estudiar |
| P-04 | Definición exacta de paso válido; huevo inicial depositado en PC | Por estudiar |
| P-05 | Escalado argumental y especies por debajo de sus niveles evolutivos habituales | Por estudiar |
| P-06 | Medallas necesarias para habilidades en otras regiones | Por estudiar |
| P-07 | Criterios de compatibilidad para monturas | Por estudiar |
| P-08 | Objetos equipados de residentes | Por estudiar |
| P-09 | Variante de español | Por estudiar |
| P-10 | Nombre definitivo: Pokémon Adventura Mundi es provisional | Por confirmar |
| P-11 | Roadmap y arquitectura técnica | Por estudiar |

## Registro de resoluciones futuras

Registrar ID, fecha, alternativas, ventajas, inconvenientes, impacto técnico, decisión explícita del usuario y referencia de aprobación. No sustituir el original ni marcar decisiones como aprobadas sin evidencia. Las prohibiciones y condiciones de autorización de v3.1 continúan vigentes aunque no estén duplicadas en esta tabla.

## Evidencia añadida en Fase 0 (2026-12-02; ninguna resolución)

| ID | Alternativas a presentar cuando corresponda | Ventaja / inconveniente / coste técnico observado | Estado |
|---|---|---|---|
| P-02 | Mantener solo guardados v14–v15, o estudiar migraciones adicionales bajo autorización expresa | `SAVE_FORMAT_VERSION=15`, mínimo layout 14; la fuente rechaza otros. Migrar aumenta riesgo de pérdida y exige fixtures representativos. | Pendiente; no se usaron partidas reales. |
| P-03 | RTC real con política de fallo segura, o usar fallback temporal compatible si se aprueba | RTC falso está desactivado; ingresos y torneos diarios dependen de fechas confiables. Requiere pruebas de retroceso/avance y escritura. | Pendiente. |
| P-06 | Respetar estrictamente medallas de región actual según §8, usando la tabla existente, y aclarar destinos entre regiones | `src/field_move.c` ya tiene tabla por región; una regla distinta podría saltar historia. | Pendiente de matices, sin cambiar la regla aprobada. |
| P-11 | Ampliar servicios y tablas actuales o incorporar un módulo específico autorizado | La base contiene tres campañas, viaje, RTC, seguidores, Battle Net y Pokédex; reutilizar cuesta menos ROM/guardado, pero algunas opciones actuales contradicen v3.1. | Roadmap/arquitectura solo propuestos. |

Conflictos técnicos de base, **no decisiones de diseño abiertas**: RF-04 exige el mismo equipo, mientras `src/regional_travel.c` ofrece memoria de equipos y `src/region_switch.c` deposita el equipo en primera visita; §7 prohíbe vuelo libre, mientras Sky Charm lo permite. `FEATURES.md` declara guardado 14 frente al 15 del código. La futura implementación deberá obedecer v3.1 y proteger progreso; aquí solo se documenta. D-01 a D-12 conservan su estado original.
