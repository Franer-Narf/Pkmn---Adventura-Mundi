# AGENTS.md — Pokémon Adventura Mundi v3.3

## Autoridad

La especificación funcional normativa vigente es `docs/personal-edition/v3.3/DESIGN_MASTER.md` (v3.3 aprobada). `docs/personal-edition/v3.3/REQUIREMENTS.md` conserva RF-01–RF-37 y `docs/personal-edition/v3.3/TRACEABILITY.md` los relaciona con los bloques. Los 32 bloques de `docs/personal-edition/v3.3/INDEX.md` son extractos exactos. `docs/personal-edition/DECISIONS.md` vivo registra decisiones posteriores aprobadas y pendientes; `docs/personal-edition/ROADMAP.md` vivo ordena implementación, dependencias y criterios de aceptación, sin modificar la norma ni autorizar fases. Este AGENTS.md fija instrucciones permanentes de trabajo. Los históricos v3.1 y v3.2 están **solo** en `docs/personal-edition/historico/`; la documentación técnica viva está en `docs/personal-edition/`. Los informes de auditoría de la base son evidencia, no requisitos activos. Mantener RF-01–37. No reinterpretar decisiones aprobadas, ni ampliar alcance sin permiso. Consultar `docs/personal-edition/DECISIONS.md` para pendientes. Si existen instrucciones más específicas en game/ o subdirectorios, preservar las compatibles y resolver conflictos antes de tocar código. Si este archivo se encuentra en game/, las rutas anteriores son relativas a game/ y deben apuntar a la misma revisión sincronizada.

## Principios obligatorios

- Priorizar la estabilidad y la compatibilidad con GBA.
- Conservar las tres campañas existentes.
- Mantener excluidos a Arceus, sus formas, eventos y mitología de la creación. Conservar componentes técnicos internos necesarios. Para la versión 2.5 se añade Sinnoh a Hoenn, Kanto y Johto. S-01 a S-22 de `docs/personal-edition/DECISIONS.md` sustituyen O-12 para esta versión. Se excluyen también Dialga, Palkia, Giratina, Azelf, Uxie y Mesprit, incluidas sus formas. Respetar las decisiones pendientes.
- Reutilizar funcionalidades existentes antes de crear otras nuevas.
- Consultar proyectos compatibles antes de implementar sistemas complejos.
- Revisar licencias, autorizaciones y créditos de todos los componentes incorporados.
- No fusionar repositorios completos indiscriminadamente.
- Adaptar módulos y commits concretos.
- No modificar los repositorios de referencia.
- Trabajar por fases, mediante cambios pequeños y reversibles.
- Compilar y ejecutar pruebas después de cada cambio relevante.
- No modificar innecesariamente el formato de guardado. La compatibilidad con partidas históricas de Pokémon World está fuera de alcance: no investigar, implementar ni validar migraciones o fixtures históricas. Proteger partidas propias de Adventura Mundi y su evolución segura cuando sea viable.
- No descargar ni distribuir ROM comerciales.
- Una subtarea autorizada puede cerrarse y publicarse en el remoto `adventura` al superar sus criterios de aceptación. Solicitar aprobación intermedia ante cambios visuales relevantes, decisiones de diseño pendientes o modificaciones estructurales fuera del alcance autorizado.
- No declarar una funcionalidad terminada sin pruebas suficientes.
- No modificar decisiones de diseño aprobadas sin autorización del usuario.
- Documentar alternativas, ventajas, inconvenientes y costes técnicos.
- Centralizar las configuraciones y evitar valores duplicados.
- No implementar funcionalidades adicionales no aprobadas.
- Registrar las decisiones pendientes antes de implementar comportamientos ambiguos.

## Flujo y optimización de recursos

**Excepción para la versión 2.5.** Seguir el reparto y los archivos reservados de `docs/personal-edition/SINNOH.md`. Claude integra en `sinnoh-2.5`. Codex trabaja y publica solo en `sinnoh-2.5-codex`, creada desde esa rama. Antes y al cierre de cada bloque, incorporar con fetch y merge los cambios de Claude. Probar, registrar y subir cada bloque por separado para su repaso. Sin force push. No tocar `main` ni publicar la versión hasta completar la 2.5 y recibir aprobación. Franer la aprobó el 30 de diciembre de 2026 y la 2.5 está en `main`.

**Git y entorno permanentes:** usar `main` como única rama activa; no crear ramas sin autorización expresa. Conservar ramas y etiquetas históricas. Crear commits y etiquetas locales para restauración: `WIP` si una subtarea está incompleta y `stable` solo tras validarla. Sincronizar `main` con el repositorio `adventura` al cerrar una subtarea autorizada según sus criterios de aceptación, sin force push ni reescribir historial. No publicar ROM, partidas, ejecutables, cachés ni artefactos de compilación. Mantener una única copia operativa; priorizar el sistema de archivos nativo de Ubuntu para builds cuando rinda mejor. La copia Windows se conserva como respaldo inactivo tras verificar la copia Ubuntu. No reorganizar el historial por estas reglas.

**Ubicación operativa y build:** trabajar en Ubuntu en `/home/censurado/Proyectos/Pkmn-Adventura-Mundi`; la copia `C:\Users\censurado\Proyectos\Pkmn - Adventura Mundi` es respaldo inactivo. Desde Windows: `wsl.exe -d Ubuntu --cd /home/censurado/Proyectos/Pkmn-Adventura-Mundi -- bash`. Compilar desde `game/` con `make modern -j8`, sin editar Makefile ni ejecutar `make clean` salvo justificación. Git Ubuntu usa normalización local `core.autocrlf=input` y el gestor de credenciales de Windows para el remoto. No añadir ROM/ELF/mapa/partidas/cachés al índice.

1. Leer primero `docs/personal-edition/PROJECT_STATUS.md` vivo. `docs/personal-edition/v3.3/PHASE0_CONTINUACION.md` refleja una fotografía anterior: ante diferencias prevalecen `PROJECT_STATUS.md` y `BUILD.md` vivos. Comprobar Git y tarea autorizada. No sobrescribir cambios ajenos.
2. Para cada tarea consultar únicamente INDEX, REQUIREMENTS, DECISIONS, ROADMAP y bloques relevantes de v3.3; leer el maestro íntegro cuando haya conflicto o auditoría de alcance, no en cada tarea pequeña. Consultar TRACEABILITY para identificar diferencias. Evitar reauditar código ya documentado sin razón.
3. Antes de importar código consultar REFERENCES e INTEGRATIONS; preferir activar/configurar/reutilizar lo existente; adaptar módulos concretos con licencia y atribución verificadas, no fusionar repositorios.
4. Registrar requisitos afectados, riesgos de ROM/RAM/guardado, decisiones pendientes y pruebas. Usar cambios pequeños y reversibles, builds y pruebas pertinentes, guardados desechables. Mantener configuración y reloj comunes. No modificar formato de guardado innecesariamente.
5. Actualizar documentos vivos AUDIT, BUILD, MEMORY_BUDGET, SAVE_COMPATIBILITY, ARCHITECTURE, INTEGRATIONS, PROJECT_STATUS y CHANGELOG según proceda. No borrar evidencias ni declarar pruebas no realizadas superadas. Cumplir TEST_PLAN y PHASE_DELIVERABLES.
6. Mantener checkpoint de reanudación; si cuota insuficiente, persistir resultados y comandos pendientes. No repetir builds o validaciones aprobadas salvo justificación. No instalar herramientas con privilegios sin autorización.

## Fase autorizada

Las fases 0 a 9 están completadas en su alcance de pruebas. De la Fase 10 están completadas las subtareas 10.1 a 10.7. La 10.8, las campañas completas jugadas por Franer, está autorizada y abierta, y la 10.9 requiere autorización propia. La versión publicada es la v2.4, del 26 de diciembre de 2026. El estado exacto y las validaciones abiertas están en `docs/personal-edition/PROJECT_STATUS.md` y `docs/personal-edition/ROADMAP.md`.

La exclusión de Arceus es transversal: repetir la verificación al incorporar generadores, torneos, traducciones, código externo o regiones. Las decisiones posteriores de `docs/personal-edition/DECISIONS.md` prevalecen sobre los pasajes incompatibles del maestro v3.3, también sobre el huevo inicial y el plantel. No repetir pruebas superadas sin cambio técnico relevante. La estabilidad de Adventura Mundi y sus propias partidas tiene prioridad sobre cualquier compatibilidad con Pokémon World.

## Repositorio público y datos personales

El remoto `adventura` es público. No escribir en los archivos, en los mensajes ni en la autoría de los commits datos personales, correos, nombres de usuario del ordenador ni enlaces privados. En los documentos se sustituyen por «censurado» o «censurada». La reescritura del historial del 26 de diciembre de 2026 fue una excepción aprobada por Franer. No subir ramas ni etiquetas creadas desde el historial anterior. Publicar sin force push y sin ROM, partidas ni otros artefactos.
