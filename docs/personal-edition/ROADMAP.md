## Versión 2.5 · Sinnoh

Partida en `ecb5a409`. [Plan, dependencias, pruebas y estado](SINNOH.md). RF-19 se amplía a cuatro regiones y RF-02 cubre las siete familias de S-02. La versión se entrega completa tras la aprobación final.

- Ola 1 de Codex, CX-1 a CX-8, en orden. Documentación, exclusiones, propuestas de encuentros, Pokédex y sustituciones, Isla Privada, glosario y permisos.
- Claude prepara el guion, los identificadores, el guardado, el importador y la zona de prueba. La ola 2 requiere CL-3 y CL-4 terminados. La ola 3 depende de CL-5.
- Cada bloque se prueba y se publica en `sinnoh-2.5-codex` para que Claude lo revise e integre en `sinnoh-2.5`. Las decisiones abiertas y los permisos pendientes quedan fuera de la ejecución hasta su resolución.

## 10.1 — Preparación de la localización

Completadas la 10.1 ([informe](PHASE10_1.md)), la 10.2 ([informe](PHASE10_2.md)), la 10.3 ([informe](PHASE10_3.md)), la 10.4 ([informe](PHASE10_4.md)), la 10.5 ([informe](PHASE10_5.md)), la 10.6 ([informe](PHASE10_6.md)) y la 10.7 ([informe](PHASE10_7.md)). La 10.8 está autorizada y abierta ([informe](PHASE10_8.md)). Las demás subtareas requieren autorización propia.

| Subtarea | Contenido |
|---|---|
| 10.1 | Preparación: inventario, glosario, comprobador y análisis del idioma interno |
| 10.2 | Sistema y combate: menús, combate, movimientos, objetos, habilidades, naturalezas, Pokédex y gráficos con texto |
| 10.3 | Hoenn, textos comunes y funciones propias de Adventura Mundi |
| 10.4 | Kanto e Islas Sete |
| 10.5 | Johto |
| 10.6 | Revisión del idioma, con el control de Arceus |
| 10.7 | Estabilización técnica: cambio de nombre a Adventura Mundi, 125 recorridos de mGBA que fallan en las dos ROM, suites generales y heredadas, recorrido automático de Kanto posterior a la Liga, 11 fallos de host, 8 diálogos en español en el puerto de Ciudad Calagua de la ROM inglesa, 2 avisos `CROSS-REGION-STATE` y máximos de ROM, RAM, VRAM y guardado |
| 10.8 | Campañas completas, jugadas por Franer |
| 10.9 | Cierre: RF-02, RF-03, RF-04 y RF-19 |

### Cambio de nombre en 10.7

Franer pide que el juego deje de llamarse Pokémon World y pase a llamarse Adventura Mundi, en las ROM y en el repositorio. Se hace en 10.7 para probarlo junto con el resto de la estabilización y jugar las campañas de 10.8 con el nombre definitivo.

- **En las dos ROM:** logotipo de la portada, cabecera del menú principal, avisos de partida incompatible y título interno de la ROM. El logotipo se enseña a Franer antes de cerrarlo.
- **Archivos:** `pokemonworld.gba` y `pokemonworld-es.gba` pasan a ser `adventuramundi.gba` y `adventuramundi-es.gba`, con las herramientas y pruebas que los nombran. El formato de guardado no cambia, pero el emulador busca la partida por el nombre de la ROM y habrá que renombrar el `.sav` una vez.
- **Repositorio:** README, instalación, características, imágenes y documentación vigente.
- **Se conserva «Pokémon World»** en los créditos y enlaces al proyecto original, en los informes de fases cerradas y en los registros. Tránsito Mundial y el Campeonato Mundial no cambian, porque no son el nombre del juego.

## 9.2 — Vías de obtención en solitario

Se cierran las 25 carencias obligatorias de 9.1 y se añade el encuentro opcional de Jirachi. Se mantiene la interfaz y el corte internacional. Los casos de formas y megas que exceden el alcance nacional quedan inventariados. [Informe](PHASE9_2.md)

## 9.1 — Auditoría de plantel completada

9.1 identifica las rutas de colección y 25 carencias obligatorias. Se conserva el corte internacional de 107/214 y se registran las diferencias de hábitat y evolución de la interfaz. Las carencias del censo se resuelven en 9.2. [Censo y evidencias](PHASE9_1.md)

La subtarea 9.3, PC remoto, se elimina por decisión expresa. Su número se conserva como referencia histórica. RF-34 queda retirado, O-11 sustituida y D-11 cerrada. La numeración de las demás subtareas se conserva. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto)

## 8.5 — Cierre dirigido de la Fase 8

Las subtareas 8.1 a 8.5 acreditan Battle Net ilimitado, las tres copas regionales, el Mundial y su convivencia con el Domo, el banco, los viajes y el guardado. La Fase 9 requiere autorización propia. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — Integración mundial

El mostrador del Domo ofrece el campeonato mundial de 32 participantes con el motor común. La regresión y el cierre de fase requieren autorización propia. [Informe](PHASE8_4.md)

## 8.3 — integración regional

Las tres copas de ocho participantes usan la infraestructura de 8.2, combates individuales y el premio regional de 10.000.000 ₽. La integración mundial se acredita posteriormente en 8.4. [Informe](PHASE8_3.md)

## 8.2 — motor eliminatorio común

8.2 acredita el cuadro de ocho plazas para Hoenn, Johto y Kanto y de 32 para el mundial, con intentos diarios, reanudación, resultados NPC y premios bancarios. Los mostradores, catálogos, mapas y combates definitivos requieren su integración posterior. 8.3 requiere autorización propia. [Informe](PHASE8_2.md)

## 8.1 — Battle Net procedural completado

Quedan acreditadas las cinco modalidades procedurales, los 18 tipos y la compatibilidad con los formatos de nivel fijo. La integración jugable de los campeonatos sigue pendiente. [Resultados y fuentes](PHASE8_1.md)

## Fase 7 — completada en alcance dirigido

7.1 a 7.9 quedan acreditadas para RF-24, RF-25, RF-27 y RF-37 y para los servicios bancarios de RF-26. El derecho de cobro y la entrega efectiva de premios pertenecen a los campeonatos de la Fase 8. [Subtareas y trazabilidad](PHASE7_CLOSE.md#subtareas-y-trazabilidad)

## 7.8 — guarderías y crianza tradicional

7.8 cerrada en alcance dirigido. Se validan los mostradores originales, coste de retirada, herencia, huevos y persistencia. El inicial de Latios o Latias eclosiona después de 100 pasos válidos. [Informe y evidencias](PHASE7_8.md#cierre-estable-y-regla-de-100-pasos)

## Fase 7 — 7.7 cerrada en alcance dirigido

Quedan acreditados el ahorro automático global desde PC y el servicio de abono completo o pendiente para premios regionales y mundiales. La integración con campeonatos se mantiene en la Fase 8. La guardería de 7.8 requiere autorización propia. [Cierre y evidencias](PHASE7_7.md)

## Fase 7 — 7.6 cerrada en alcance dirigido

Interés compuesto del 2 % por día virtual, a partir de tiempo jugado y con redondeo hacia abajo. Se conserva el tope de 999.999.999 ₽. Siguen pendientes el ahorro y los premios de RF-26 y V32-09. 7.7 requiere autorización para comenzar. [Cierre y evidencias](PHASE7_6.md)

## Fase 7 — 7.5 cerrada en alcance dirigido

RF-27 queda acreditado para la consola gratuita del dormitorio. La edición respeta V32-07 y la sustitución del entrenamiento temporal de D-08. Los intereses se acreditan en 7.6. [Cierre y evidencias](PHASE7_5.md)

## Fase 7 — 7.4 cerrada en alcance dirigido

RF-25 queda acreditado para las 28 posiciones de cultivo, su persistencia y el uso del reloj de la Fase 2. D-06 se resuelve con las fórmulas originales de Gen 3. La consola doméstica se acredita en 7.5. [Cierre y evidencias](PHASE7_4.md#cierre-estable)

## Fase 7 — 7.3 cerrada en alcance dirigido

`adventura-7.3-stable` acredita la interacción por ejemplar de RF-24 y V32-06, con las reglas compartidas de 5.7 y 5.8. Este alcance cuenta con aprobación visual y funcional y 180/180 comprobaciones de mGBA. El cultivo queda registrado en 7.4. [Cierre y trazabilidad](PHASE7_3.md#cierre-estable)

## Fase 7 — 7.2 cerrada en alcance dirigido

`adventura-7.2-stable` acredita la representación temporal del equipo activo, el movimiento de hasta seis Pokémon, las colisiones y la restauración del acompañante. Este alcance de RF-24 y V32-06 cuenta con aprobación visual y 97/97 comprobaciones en mGBA. Las interacciones individuales se registran en 7.3. El cultivo corresponde a 7.4. [Cierre y trazabilidad](PHASE7_2.md#cierre-estable)

## Fase 7 — 7.1 cerrada en alcance dirigido

`adventura-7.1-stable` identifica la parcela aprobada de 20 × 16, conectada por la puerta norte del chalet, con patio, 28 posiciones de cultivo y pozo ornamental. D-04 se resuelve en dimensiones, distribución y conexión. 7.4–7.9 quedan pendientes. [Cierre de 7.1](PHASE7_1.md#cierre-estable)

## Fase 6 — completada en alcance dirigido

| Subtarea | Estado |
|---|---|
| 6.1 Contrato, representación y persistencia bancaria | Completada en alcance dirigido. RF-26 parcial y V32-P05 acreditado para almacenamiento, aritmética y conversión. |
| 6.2 Banco desde PC, ingresos y retiradas | Completada en alcance dirigido. O-08 y V32-P05 acreditados. RF-26 parcial. |
| 6.3 Diseño, ubicación y acceso a la isla | Completada en alcance dirigido con aprobación visual expresa. Exterior de 92 × 80, navegación y retorno probados. Referencia `adventura-6.3-redisenio-stable`. RF-11 y D-04 parciales. |
| 6.4 Compra y acceso a la isla | Completada en alcance dirigido. Adquisición atómica por 50.000.000 ₽, ferri gratuito desde Calagua para propietarios y guardado v16/AMND. RF-11 parcial hasta el chalet. |
| 6.5 Compra y construcción instantánea del chalet | Completada en alcance dirigido. Fachada de `37ecef2f` aprobada expresamente, con cierre en `adventura-6.5-stable`. |
| 6.6 Chalet amueblado de dos plantas | Completada en alcance dirigido y aprobada visualmente en `adventura-6.6-stable`. Dos plantas amuebladas y conectadas mediante puertas animadas. |
| 6.7 Cama matrimonial y PC doméstico | Completada en alcance dirigido en `adventura-6.7-stable`. RF-13 acreditado. RF-26 incluye el acceso doméstico. |
| 6.8 Bases secretas originales y coexistencia con la vivienda | Completada en alcance dirigido en `adventura-6.8-stable`. RF-12 acreditado en la ROM de 6.7. |
| 6.9 Regresión dirigida y cierre | Completada en `adventura-6.9-stable`. Regresión integrada y recuperación de slot. [Informe consolidado](PHASE6_CLOSE.md). |

## Estado de Fase 3 — cierre dirigido 2026-12-06

| Subtarea | Estado |
|---|---|
| 3.1 Huevo especial en equipo inicial | Completada en pruebas dirigidas; evidencia en BUILD.md. |
| 3.2 Exclusión jugable y narrativa de Arceus | Completada en auditoría y prueba estática dirigida, sin cambio funcional; evidencia en AUDIT.md. |
| 3.3 Regresión dirigida y cierre de Fase 3 | Completada por consolidación de evidencias e integridad, sin pruebas funcionales nuevas; `adventura-3.3-stable`. |

# Roadmap rector — Pokémon Adventura Mundi v3.3

## Autoridad, estado y reglas de avance

La fuente funcional normativa es [DESIGN_MASTER.md](v3.3/DESIGN_MASTER.md), con sus 32 extractos en [INDEX.md](v3.3/INDEX.md). [REQUIREMENTS.md](v3.3/REQUIREMENTS.md) conserva RF-01–RF-37 y [TRACEABILITY.md](v3.3/TRACEABILITY.md) los vincula con los bloques; [DECISIONS.md](DECISIONS.md) registra decisiones posteriores aprobadas y pendientes. **Este roadmap es la secuencia técnica, las dependencias y los criterios de aceptación; no altera el diseño ni concede autorización para implementar.** [AGENTS.md](../../AGENTS.md) fija las instrucciones permanentes. Los informes técnicos son evidencia de ejecución.

Estado al 2026-12-06: 1.0–1.4 **completadas en alcance dirigido**; Fase 1 cerrada para ese alcance. 2.1 completada en pruebas dirigidas: día completo u32 persistente y saltos de 65.536/65.537 días validados. 2.2 completada en pruebas visuales dirigidas (22/22 + 11/11); 2.3 completada en pruebas dirigidas (104/104); 2.4 completada en pruebas dirigidas (Lua 60/60 y C 28/28). Fase 2 cerrada en ese alcance. Las campañas completas y la suite general permanecen pendientes. Cada subtarea posterior requiere autorización individual. Trabajar solo en `main`, por cambios pequeños y verificables, con partidas propias desechables, build y pruebas pertinentes tras cambios funcionales. No repetir pruebas aprobadas sin cambio que invalide su evidencia. Guardado propio v16/AMND; sin compatibilidad ni migraciones de Pokémon World. La cobertura RF indica **planificación**, no funcionamiento probado.

## Fases y dependencias

| Fase | RF principales | Secuencia propuesta y dependencia | Criterio de aceptación de la fase |
|---|---|---|---|
| 0. Referencia técnica | Transversal | Auditoría del motor original y evidencias conservadas; pendientes de suite de combate, campañas completas y picos dinámicos se trasladan a las fases afectadas y estabilización. | Resultados realmente ejecutados identificados; pendientes sin declarar superados. |
| 1. Persistencia y campañas | RF-03, RF-04, RF-19 | 1.0–1.4 cerradas en pruebas dirigidas: Johto/Kanto enlazados sobre guardado propio, equipo global e inicio Hoenn. | Tres campañas conectadas sin pérdidas/duplicaciones, progreso regional independiente y pruebas dirigidas de ida/vuelta/Continue. |
| 2. Tiempo y clima | RF-28–30 | 2.1 completada: servicio único de tiempo jugado, último día diario u32 en 0xA4 y `VAR_DAYS` u16 como vista; límites, migración y guardado dirigidos aprobados. 2.2 completada: ciclo visual reutilizado y validado; 2.3 completada: clima dinámico determinista y climas fijos/especiales protegidos; 2.4 completada: nieve exterior→granizo, clima ambiental a combate y efectos originales validados en pruebas dirigidas. Depende de persistencia 1.1. | Día/noche y clima reproducibles, sin doble aplicación por reinicio/retroceso; pruebas de mapa y combate. |
| 3. Huevo especial y exclusión | RF-01, RF-02 | 3.1–3.3 completadas en alcance dirigido: huevo, exclusión y consolidación de integridad; RF-02 sigue transversal. | Huevo y exclusión acreditados con límites documentados; regresión integral reservada para estabilización. |
| 4. Combate y progresión Pokémon | RF-07–10, RF-17, RF-21, RF-33 | 4.1–4.6 completadas. Fase 4 cerrada en alcance dirigido, incluida D-03 según la decisión de Liga. | Límites, huevos, debilitados, sorteos, revanchas, movimientos y regresiones dirigidas; suite de combate afectada evaluada. |
| 5. Exploración y acompañante | RF-05, RF-06, RF-20, RF-22–23 | 5.1–5.9 completadas en alcance dirigido. RF-05, RF-06, RF-20, RF-22, RF-23, P-06 y V32-P02 quedan acreditados en ese alcance. Depende de viajes 1.4. | Sin saltos de historia, bloqueo o pérdida de equipo; sprites, medallas, colisiones y habilidades probados. |
| 6. Isla, chalet y banco básico | RF-11–13, RF-26 | Fase completada en alcance dirigido. Banco desde PC, propiedad, ferri, chalet amueblado, servicios domésticos y bases secretas coexistentes. Intereses, ahorro, premios y parcela pendientes en sus fases. El tiempo virtual se rige por la Fase 2. | Dos compras de 50 M ₽, una propiedad, cama y PC, transacciones sin doble cobro y recuperación coherente verificados. |
| 7. Servicios domésticos | RF-24–27, RF-37 | Fase completada en alcance dirigido. Equipo activo en parcela, cultivo, consola, intereses, ahorro y guardería tradicional. | Viajes, guardado y recuperación acreditados en 7.9. La Fase 8 acredita la entrega de premios. |
| 8. Postgame y competiciones | RF-16, RF-26, RF-31–32 | Completada en alcance dirigido. 8.5 acredita la convivencia de Battle Net, las copas, el Mundial, el Domo y el banco. | Battle Net legal, torneos 8/32, resultados NPC, límites diarios y premios 10/30 M ₽ sin doble abono. |
| 9. Colección y apariencia | RF-14–15, RF-35–36; RF-34 retirado | 9.1 acredita el censo y la validación dirigida de la Pokédex. 9.2 acredita la obtención de las 430 entradas nacionales. 9.3 queda eliminada por romper la inmersión. 9.4 acredita la apariencia del protagonista y 9.5 cierra la fase con la regresión integrada. | Interfaces, guardado, recursos gráficos y obtención legal verificados; sin ampliación de plantel. |
| 10. Idioma y estabilización | RF-18; regresión transversal de RF-02–04, RF-19 | Traducción completa, campañas enteras, guardado, memoria y gráficos, integración de todas las fases. | Recorridos completos y regresiones de las tres regiones; límites ROM/RAM/VRAM/guardado medidos; pendientes de la base cerrados o documentados honestamente. |

RF-02 (Arceus), RF-03 (tres campañas), RF-04 (equipo global) y RF-19 (tres regiones/plantel) son además **restricciones transversales**. RF-08 (multiplicador de EXP) se planifica separadamente de RF-09 (dificultad única); no se reintroduce selector de dificultad. RF-29 exige ausencia de estaciones, no construir un sistema nuevo. Las fases 2–10 requieren autorización independiente y pueden subdividirse según dependencias reales sin alterar el diseño aprobado.

## Fase 5 — organización aprobada

| Subtarea | Estado |
|---|---|
| 5.1 Eliminación de monturas y vuelo libre | Completada en alcance dirigido. Cubierta la parte de RF-06 correspondiente a monturas y vuelo libre. |
| 5.2 Unificación funcional de bicicletas | Completada en alcance dirigido. Las bicicletas originales comparten la aceleración Mach y los controles Acro. |
| 5.3 Vuelo tradicional y destinos descubiertos | Completada en alcance dirigido. Se conserva el selector de la carta de origen. La auditoría del vuelo interregional figura en `AUDIT.md`. |
| 5.4 Habilidades de campo | Completada en alcance dirigido. Dieciocho habilidades independientes, repertorio íntegro por especie y forma y submenú con desplazamiento. |
| 5.5 Equivalencia regional de medallas y restricciones | Completada en alcance dirigido. Las medallas conservan su alcance regional y cualquiera de las tres medallas habilitantes permite utilizar Vuelo en las tres regiones. |
| 5.6 Elección y persistencia del acompañante | Completada en alcance dirigido. RF-05 acredita la elección, el seguimiento de la identidad, las plantillas temporales, los viajes y Save/Continue. |
| 5.7 Interacciones naturales | Completada en alcance dirigido. RF-22 acredita interacción con A, caricias, reacciones y regalos ocasionales conforme a DECISIONS.md. |
| 5.8 Reacciones y amistad | Completada en alcance dirigido. RF-23 acredita variedad, amistad, caricias, equilibrio de regalos y orientación contextual. |
| 5.9 Regresión dirigida y cierre | Completada. Casos integrados y tapices verificados sobre el artefacto de 5.8. La Fase 6 requiere autorización expresa. |

## Fase 4 — organización aprobada

| Subtarea | Estado |
|---|---|
| 4.1 Reparto de experiencia y multiplicadores | Completada en validación dirigida. Evidencia en `BUILD.md` y `TEST_PLAN.md`. |
| 4.2 Dificultad única y escalado de entrenadores | Completada en validación dirigida. Evidencia en `BUILD.md` y `TEST_PLAN.md`. |
| 4.3 Escalado de Pokémon salvajes | Completada en validación dirigida de RF-21. Distribución aprobada en `DECISIONS.md` y evidencias en `TEST_PLAN.md`. |
| 4.4 MT reutilizables | Completada en validación dirigida de RF-33. Evidencias en `TEST_PLAN.md`. |
| 4.5 Buscapelea y revanchas ilimitadas | Completada en validación dirigida de RF-17. Excepciones de Liga en `AUDIT.md` y evidencia en `TEST_PLAN.md`. |
| 4.6 Regresión dirigida y cierre | Completada. Fase 4 cerrada en alcance dirigido sobre la ROM validada de 4.5. Evidencias y límites en `TEST_PLAN.md`. |

## Fase 1: puntos de control

| Subtarea | Estado | Dependencia y aceptación documentada |
|---|---|---|
| 1.0 Preparación documental y Git | Completada | Normativa vigente separada de históricos, seguimiento local y checkpoint. |
| 1.1 Contrato de guardado propio | Completada, `adventura-1.1-stable` | Formato v16/AMND, integridad, rechazo seguro y fixture propia; sin migración original. |
| 1.2 Equipo global persistente | Completada, `adventura-1.2-stable` | Un equipo/PC global, viajes, guardado y retornos dirigidos. `teams[3]` sigue ocupado; 0 B liberados acreditados. |
| 1.3 Inicio Hoenn y desbloqueo | Completada, `adventura-1.3-stable` | Inicio original, Liga+107/214 capturas, Abedul, ferri y persistencia dirigidos; límites en `PROJECT_STATUS.md`. |
| **1.4 Conexión Johto/Kanto** | **Completada en pruebas dirigidas, `adventura-1.4-stable`** | Requiere 1.1–1.3. Conectar ambas campañas sin introducciones familiares redundantes, conservar equipo y progresos, permitir iniciales conforme a v3.3 y validar viajes, reinicio/Continue, retornos y rutas alternativas. |

La 1.4 se ejecutó en comprobaciones pequeñas: (1) inventario acotado de scripts de primera entrada y rutas de viaje; (2) conexión de Johto y su inicial sin reiniciar identidad/familia; (3) conexión de Kanto y su inicial bajo la misma regla; (4) regresión de viajes y guardado en ambos sentidos, progreso separado y ausencia de pérdida/duplicación. Cada cambio funcional exige ROM y pruebas dirigidas. La validación completa de las campañas sigue siendo de fase 10 e intervención humana; no se declara superada por pruebas de entrada.

## Cobertura de requisitos y decisiones pendientes

La columna «RF principales» conserva **RF-01–RF-37**, incluido RF-34 como identificador retirado; [TRACEABILITY.md](v3.3/TRACEABILITY.md) mantiene el vínculo detallado con la norma. Estado de evidencia, código y pruebas en `AUDIT.md`, `BUILD.md` y `TEST_PLAN.md`, sin duplicarlos aquí. El índice de decisiones pendientes por fase está en [DECISIONS.md](DECISIONS.md); las decisiones aprobadas no se reinterpretan para cerrar huecos técnicos.

Contradicciones documentales resueltas en esta consolidación: el roadmap anterior mezclaba títulos «estado vigente» de checkpoints 1.1/1.2 con el cierre 1.3, llamaba «no autorizada» a subtareas ya completadas, citaba 84 B antiguos de SaveBlock2 frente a los **80 B medidos para v16**, y mantenía la migración original v14→v15 como pendiente activa. Aquí solo figura el estado actual; los checkpoints y las medidas permanecen en `PROJECT_STATUS.md`, `BUILD.md`, `MEMORY_BUDGET.md` y el historial de Git. La v3.3 normativa, sus 37 requisitos y sus 32 bloques no se modificaron.

## Ampliación opcional tras finalizar Adventura Mundi

Una vez finalizado el proyecto principal, podrá evaluarse la recuperación del vuelo libre mediante Sky Charm a partir de `adventura-4.6-stable`, conforme a [DECISIONS.md](DECISIONS.md#ampliación-opcional-tras-finalizar-adventura-mundi--vuelo-libre-con-sky-charm-2026-12-06).
