## 27. Validación

Pruebas automatizadas y manuales, con semillas reproducibles y logs/códigos de salida. Fase 0: caracterizar motor original, compilar y validar campañas, guardado y recursos; registrar diferencias respecto a v3.3 como no implementadas, no como regresiones nuevas. No ejecutar casos de funcionalidades inexistentes ni declararlos superados. No repetir pruebas exitosas sin razón.

Para fases de implementación, comprobar:

- Inicio Hoenn único; Liga y umbral del 50 % capturado; bloqueo antes de ambas condiciones, enlace Abedul/ferri, continuidad Johto/Kanto, tres campañas completas, iniciales disponibles, datos globales intactos y guardado/carga durante transiciones.
- Huevo único, eclosión exactamente 100 pasos, IV/EV, naturaleza, amistad, shiny natural, equipo lleno y huevos normales; exclusión de Arceus transversal.
- Experiencia, multiplicadores, dificultad única sin selector ni desactivación; entrenadores 85–115 % del máximo del equipo, huevos/vacíos excluidos y debilitados incluidos; ejemplos N=5,50,80,100, equipo desequilibrado y equipo con huevos, sorteos independientes y límites 1–100. Salvajes: media aritmética y tabla original intacta; validar límites evolutivos, redistribución, semillas, sumas de probabilidades y movimientos legales.
- Todas las habilidades de campo según aprendizaje y excepciones, medallas cuando procedan, PP intacto, contexto; bicicleta universal, animaciones, no monturas ni vuelo libre; no saltos de historia.
- Acompañante, interacciones, amistad, colisiones y seis apariencias; Buscapelea 100 pasos, 50 % independiente, carga consumida aunque no acepte nadie, revanchas ilimitadas contra todos los derrotados; equipos originales o variantes progresivas existentes, niveles recalculados y no repetir eventos únicos.
- Isla y chalet: desbloqueo tras Liga, 50.000.000 ₽ cada compra, orden, atomicidad, no duplicación; chalet amueblado desde construcción sin catálogo, cama, PC, consola, parcela, base secreta; seis representaciones del equipo sin almacenamiento independiente, cambios de equipo y transiciones, bayas persistentes.
- Banco virtual global desde PC sin oficinas: apertura, 25 % ahorro, depósito/retirada, límites, 2 % compuesto diario, redondeo y RTC según decisiones; protección contra overflow, doble abono y pérdida de premios; pagos directos.
- Editor IV/EV gratuito e ilimitado, límites reales, recalcular sin alterar otros datos; guardería y huevos ordinarios; PC remoto por menú tras Liga Hoenn, sin objeto especial, y MT reutilizables.
- Día/noche, clima fijo y aleatorio, 60/15/15/10 de día y 70/0/20/10 de noche, estabilidad al cargar, combate climático; interiores/scripts protegidos, no estaciones ni cambios de hábitat.
- Battle Net indefinido y legal, equipos completos existentes, semillas reproducibles, equipos nivel 100; torneos regionales 8 y mundial 32, desbloqueos, 10.000.000 ₽ regional y 20.000.000 ₽ mundial, depósito íntegro y límites diarios sin doble pago; cuadro de nombres y resultados NPC aleatorios reproducibles, cargar equipos solo para combates del jugador.
- Pokédex original, colección en solitario, recuperación de legendarios, traducción integral, ausencia de Arceus, regresiones de campañas, memoria ROM/EWRAM/IWRAM y picos dinámicos de heap/pila/VRAM/OAM, capacidad y guardado de partidas nuevas y versiones propias cuando sea viable; no exigir migración desde Pokémon World.

Probar avances/retrocesos y ausencia de RTC, guardar/cargar, integridad de partidas, ausencia de duplicación de dinero, Pokémon, huevos, objetos o propiedades. Nunca usar guardados del usuario en pruebas destructivas.



## Matriz técnica complementaria v3.3 (propuesta de pruebas, no resultados)

| Grupo | Casos mínimos por fases autorizadas | Puerta de aceptación |
|---|---|---|
| Partida propia/guardado, RF-03/04/26/31/32 | Partida nueva, viaje, PC lleno, huevos, guardado/Continue, dos slots, corte de escritura y evolución entre versiones propias | Integridad sin pérdida/duplicación, rechazo seguro de formato incompatible; fixtures desechables |
| Progresión, RF-03/04/19 | Hoenn como origen; Liga y Pokédex capturada a 49/50 %; Johto/Kanto sin nuevas familias; tres campañas completas | Acceso solo con ambas condiciones, equipo íntegro y progreso separado |
| Combate, RF-07–10/16/17/21 | Huevo/debilitado/espacio vacío; semillas y límites 85–115 %; media salvaje intacta; revanchas, Battle Net y suite de combate | Niveles y equipos legales, sorteos por Pokémon, sin premios únicos duplicados; `Front anims work` no queda implícitamente aprobada |
| Exploración, RF-05/06/20/22/23/34 | Bici, vuelo tradicional, habilidades compatibles, seguidor y PC remoto tras Liga Hoenn | Sin vuelo libre/monturas, sin saltos de script ni bloqueo de equipo |
| Propiedad/economía, RF-11–13/24–27/37 | Compra isla/chalet 50 M ₽ cada una, saldo límite, interés 2 %, ahorro 25 %, parcela, IV/EV, guardería y bayas | Persistencia, unicidad, ausencia de doble cobro/abono y topes legales |
| Tiempo/torneos, RF-28–32 | RTC ausente/retroceso/avance; clima día/noche; cuadros 8/32, premios 10/20 M ₽, día nuevo y reintento | Clima fijo respetado; edición/premio una sola vez conforme a decisiones pendientes |
| Gráficos/colección/localización, RF-01/02/14/15/18/33/35/36 | Seis apariencias, movimientos, Pokédex, MT, Arceus y traducción | Sin desbordamiento gráfico, texto íntegro, obtención legal y exclusión narrativa |

La cobertura automatizada de Fase 0 del motor original y los recorridos humanos pendientes se detallan en `BUILD.md` y `PHASE0_MANUAL_TESTS.md`. No se ejecutó ninguno de los casos nuevos de esta matriz.

## 1.1 — estado de ejecución

Únicamente la sonda ABI 43/43 previa y 44/44 posterior pasó. Build interrumpido; no se ejecutaron aún los casos dinámicos de partida propia, rechazo v14/v15/marca incorrecta/versión futura, ausencia de escrituras, slots corruptos, cortes, guardado/Continue ni invariantes regionales. Fixture propia aún no creada. Ver checkpoint en `PROJECT_STATUS.md`.

## 1.1 — matriz de ejecución dirigida (vigente)

| Escenario | Resultado | Evidencia / límite |
|---|---|---|
| ABI y límites sectoriales | 44/44; SaveBlock2 3888/3968 B | `phase1-1-abi-after.log`; no repetido tras cambios sin layout |
| Build ROM propia, `SavePatch.py --check` | Código 0 ambos | `phase1-1-build-confirmation-fix.log`, `phase1-1-savepatch-check.log` |
| Creación, guardado, Continue, viajes y reinicios | 31/31, 292/292, 58/58, 149/149 | Escenarios de StoryProgress, TravelSaveContinue, RegionalTravelStorage y SaveResetStress; no cubren todos los datos |
| v15 original; v14 derivada; variantes v14/v15 sintéticas; marca errónea; v17 | 6/6 cada rechazo y flash idéntica | `phase1-1-refuse-*.log`, `phase1-1-flash-hashes.tsv`; v14 auténtica pendiente |
| Slot reciente futuro / anterior propio; reciente corrupto / anterior propio | 6/6 rechazo sin escritura; 4/4 recuperación | `phase1-1-future-two-slots.log`, `phase1-1-corrupt-recovery.log` |
| Layout futuro simulado | 6/6 rechazo | `phase1-1-refuse-future-reshaped.log`; fixture sintética |
| Opciones y reinicio con incompatible | 9/9, flash idéntica | `phase1-1-refuse-options-restart.log` |
| Cancelar aviso de sobrescritura | 7/7, flash idéntica | `phase1-1-cancel-overwrite-final.log` |
| Confirmar sobrescritura y Continue | 7/7, 4/4; nuevo slot v16/`AMND` | `phase1-1-confirm-overwrite-final.log`, `phase1-1-continue-after-overwrite.log` |
| v14 auténtica; objetos/correo/identidad con datos no triviales; `test/save.c` dirigido | **Pendiente** | Imprescindible para aceptación de 1.1 |

Los intentos `phase1-1-confirm-overwrite.log` y `-rerun.log` no alcanzaron el último menú y fallaron; el guion se corrigió tras capturas de UI, sin ocultar esos resultados. La suite completa `make check`, Front anims y campañas completas permanecen fuera de este caso dirigido, con estado anterior intacto.
