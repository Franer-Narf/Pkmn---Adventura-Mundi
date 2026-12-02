# AGENTS.md — Pokémon Adventura Mundi v3.2

## Autoridad

La especificación vigente es `docs/personal-edition/v3.2/DESIGN_MASTER.md` (v3.2 aprobada). Los 32 bloques de `INDEX.md` son extractos exactos. El histórico v3.1 y los informes de auditoría de la base son evidencia, no requisitos activos. Mantener RF-01–37. No reinterpretar decisiones aprobadas, ni ampliar alcance sin permiso. Consultar `DECISIONS.md` para pendientes. Si existen instrucciones más específicas en game/ o subdirectorios, preservar las compatibles y resolver conflictos antes de tocar código. Si este archivo se encuentra en game/, las rutas anteriores son relativas a game/ y deben apuntar a la misma revisión sincronizada.

## Principios obligatorios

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

## Flujo y optimización de recursos

1. Leer primero `docs/personal-edition/PROJECT_STATUS.md` vivo y `docs/personal-edition/v3.2/PHASE0_CONTINUACION.md` mientras siga Fase 0. Comprobar Git y tarea autorizada. No sobrescribir cambios ajenos.
2. Para cada tarea consultar únicamente INDEX, REQUIREMENTS, DECISIONS, ROADMAP y bloques relevantes de v3.2; leer el maestro íntegro cuando haya conflicto o auditoría de alcance, no en cada tarea pequeña. Consultar TRACEABILITY para identificar diferencias. Evitar reauditar código ya documentado sin razón.
3. Antes de importar código consultar REFERENCES e INTEGRATIONS; preferir activar/configurar/reutilizar lo existente; adaptar módulos concretos con licencia y atribución verificadas, no fusionar repositorios.
4. Registrar requisitos afectados, riesgos de ROM/RAM/guardado, decisiones pendientes y pruebas. Usar cambios pequeños y reversibles, builds y pruebas pertinentes, guardados desechables. Mantener configuración y reloj comunes. No modificar formato de guardado innecesariamente.
5. Actualizar documentos vivos AUDIT, BUILD, MEMORY_BUDGET, SAVE_COMPATIBILITY, ARCHITECTURE, INTEGRATIONS, PROJECT_STATUS y CHANGELOG según proceda. No borrar evidencias ni declarar pruebas no realizadas superadas. Cumplir TEST_PLAN y PHASE_DELIVERABLES.
6. Mantener checkpoint de reanudación; si cuota insuficiente, persistir resultados y comandos pendientes. No repetir builds o validaciones aprobadas salvo justificación. No instalar herramientas con privilegios sin autorización.

## Fase autorizada

Fase 0 sigue abierta según último informe. La v3.2 autoriza el diseño y su actualización documental, no la implementación ni el inicio de Fase 1. Completar pruebas originales pendientes desde BUILD.md; registrar diferencias de funcionalidades futuras como no aplicables a la base. No publicar, no clonar de nuevo, no cambiar código funcional durante Fase 0. Confirmar autorización expresa para cada fase posterior.
