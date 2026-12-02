# Pokémon Adventura Mundi — paquete v3.2 optimizado

Este ZIP es una **actualización documental**, no un proyecto nuevo ni una ROM. Mantiene íntegro v3.1 y preserva la fotografía documental de la auditoría aportada; incorpora las decisiones aprobadas y el premio mundial definitivo de 20.000.000 ₽.

## Cómo utilizarlo sin perder el trabajo de Codex

1. Extrae el ZIP en una carpeta separada del proyecto actual (por ejemplo `Pkmn - Adventura Mundi_v32_actualizacion`). No descomprimas encima de game/.
2. Abre en Codex el proyecto existente `Pkmn - Adventura Mundi` y facilita la ruta a la carpeta extraída. Copia el contenido de `PROMPT_ACTUALIZACION_V3.2.md` y pégalo en Codex indicando esa ruta.
3. Codex integra los documentos activos en `docs/personal-edition/v3.2/`, actualiza los AGENTS.md operativos y conserva evidencias de la Fase 0. El archivo `AGENTS_V3.2.md` es una plantilla de sustitución controlada, no se activa automáticamente hasta integrarse como AGENTS.md.
4. Continúa la Fase 0 con el estado real y comandos existentes; no volver a clonar ni reconstruir todo. Sol Medium es una opción razonable para documentación/ejecución rutinaria; reservar High para bloqueos complejos. No iniciar Fase 1 sin revisión y autorización.

## Qué contiene

- `docs/personal-edition/v3.2/`: maestro consolidado de 28 apartados, 32 bloques, requisitos RF-01–37, índice, decisiones, trazabilidad, roadmap y continuación de Fase 0.
- `historico/v3.1/`: original y 32 bloques exactos byte por byte; AGENTS anterior e índice histórico.
- `historico/fase0/`: once documentos de la auditoría tal como estaban en el paquete aportado (no son documentos vivos ni resultados nuevos). No incluye logs, ejecutables, código, ROM, ELF, mapa ni partidas; conservar los locales.
- `AGENTS_V3.2.md`, `PROMPT_ACTUALIZACION_V3.2.md`, verificador y manifiesto.

## Qué no se ha hecho

No se ha cambiado el código ni ejecutado el motor. No se ha comprobado ninguna funcionalidad nueva, ni cerrado Fase 0. El roadmap es una planificación técnica; no una orden de comenzar fases. No se han inventado parámetros pendientes. El maestro histórico y la auditoría contienen requisitos antiguos deliberadamente; solo la carpeta v3.2 es normativa.

Comprueba integridad con `python tools/verify_v32.py` desde la carpeta extraída. Si actualizas los documentos después, los hashes originales ya no representarán las nuevas revisiones: registra cambios autorizados y regenera el manifiesto con trazabilidad.
