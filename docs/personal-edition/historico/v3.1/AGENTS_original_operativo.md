# AGENTS.md — Pokémon Adventura Mundi (nombre provisional)

## Autoridad y alcance

Proyecto basado en https://github.com/evilchinesefood/PKMN-World para GBA. La especificación aprobada de referencia es `docs/personal-edition/DESIGN_MASTER.md` (v3.1 original íntegra). No modificar requisitos, fórmulas, restricciones ni decisiones de diseño aprobadas sin autorización del usuario.

Este AGENTS.md contiene reglas operativas permanentes. La única adaptación documental del §26 original es que DESIGN_MASTER.md ocupa el papel de documento maestro y AGENTS.md el de coordinador. Los extractos temáticos son copias literales; no constituyen requisitos nuevos. El roadmap y otras propuestas añadidas no son decisiones aprobadas. En caso de divergencia, comprobar el original y registrar el conflicto; no resolverlo mediante suposiciones ni modificar el diseño por iniciativa propia. Conservar instrucciones preexistentes del repositorio compatibles; informar de conflictos y de instrucciones AGENTS.md de ámbito más específico.

## Principios obligatorios (texto original)

## 2. Principios de desarrollo

- Priorizar la estabilidad y la compatibilidad con GBA.
- Conservar las tres campañas existentes.
- Mantener excluidos a Arceus, sus formas, eventos y mitología de la creación.
- Reutilizar funcionalidades existentes antes de crear otras nuevas.
- Consultar proyectos compatibles antes de implementar sistemas complejos.
- Revisar licencias, autorizaciones y créditos de todos los componentes incorporados.
- No fusionar repositorios completos indiscriminadamente.
- Adaptar módulos y commits concretos.
- No modificar los repositorios de referencia.
- Trabajar por fases, mediante cambios pequeños y reversibles.
- Compilar y ejecutar pruebas después de cada cambio relevante.
- No modificar innecesariamente el formato de guardado.
- No descargar ni distribuir ROM comerciales.
- No publicar cambios sin autorización del usuario.
- No declarar una funcionalidad terminada sin pruebas suficientes.
- No modificar decisiones de diseño aprobadas sin autorización del usuario.
- Documentar alternativas, ventajas, inconvenientes y costes técnicos.
- Centralizar las configuraciones y evitar valores duplicados.
- No implementar funcionalidades adicionales no aprobadas.
- Registrar las decisiones pendientes antes de implementar comportamientos ambiguos.


## Flujo de trabajo obligatorio

1. Antes de trabajar, leer `docs/personal-edition/PROJECT_STATUS.md`, `REQUIREMENTS.md`, `DECISIONS.md`, `ROADMAP.md`, `TEST_PLAN.md` y `PHASE_DELIVERABLES.md` (todos dentro de `docs/personal-edition/`). Revisar el estado de Git y el alcance autorizado. No sobrescribir cambios ajenos.
2. Consultar el índice `INDEX.md` y los bloques temáticos aplicables, incluyendo sus dependencias. Consultar DESIGN_MASTER.md cuando haya ambigüedad, interacción entre sistemas o duda sobre una regla. Para la auditoría inicial, leerlo íntegramente (por tramos si es necesario), sin confiar exclusivamente en la carga automática de AGENTS.md.
3. Antes de reutilizar código, consultar `REFERENCES.md` e `INTEGRATIONS.md`. Mantener el orden de preferencia original del §3. No modificar repositorios de referencia ni importar recursos sin comprobar permisos y compatibilidad.
4. Registrar requisitos afectados, decisiones pendientes, dependencias, riesgos de ROM/memoria/guardado y pruebas. Si falta aprobación de un comportamiento ambiguo, no implementarlo; continuar solo tareas independientes autorizadas.
5. Trabajar en cambios pequeños y reversibles. Compilar y probar tras cada cambio relevante. Distinguir resultados reales de previsiones; no declarar pruebas no ejecutadas como superadas. Proteger las partidas del usuario.
6. Actualizar los documentos de estado, auditoría, decisiones, integraciones y cambios que correspondan. Entregar evidencias y resultados conforme a §27–28. No avanzar de fase sin aprobación expresa. No publicar cambios ni distribuir ROM comerciales.

## Estado inicial

El paquete es exclusivamente documental. No contiene el repositorio base ni demuestra que compile. La primera tarea es Fase 0 (inicialización y auditoría); no implementar funcionalidades durante ella. El prompt de arranque está en `PROMPT_INICIALIZACION.md`. Si una restricción impide una comprobación, documentar el bloqueo y dejar el requisito sin validar.

## Mapa de lectura

Todos los archivos siguientes están en `docs/personal-edition/`. Los rangos completos y la comprobación de integridad están en `INDEX.md`.

- Título y §1: `OBJETIVO.md`.
- §2: `DEVELOPMENT_RULES.md`.
- §3: `REFERENCES.md`.
- §4: `REQUIREMENTS.md`.
- §5, §5.1–5.4: `STARTER_EGG.md`.
- §5.5: `GLOBAL_TEAM.md`.
- §6: `FOLLOWERS.md`.
- §7: `MOUNTS.md`.
- §8: `FIELD_MOVES.md`.
- §9: `DIFFICULTY.md`.
- §10: `WILD_ENCOUNTERS.md`.
- §11: `REMATCHES.md`.
- §12: `HOUSING.md`.
- §13: `RESIDENT_POKEMON.md`.
- §14: `GARDENING.md`.
- §15: `BANKING.md`.
- §16: `EV_TRAINING.md`.
- §17: `BREEDING.md`.
- §18, §18.1–18.2: `TIME_SYSTEM.md`.
- §18.3–18.4: `WEATHER_AND_SEASONS.md`.
- §19: `CUSTOMIZATION.md`.
- §20: `POKEDEX.md`.
- §21, §21.1: `REUSABLE_TMS.md`.
- §21.2: `REMOTE_PC.md`.
- §22: `POSTGAME.md`.
- §23: `TOURNAMENTS.md`.
- §24: `ARCEUS_EXCLUSION.md`.
- §25, §25.1: `TRANSLATION.md`.
- §25.2: `REGIONS.md`.
- §26: `DOCUMENTATION_RULES.md`.
- §27: `TEST_PLAN.md`.
- §28: `PHASE_DELIVERABLES.md`.

Para sistemas compartidos, revisar además equipo global, residentes, PC remoto, reloj, regiones, exclusión de Arceus y pruebas según corresponda. Para cambios de persistencia, revisar `SAVE_COMPATIBILITY.md`; para presupuesto de recursos, `MEMORY_BUDGET.md`. Estos documentos técnicos se completan con evidencia del repositorio, no con suposiciones.
