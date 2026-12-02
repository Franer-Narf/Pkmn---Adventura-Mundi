# Índice y comprobación de integridad

`DESIGN_MASTER.md` es la copia íntegra, byte por byte, del original Pokémon World Personal Edition v3.1. Los siguientes archivos contienen exclusivamente extractos literales consecutivos. No se han corregido, resumido, renumerado ni eliminado reglas. Las secciones que continúan en otro archivo conservan sus encabezados originales.

| Apartado original | Líneas (inclusive) | Archivo |
|---|---:|---|
| Título y §1 | 1–12 | [OBJETIVO.md](OBJETIVO.md) |
| §2 | 13–35 | [DEVELOPMENT_RULES.md](DEVELOPMENT_RULES.md) |
| §3 | 36–71 | [REFERENCES.md](REFERENCES.md) |
| §4 | 72–111 | [REQUIREMENTS.md](REQUIREMENTS.md) |
| §5, §5.1–5.4 | 112–183 | [STARTER_EGG.md](STARTER_EGG.md) |
| §5.5 | 184–206 | [GLOBAL_TEAM.md](GLOBAL_TEAM.md) |
| §6 | 207–254 | [FOLLOWERS.md](FOLLOWERS.md) |
| §7 | 255–282 | [MOUNTS.md](MOUNTS.md) |
| §8 | 283–335 | [FIELD_MOVES.md](FIELD_MOVES.md) |
| §9 | 336–376 | [DIFFICULTY.md](DIFFICULTY.md) |
| §10 | 377–457 | [WILD_ENCOUNTERS.md](WILD_ENCOUNTERS.md) |
| §11 | 458–490 | [REMATCHES.md](REMATCHES.md) |
| §12 | 491–535 | [HOUSING.md](HOUSING.md) |
| §13 | 536–565 | [RESIDENT_POKEMON.md](RESIDENT_POKEMON.md) |
| §14 | 566–589 | [GARDENING.md](GARDENING.md) |
| §15 | 590–626 | [BANKING.md](BANKING.md) |
| §16 | 627–667 | [EV_TRAINING.md](EV_TRAINING.md) |
| §17 | 668–692 | [BREEDING.md](BREEDING.md) |
| §18, §18.1–18.2 | 693–728 | [TIME_SYSTEM.md](TIME_SYSTEM.md) |
| §18.3–18.4 | 729–772 | [WEATHER_AND_SEASONS.md](WEATHER_AND_SEASONS.md) |
| §19 | 773–795 | [CUSTOMIZATION.md](CUSTOMIZATION.md) |
| §20 | 796–825 | [POKEDEX.md](POKEDEX.md) |
| §21, §21.1 | 826–837 | [REUSABLE_TMS.md](REUSABLE_TMS.md) |
| §21.2 | 838–857 | [REMOTE_PC.md](REMOTE_PC.md) |
| §22 | 858–880 | [POSTGAME.md](POSTGAME.md) |
| §23 | 881–914 | [TOURNAMENTS.md](TOURNAMENTS.md) |
| §24 | 915–941 | [ARCEUS_EXCLUSION.md](ARCEUS_EXCLUSION.md) |
| §25, §25.1 | 942–955 | [TRANSLATION.md](TRANSLATION.md) |
| §25.2 | 956–979 | [REGIONS.md](REGIONS.md) |
| §26 | 980–1019 | [DOCUMENTATION_RULES.md](DOCUMENTATION_RULES.md) |
| §27 | 1020–1072 | [TEST_PLAN.md](TEST_PLAN.md) |
| §28 | 1073–1088 | [PHASE_DELIVERABLES.md](PHASE_DELIVERABLES.md) |

## Verificación realizada al generar este paquete

- Tamaño del original: 35,535 bytes.
- Líneas: 1088 (incluidas las líneas vacías).
- Apartados principales: 28.
- Requisitos funcionales enumerados: 37.
- Bloques literales: 32.
- SHA-256 del original: `63318ebcd7f46c499f540f8e336e8fc1c929e6c89807f76316a69034ceeb4cee`.
- Concatenación de los bloques en el orden de esta tabla: idéntica al original byte por byte (comprobada).

El script `../../tools/verify_spec.py` permite repetir la comprobación.

## Documentos auxiliares añadidos

- `AGENTS.md` en la raíz: instrucciones operativas y reglas de consulta.
- `ROADMAP.md`: propuesta de orden, no aprobada.
- `DECISIONS.md`: índice de decisiones expresamente pendientes y propuestas adicionales separadas.
- `AUDIT.md`, `INTEGRATIONS.md`, `ARCHITECTURE.md`, `BUILD.md`, `MEMORY_BUDGET.md`, `SAVE_COMPATIBILITY.md`, `CHANGELOG.md`, `PROJECT_STATUS.md`: documentos auxiliares actualizados con la evidencia estática y los bloqueos de Fase 0.
- `PHASE0_MANUAL_TESTS.md`: plan complementario pendiente de ejecución; no modifica el §27.
- `PROMPT_INICIALIZACION.md` y `LEEME_INICIALIZACION.md` en la raíz: instrucciones de uso.

## Único cambio organizativo

El §26 original indicaba que AGENTS.md era el documento maestro. Conforme a la reorganización solicitada, la especificación maestra pasa a DESIGN_MASTER.md y AGENTS.md pasa a coordinar su consulta. El texto original de §26 permanece intacto en DOCUMENTATION_RULES.md y DESIGN_MASTER.md. Esta excepción solo afecta a la ubicación y función documental, nunca al diseño ni a las restricciones del juego.
