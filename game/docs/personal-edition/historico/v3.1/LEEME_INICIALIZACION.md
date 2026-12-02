# Pokémon Adventura Mundi — paquete de inicialización

Nombre provisional. Este ZIP contiene documentación, no el código del motor ni una ROM. El documento original Pokémon World Personal Edition v3.1 se conserva byte por byte en `docs/personal-edition/DESIGN_MASTER.md`.

## Cómo utilizarlo

1. Descomprime el ZIP. Si ya tienes un repositorio de trabajo de Pokémon World, copia el contenido de la carpeta del paquete a la raíz del repositorio, revisando antes cualquier archivo con el mismo nombre (especialmente AGENTS.md). No sobrescribas instrucciones ni cambios existentes. Si aún no tienes repositorio, abre la carpeta descomprimida en un espacio de trabajo de Codex: el prompt le indica cómo preparar el repositorio de forma segura, conservando los documentos.
2. Abre esa carpeta en Codex. Debe poder leer los archivos locales y, para clonar o compilar, disponer de acceso y herramientas adecuadas. No necesita que pegues los 32 bloques uno por uno.
3. Abre `PROMPT_INICIALIZACION.md`, copia todo su contenido y pégalo como primera tarea de Codex. Si la sesión usa un entorno remoto, asegúrate de que los archivos del paquete estén realmente disponibles en ese entorno.
4. Revisa los resultados de la Fase 0. No autorices la siguiente fase hasta que hayas revisado las evidencias y decisiones pendientes.

## Qué contiene

- `AGENTS.md`: instrucciones operativas permanentes.
- `PROMPT_INICIALIZACION.md`: única tarea inicial lista para copiar y pegar.
- `docs/personal-edition/DESIGN_MASTER.md`: original íntegro.
- `docs/personal-edition/INDEX.md`: mapa de los 28 apartados, 32 bloques literales y verificación.
- `docs/personal-edition/`: especificaciones temáticas, matriz de 37 requisitos, roadmap propuesto, decisiones pendientes y plantillas de auditoría.
- `tools/verify_spec.py`: verificador de integridad, sin dependencias externas.

## Verificación opcional

Desde la carpeta del paquete, ejecuta `python3 tools/verify_spec.py` (o `python tools/verify_spec.py`). El comprobador compara el SHA-256 original y reconstruye el documento a partir de los bloques en orden. No modifica ningún archivo.

## Cambios exclusivamente organizativos

El §26 original designaba AGENTS.md como documento maestro. En esta distribución, DESIGN_MASTER.md conserva ese papel y AGENTS.md se utiliza como guía operativa. El texto original permanece intacto. Los documentos añadidos, el nombre del proyecto y el orden del roadmap no modifican ninguna decisión de diseño. Las plantillas están sin auditar y deberán completarse con resultados de Codex. No se ha clonado, compilado ni probado el motor.
