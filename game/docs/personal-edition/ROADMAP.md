# Roadmap optimizado — v3.3 (plan técnico)

## Estado vigente de subtareas — 2026-12-03

1.0 preparación documental/Git, 1.1 contrato de guardado propio, 1.2 equipo global y **1.3 inicio Hoenn/desbloqueo internacional: completadas con pruebas dirigidas**. 1.3 quedó marcada `adventura-1.3-stable`; detalle y límites en `PROJECT_STATUS.md` y `BUILD.md`. **1.4 conexión de Johto/Kanto no iniciada; requiere autorización individual.** Su trabajo incluye enlazar campañas conservando el equipo global, retirar introducciones familiares redundantes, gestionar iniciales regionales y validar salidas/regresos desde el hub. La suite general de combate, campañas completas y picos dinámicos permanecen pendientes en sus ámbitos. RF-01–37 y fases posteriores no cambian. Las filas inferiores WIP son planificación histórica.

## Estado vigente — 1.2 completada

1.0, 1.1 y 1.2 completadas. Build propio, C 4/4 y Lua 65/65 + 57/57 + 12/12 aprobados para el alcance de 1.2. Las introducciones originales conservan equipo/PC hasta la llegada; sus elecciones de inicial y continuidad narrativa se transfieren a **1.3 y 1.4**, sin anticipar implementación. Los 156 B de equipos regionales siguen ocupados. 1.3 y posteriores requieren autorización individual; Fase 0 mantiene sus pendientes propios.

## 1.2 — build y pruebas parciales (checkpoint histórico)

El entorno operativo pasó a Ubuntu nativo. Build 1.2 aprobado, C 4/4 y Lua 65/65. 1.2 sigue WIP por whiteout real, centros visitados y regresión de introducciones; 1.3 y 1.4 no autorizadas ni iniciadas. Los 156 B regionales no están liberados.


## 1.2 — implementación iniciada, sin aceptación

1.2 está autorizada y tiene un cambio mínimo WIP en rutas de viaje, pero no tiene build ni pruebas aprobadas. 1.3 y 1.4 no autorizadas. Las introducciones originales y su entrega de iniciales requieren evaluación en sus subtareas; aislar viajes con introducciones ya completadas.


# Estado vigente — cierre 1.1, 2026-12-03

**1.0 y 1.1 completadas.** El usuario aprobó el contrato de guardado propio v16/`AMND` con las pruebas documentadas y excluyó toda compatibilidad/migración de partidas originales de Pokémon World. Una fixture v14 auténtica no se probó y queda fuera de alcance; las menciones inferiores que la tratan como bloqueo son checkpoints históricos, no tareas activas. El plan de fases y RF-01–37 permanece. **1.2 no está autorizada**: esperar autorización individual antes de modificar equipos regionales o estructuras persistentes. Para 1.2, tomar la fixture propia v16 como base y probar integridad y evolución segura de partidas propias, sin reabrir formatos históricos.


Se mantienen las 11 fases 0–10 y su numeración para no perder trazabilidad. El usuario aprobó este roadmap **como estructura de trabajo**; cada subtarea de implementación requiere autorización individual. La traducción y exclusión de Arceus son transversales. Reutilizar código y evitar repetir auditorías completas.

| Fase | Objetivo | Entregable / dependencia |
|---|---|---|
| 0 | Cerrar validación de referencia | Build ya aprobado; pruebas interrumpidas/bloqueadas, campañas y guardado originales; actualizar matriz por diferencias v3.3 sin reiniciar auditoría. |
| 1 | Persistencia, equipo global y progresión regional | Subtareas 1.0–1.4, cada una con entrada y aceptación independientes según la tabla siguiente. |
| 2 | Tiempo común y clima simplificado | Reutilizar RTC/día-noche, política segura, distribución día/noche y combate. Sin estaciones. |
| 3 | Huevo inicial, iniciales y colección | Entrega única, 100 pasos, exclusión Arceus, acceso a iniciales. |
| 4 | EXP, dificultad, salvajes, MT y Buscapelea | Dificultad única 85–115 % del máximo; salvajes con media y fórmulas originales; revanchas de todos los derrotados, variantes existentes, pruebas estadísticas y regresiones. |
| 5 | Exploración y acompañantes | Habilidades de campo, bicicleta universal, desactivar vuelo libre/monturas, interacciones genéricas. |
| 6 | Isla, vivienda y banco básico | Banco antes de compras; operaciones seguras, dos compras, chalet, mapa parcela, PC/cama, chalet amueblado sin catálogo, banco online y base secreta. |
| 7 | Servicios domésticos | Sprites de equipo en parcela, jardín, editor IV/EV existente, intereses/ahorro, guarderías tradicionales. Sin almacenes adicionales. |
| 8 | Postgame y competiciones | Battle Net por equipos completos existentes y cuadro ligero de resultados NPC, torneos regionales de 8 y mundial de 32, premios bancarios y límites diarios. |
| 9 | Colección, PC remoto y apariencia | Conservar Pokédex existente, obtención en solitario, PC remoto en menú tras Liga Hoenn, seis apariencias; no ampliar interfaces innecesariamente. |
| 10 | Traducción integral, optimización, regresiones | Tres campañas completas, guardado, recursos GBA y postgame; evaluar paletas opcionales solo al final. |

Las dependencias entre banco/propiedad/torneos pueden requerir subdividir fases o validar primero servicios mínimos; no saltar autorizaciones. No implementar nuevas regiones, estaciones ni monturas. Registrar presupuesto incremental real. No fijar previsiones de tokens o tiempo sin mediciones.

## Subtareas de Fase 1 y autorizaciones

| Subtarea | Alcance y dependencia | Estado / salida verificable |
|---|---|---|
| 1.0 Preparación documental y Git | Separar v3.3, históricos y técnica viva; seguir documentos en `game/`; punto de restauración | **Autorizada en esta tarea**; sin código funcional. |
| 1.1 Contrato de guardado propio | Identificación, rechazo seguro, compatibilidad propia, invariantes, fixture y referencias a equipos regionales; entrada de 1.2–1.4 | **Solo planificación autorizada**. Implementación pendiente de aprobación; propuesta en `SAVE_COMPATIBILITY.md`. |
| 1.2 Equipo global persistente | Depende de contrato 1.1 y medición real; adaptar viaje/PC sin pérdida ni duplicación | No autorizada; pruebas de transición, reinicio, huevos, correo y PC lleno. |
| 1.3 Inicio Hoenn y desbloqueo internacional | Depende de 1.1–1.2; Liga Hoenn y ≥50 % capturado; familia original y Abedul | No autorizada; prueba de bordes del umbral y accesibilidad real. |
| 1.4 Conexión Johto/Kanto | Depende de 1.2–1.3; conservar campañas e iniciales, retirar introducciones redundantes | No autorizada; regresión por transición y campañas. |

Las fases 2–10 y RF-01–37 permanecen sin cambio de alcance. Las pruebas pendientes de Fase 0 conservan la clasificación inferior; `make check`, `Front anims work` y recorridos completos no se repiten en 1.0.

## Validaciones pendientes de Fase 0 y puerta de Fase 1

| Categoría | Validación | Motivo / estado |
|---|---|---|
| Imprescindible antes de editar guardado/viaje en Fase 1 | Criterios de integridad de partida propia, fixture nueva, inventario de referencias a equipos regionales y contrato de migración/rechazo | El margen de SaveBlock2 es 84 B y el viaje original deposita equipo; comprobar antes de cambiar persistencia. Es trabajo de entrada de Fase 1, no prueba ya superada. |
| Durante primeras fases | `make check` y suite de combate, incluido `Front anims work` 1/97; picos de heap/pila/VRAM durante escenas afectadas | Suite global interrumpida con código 15, aislada estancada; reevaluar con filtros cuando se toque combate/gráficos. No afirmar éxito. |
| Estabilización final e intervención humana | Recorridos completos de Kanto, Johto y Hoenn; combinaciones extremas de viaje/PC/correo | Solo tramos iniciales y escenarios dirigidos pasaron; es regresión integral, con seguimiento manual desde Fase 0. No cerrar validación. |
| Dependiente de fixture, no exigible para v3.3 | Migración original v14→v15 | Sin fixture representativa; O-02 la retira como requisito de Adventura Mundi. Conservar su estado heredado sin extrapolarlo a partidas propias. |

La auditoría técnica de referencia es suficiente para **planificar** Fase 1, pero las validaciones abiertas siguen registradas. Las implementaciones de 1.1–1.4 exigen autorización expresa; los cambios de persistencia requieren además el contrato y las pruebas de entrada indicadas.

## Secuencia técnica de Fase 1 (implementación aún no autorizada)

1. Congelar fixture de partida **propia nueva** y definir invariantes: equipo, cajas, identidad, progreso regional, dinero y recuperación tras corte. Revisar `include/global.h`, `include/load_save.h`, `src/save.c`, `src/load_save.c` y `src/regional_travel.c`. Aceptación: tabla de campos y tamaños, plan de compatibilidad/rechazo, sin guardar en estructura distinta sin medir.
2. Inventariar lecturas/escrituras de `RegionalTravelSave.teams[3]` y guiones de primera entrada; decidir reutilización mínima y medir espacio tras el cambio. Aceptación: ninguna referencia huérfana, sin pérdida/duplicación en pruebas con huevos, PC lleno, viaje y Continue.
3. Configurar origen único Hoenn y desbloqueo tras Liga más ≥50 % de especies regionales capturadas; confirmar denominador y accesibilidad. Revisar `src/regions.c`, `src/region_switch.c`, scripts de introducción y Pokédex. Aceptación: bloqueo/desbloqueo en los bordes 49/50 %, familia original y enlace de Abedul, sin introducciones redundantes.
4. Conectar rutas Johto/Kanto conservando sus campañas e iniciales y equipo íntegro; construir pruebas pequeñas por transición, reinicio y regreso. Aceptación: progresos regionales separados, mismo Pokémon/PP/objeto/estado, cero duplicados; tramos originales continúan.
5. Ejecutar build, validadores pertinentes, pruebas de guardado y regresión regional **tras cada cambio relevante**; registrar ROM/RAM/guardado reales y riesgos residuales. Sin introducir banco, clima ni combate en esta fase.

Decisiones pendientes que pueden bloquear comportamientos concretos: D-03/04/07/11/12, D-01, P-03/04/06/09 y V32-P01–P05 en `DECISIONS.md`. Para Fase 1, V32-P01 (denominador alcanzable) y la política de partidas propias son las inmediatas.

## Valoración relativa de la optimización (estimación, no medición)

Escala cualitativa: **alta** = desaparece un sistema completo o su persistencia; **media** = se conserva motor/interfaz y se adapta comportamiento; **baja** = el requisito sigue casi íntegro. La carga de guardado y campañas pesa más en riesgo que una pantalla aislada; sin horas ni cambios de código no existe porcentaje global defendible.

| Sistema | Reducción estimada respecto a v3.1 | Fundamento y riesgo restante |
|---|---|---|
| Monturas, estaciones, residentes autónomos, ropa modular, EV temporal, crianza doméstica, regiones futuras | Alta en código, sprites, estados y pruebas propios de esos sistemas | Se eliminan o sustituyen; aún se requiere bici, clima, parcela y seis apariencias. |
| Battle Net y torneos | Media-alta en generación y memoria temporal | Equipos completos y cuadros ligeros existentes; siguen faltando reglas diarias, premios y persistencia. |
| Pokédex, campo, EXP, MT, acompañante | Media | Se reutilizan interfaces/motores, pero cobertura funcional completa no está probada. |
| Campañas, equipo global, guardado, RTC, banco, escalado de combate | Baja o nula | Son cambios críticos y nuevas pruebas; la simplificación no elimina integridad ni regresiones. |
| Gráficos adicionales | Media-alta probable | Sin monturas/capas/catálogo; seis sprites completos e isla siguen sin coste medido. |

No se estiman bytes, líneas de código ni porcentaje total. Los riesgos eliminados corresponden a estados autónomos retirados; permanecen presión EWRAM/SaveBlock2, calendario, integridad de equipo, compatibilidad propia, campañas y suite de combate.

## Estado provisional 1.1

La implementación de 1.1 comenzó con autorización y quedó interrumpida por cuota. ABI 44/44 pasó; build y pruebas dirigidas pendientes. La subtarea **no está superada**. 1.2–1.4 no autorizadas ni iniciadas. Reanudar desde `PROJECT_STATUS.md`.

## Estado de 1.1 tras validación dirigida — 2026-12-02

La implementación v16/`AMND` y la confirmación de sobrescritura están construidas y cuentan con pruebas dirigidas; **1.1 sigue abierta** por la fixture auténtica v14 y las invariantes de objetos/correo/identidad aún no ejercitadas con datos no triviales, además del caso `test/save.c` dirigido. El siguiente paso sigue siendo cerrar y revisar 1.1; no se autoriza ni inicia 1.2. Las fases y los 37 RF no cambian. La anotación anterior de «build pendiente» es un checkpoint histórico.
