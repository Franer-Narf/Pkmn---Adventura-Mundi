# Actualizar Pokémon Adventura Mundi a v3.2 y continuar Fase 0

El usuario aprueba la especificación v3.2 optimizada incluida en este paquete. El premio del campeonato mundial es **20.000.000 ₽**; el de cada torneo regional es **10.000.000 ₽**. La aprobación no autoriza Fase 1 ni implementación funcional.

## 1. Integración exclusivamente documental

- Localiza el proyecto existente (raíz documental y clon `game/`), confirma estado de Git, commit base y archivos actuales. No clonar de nuevo, no cambiar rama ni sobrescribir modificaciones ajenas.
- Lee `LEEME_ACTUALIZACION.md`, `AGENTS_V3.2.md` y `docs/personal-edition/v3.2/INDEX.md`, `DECISIONS.md`, `TRACEABILITY.md`, `PHASE0_CONTINUACION.md` y bloques pertinentes. Verifica el paquete con `python tools/verify_v32.py` antes de integrar.
- Conserva intactos la especificación v3.1, los logs, ROM/ELF/mapa locales, documentos de auditoría y demás evidencias. No copies el histórico sobre documentos vivos. Crea `docs/personal-edition/v3.2/` en la raíz y sincroniza la misma revisión dentro de game/ si su ámbito la necesita. Si hay una v3.2 local distinta, compara y registra conflictos; no sobrescribas.
- Sustituye/integra el AGENTS.md operativo en raíz y en game/ con la autoridad v3.2 de AGENTS_V3.2.md, preservando reglas compatibles y las instrucciones específicas del repo. Asegúrate de que no queden AGENTS activos que impongan v3.1; deja los documentos antiguos como histórico claramente identificado (no borrar). El `.gitignore` original oculta AGENTS.md y docs/* en game/: no modificarlo ni forzar Git sin permiso; conservar copia externa y comprobar carga efectiva.
- Actualiza los documentos vivos de auditoría, decisiones, arquitectura, roadmap, estado, plan de pruebas y changelog mediante addenda/diferencias, sin perder evidencias. Mantén identificadores RF-01–37, D-01–12 y P-01–11. Usa `TRACEABILITY.md` para revisar solo cambios relevantes. Ninguna decisión pendiente se resuelve por suposición.

## 2. Reanudar Fase 0

Consulta PROJECT_STATUS.md y BUILD.md locales más recientes; prevalecen las evidencias nuevas sobre la fotografía histórica del paquete. No repetir build original, validadores host 44/44, ABI 43/43, paletas 4/4 ni auditoría estática ya completada salvo razón demostrable. Comprueba CMake, reanuda smoke desde artefactos existentes, diagnostica make check interrumpido con filtro y ejecuta las pruebas aplicables de campañas y guardado originales con copias desechables. Usa comandos ya documentados. No inventes resultados ni exijas al motor original funcionalidades todavía no implementadas. Si falta CMake o acceso administrativo, documenta bloqueo y deja instrucciones para el usuario. Completa mediciones dinámicas si resulta posible.

## 3. Entrega y límite

Informa de la integración (archivos modificados, hashes, reglas activas), resultados reales, pruebas pendientes, riesgos y punto de reanudación. Conserva todo el trabajo en disco antes de agotar cuota. No comenzar Fase 1, cambiar código funcional, publicar ni modificar el repositorio base. Espera autorización expresa antes de implementar. Si la Fase 0 no puede cerrarse, informa del bloqueo sin declararla superada.
