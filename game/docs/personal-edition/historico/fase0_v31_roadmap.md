# Roadmap — propuesta pendiente de aprobación

No altera el alcance de v3.1. Ajustado tras auditoría estática y validación automatizada parcial de la base `2c690f10`; sigue siendo propuesta sin aprobación. La Fase 0 tiene build, presupuestos estáticos, muestra dinámica de heap, smoke y casos dirigidos aprobados. Quedan recorridos completos de campañas por intervención humana, migración v14→v15 sin fixture y `make check` sin cierre global. Cada fase posterior exige autorización expresa. La localización se prepara desde el principio y la exclusión de Arceus se comprueba transversalmente.

| Fase | Objetivo | Dependencias principales |
|---|---|---|
| 0 | Completar inicialización, auditoría, build, validación base y presupuestos medidos | Auditoría técnica y pruebas automáticas dirigidas completadas hasta donde es viable; validación manual y suite global pendientes |
| 1 | Guardado/identidad, viajes con equipo íntegro, configuración y contratos regionales | Fase 0 cerrada y aprobada; compatibilidad P-02; pruebas de tres campañas |
| 2 | Reloj común y política de fallo; conservar día/noche, preparar estaciones/clima | Persistencia validada; P-03, D-09 y medidas gráficas |
| 3 | Huevo inicial, iniciales, exclusión de Arceus y pruebas de colección | Identidad/viaje; D-01/P-04; guardado |
| 4 | EXP/dificultad, entrenadores, salvajes, MT y Buscapelea | D-02/D-03; prueba estadística, campañas y movimientos legales |
| 5 | Acompañantes, habilidades de campo, monturas y eliminación de vuelo libre | Identidad, medallas/mapas, recursos gráficos y regresión de scripts |
| 6 | Vivienda piloto, PC, cama, decoración y coexistencia con base secreta | D-04; guardado, mapas, exclusividad de propiedad |
| 7 | Residentes, jardín, banco, EV y crianza en propiedad | Fases 2/6; D-05–D-08; invariantes de asignación y tiempo |
| 8 | Battle Net procedural, torneos regionales y mundial diarios | D-12; dificultad, reloj y exclusión de Arceus |
| 9 | Pokédex ampliada, PC remoto y ropa/pelo/accesorios | D-10/D-11; almacenamiento, gráficos y datos de regiones |
| 10 | Traducción integral, optimización y regresiones completas; preparación para regiones futuras | Licencias/texto, presupuesto medido y validación de sistemas previos |

La Fase 1 no comienza por estar redactada esta propuesta. No incorporar nuevas regiones hasta comprobar capacidad real de ROM y memoria. En cada fase: cambio pequeño, build, validadores, pruebas con guardados desechables, trazabilidad y autorización siguiente. `TEST_PLAN.md` y `PHASE_DELIVERABLES.md` permanecen literales; `PHASE0_MANUAL_TESTS.md` amplía instrucciones sin cambiar la especificación. Los entregables funcionales no aplicables a Fase 0 figuran en `AUDIT.md`.
