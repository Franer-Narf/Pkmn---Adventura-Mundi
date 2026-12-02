# Roadmap optimizado — v3.3 (plan técnico)

Se mantienen las 11 fases 0–10 y su numeración del roadmap auditado, para no perder trazabilidad. El orden interno es propuesta técnica, sujeto a dependencias reales; la aprobación de diseño no autoriza comenzar nuevas fases. La traducción y exclusión de Arceus son transversales. Reutilizar código y evitar repetir auditorías completas.

| Fase | Objetivo | Entregable / dependencia |
|---|---|---|
| 0 | Cerrar validación de referencia | Build ya aprobado; pruebas interrumpidas/bloqueadas, campañas y guardado originales; actualizar matriz por diferencias v3.3 sin reiniciar auditoría. |
| 1 | Persistencia, equipo global y progresión regional | Guardado seguro de partidas nuevas sin migración original; auditar espacio de equipos regionales; origen Hoenn, condiciones Liga+50 %, ferri, continuidad Johto/Kanto. Auditoría de scripts y pruebas incrementales. |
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
