# Prompt para Codex — Fase 0 de Pokémon Adventura Mundi

Inicializa el proyecto personalizado de Pokémon World para Game Boy Advance, utilizando el repositorio https://github.com/evilchinesefood/PKMN-World y el paquete documental presente en este espacio de trabajo.

Lee `AGENTS.md` y la especificación maestra `docs/personal-edition/DESIGN_MASTER.md` íntegramente (por tramos si es necesario). Consulta `INDEX.md` y comprueba la integridad con `python3 tools/verify_spec.py` (o `python tools/verify_spec.py`, según el entorno). La v3.1 es la fuente de verdad del diseño. No modifiques sus requisitos ni resuelvas decisiones pendientes sin autorización. El roadmap es una propuesta. El nombre del juego es provisional.

**Ejecuta exclusivamente la Fase 0: inicialización, auditoría técnica y planificación. No implementes funcionalidades nuevas.**

## 1. Preparación del repositorio

- Inspecciona el directorio, Git y los cambios existentes. Localiza el repositorio base; si todavía no está disponible, clónalo en una ubicación segura sin sobrescribir archivos ni inicializar repositorios anidados innecesarios. Si el paquete está fuera del repositorio, integra sus documentos sin perder cambios preexistentes ni sobrescribir instrucciones originales compatibles. Comprueba el ámbito de AGENTS.md y documenta cualquier conflicto.
- Identifica rama, versión y hash exacto del commit base. Conserva el historial original y crea una rama de desarrollo independiente si el estado de Git lo permite. Si existe una rama adecuada, consérvala.
- No modifiques ni publiques cambios en repositorios remotos. No actualices automáticamente las dependencias del motor. No descargues ni distribuyas ROM comerciales.

## 2. Compilación de referencia

Consulta la documentación del repositorio, identifica herramientas y versiones, y compila el código original sin cambios funcionales. Ejecuta las pruebas y validadores existentes. Registra comandos, salidas, errores y advertencias heredados. Si la compilación es posible, registra el hash de la ROM, commit y herramientas. Analiza ELF y mapa del enlazador, ocupación real de ROM, EWRAM e IWRAM y capacidad/ocupación de guardado, distinguiendo lo medido de lo estimado. No modifiques automáticamente los fallos heredados. Si el entorno o los permisos impiden compilar o probar, documenta el bloqueo y no declares validación superada.

## 3. Auditoría funcional y técnica

Analiza los 37 requisitos y sus subrequisitos y todas las restricciones transversales. Completa AUDIT.md con clasificación, código relevante, funciones, estructuras, dependencias, riesgos y evidencia de pruebas. Usa identificadores estables RF-01 a RF-37 y añade subidentificadores para los detalles de cada sistema. Distingue código existente de funcionalidad probada. Audita las tres campañas, guardado, memoria, RTC, recursos gráficos, exclusión de Arceus, reglas regionales y posibles regresiones. No inventes resultados ni asumas que una funcionalidad existente satisface el requisito.

## 4. Referencias externas

Consulta REFERENCES.md y sigue el orden obligatorio de reutilización. Investiga versiones, commits, licencias, permisos, créditos, recursos gráficos, dependencias, compatibilidad e impacto en memoria. Completa INTEGRATIONS.md. No importes componentes durante esta fase. Si no puedes acceder a una referencia, indícalo expresamente.

## 5. Documentación y planificación

Preserva íntegros DESIGN_MASTER.md y los 32 extractos. No cambies las reglas de diseño ni los parámetros aprobados. Completa o actualiza AUDIT.md, BUILD.md, MEMORY_BUDGET.md, SAVE_COMPATIBILITY.md, INTEGRATIONS.md, ARCHITECTURE.md, DECISIONS.md, PROJECT_STATUS.md, CHANGELOG.md y la propuesta ROADMAP.md, con evidencia y estados verificables. Mantén REQUIREMENTS.md y TEST_PLAN.md literales; añade casos detallados o matrices complementarias en archivos nuevos si procede. Distingue requisitos, propuestas técnicas y decisiones del usuario. Prioriza estabilidad, persistencia e integridad, sistemas compartidos, reutilización, desarrollo incremental y validación continua; adapta el roadmap a las dependencias reales sin autorizar fases posteriores. No introduzcas abstracciones innecesarias.

## 6. Entregables y cierre

Entrega identificación del commit base, estado de Git y rama, resultados reales de compilación y pruebas, inventario de funcionalidades, matriz de requisitos y subrequisitos, auditoría, presupuesto de memoria, análisis de guardado, referencias e integraciones evaluadas, propuesta de arquitectura y roadmap, registro de decisiones, archivos creados o modificados, riesgos y bloqueos, e instrucciones de prueba manual. Si generaste una ROM experimental propia, identifícala mediante versión y commit. Los entregables funcionales de §28 no aplicables a esta fase deben marcarse como tales, con justificación.

Detente al completar Fase 0 o cuando un bloqueo impida avanzar. Si es posible, completa las tareas independientes antes de cerrar. No inicies Fase 1 ni implementes funcionalidades del juego. Presenta un resumen de lo realizado, las pruebas que no pudieron ejecutarse, las decisiones que requieren aprobación y el trabajo restante. Espera autorización expresa antes de pasar de fase.
