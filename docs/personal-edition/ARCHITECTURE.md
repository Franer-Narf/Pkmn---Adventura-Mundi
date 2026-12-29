## 2.5 · Mapa, Vuelo y torneos de Sinnoh

El PokéNav, los carteles, el Diario y la vista de áreas de la Pokédex comparten la cuadrícula de 83 secciones. `MAPSEC_NONE` es un valor especial dentro del intervalo de identificadores. El límite superior es `MAPSEC_COUNT`. El selector de Vuelo comprueba la región actual y consulta en `sinnoh_fly.c` la visita y la llegada. La Liga ofrece un único destino al sur, aunque hay dos centros de recuperación.

El terminal derecho del Centro norte de la Liga conserva el acceso a Battle Net y ofrece la Copa de Sinnoh tras el título regional. El cuadro elige siete de los trece equipos del catálogo `0x105`. Un premio de 10.000.000 ₽ que no cabe en el banco queda pendiente hasta que quepa entero. La Copa Mundial mantiene el catálogo `0x104` y exige los títulos de Hoenn, Johto y Kanto. Se aplican RF-06, RF-17, RF-20, RF-31, RF-32 y RF-36 con las decisiones de la 2.5.

## El juego termina en la 4.ª generación

El límite se decide en `include/config/species_enabled.h`, `pokemon.h` y `battle.h`. `include/config/test.h` devuelve los valores modernos a la ROM de pruebas del motor, que cubre todas las generaciones. En `src/battle_net.c`, las «piedras» de los identificadores son ahora objetos equipables, con las mismas marcas y el mismo orden. [Informe](CUARTA_GENERACION.md)

## Pagar con efectivo y banco

`Bank_CanPay()` y `Bank_Pay()`, en `src/bank.c`, son la única regla de pago: primero el efectivo y después el banco. Un pago nuevo debe usarlas, no `RemoveMoney()`, que solo queda para lo que se pierde al ser derrotado. `Bank_CreditEarnings()` llena la cartera y pasa el resto al banco. [Informe](BANCO.md)

## Banco activo desde el inicio

`Bank_StartNewGame()` abre la cuenta en `NewGameInitData()` y `PlayTimeCounter_Start()` llama a `Bank_OpenAccount()` al continuar. `Bank_CreditEarnings()` recibe todo lo ganado en combate y `CreditBattleEarnings()`, en `src/battle_script_commands.c`, elige el mensaje. Las ventas siguen usando `AddMoney()`. [Informe](BANCO.md)

## Dificultad de líderes y entrenadores

`GetTrainerClassBestMoveChance()`, en `src/battle_ai_main.c`, da a cada clase la frecuencia con la que usa su mejor ataque, y `BattleAI_ChooseMoveIndex()` la sortea en cada turno. `TRAINER_ITEM_COPIES` dobla los objetos al empezar el combate. `GetTrainerTier()`, en `src/trainer_scaling.c`, asigna a cada rival uno de seis grupos, `sTrainerTierRules` da a cada grupo sus IV y EV, y `ScaleOpponentParty()` los aplica antes de ajustar el nivel. La misma función añade Pokémon al azar, desde `src/data/trainer_extra_mons.h`, y `GrowTrainerMon()` hace evolucionar al equipo y le da mejores ataques. `AvoidStatusMovesInARow()` revisa la elección de la IA solo en los combates de campaña. No se guarda nada nuevo. [Informe](DIFICULTAD.md#datos-técnicos)

## Amanecer y clima en Hoenn y Kanto

`AdventuraTime_IsDawn()` funciona como `AdventuraTime_IsSunset()`, con el mismo tono `TIME_EVENING`, y `gTimeOfDay` sigue en `TIME_DAY`. [Informe](ATARDECER.md)

`IsAdventuraDynamicWeatherMap()` incluye los mapas con `WEATHER_SUNNY`. `ReclaimWeatherSprite()` libera una gota o un copo cuando `CreateSprite` no encuentra sitio, después de `ReclaimAmbientRipples()`. No guarda nada. [Informe](CLIMA.md)

## Atardecer

`AdventuraTime_IsSunset()` (`src/play_time.c`) dice si el día está en su último tramo y `UpdateTimeOfDay()` (`src/overworld.c`) pone entonces el tono `TIME_EVENING`. `gTimeOfDay` sigue en `TIME_DAY`. No guarda nada. [Informe](ATARDECER.md)

## Rival de Hoenn con nombre propio

`src/rival_variant.c` decide si está activa y sustituye textos, nombre, retrato y gráfico en el punto donde se leen. Los guiones originales no cambian, salvo la entrega del huevo en la Ruta 103. [Informe](AYUDANTES.md#versión-con-nombre-propio)

## Nivel de los entrenadores

`src/trainer_scaling.c` reúne la referencia, los intervalos, los tramos con sus pesos y el reparto por equipo. `CB2_InitBattle` lo aplica una vez al empezar el combate e indica con `IsBossTrainer()` si hay Pokémon estrella y qué mínimo tiene la referencia. En los combates contra dos entrenadores, cada rival usa la suya. Battle Net lo llama sin jefe. [Informe](NIVEL_ENTRENADORES.md)

## Encuentros con los ayudantes de los profesores

`src/companions.c` reúne el estado y el azar de los encuentros, y `Companions_OnMapLoad()` coloca a cada persona al cargar un mapa. Los guiones solo piden la frase, el regalo o el combate que toca. No hay tareas ni memoria nuevas mientras se juega. [Informe](AYUDANTES.md)

## 10.3 — Textos de Hoenn y comunes

La traducción de los mapas de Hoenn y de los guiones comunes sigue el esquema de 10.2: `localization/es/hoenn.tsv` y `comunes.tsv`. No hay cambios en el código del juego. [Informe](PHASE10_3.md)

## 10.2 — Localización fuera de las fuentes

El inglés es la fuente única del juego. `localization/es` guarda cada traducción con su original y `build_es.py` genera una copia traducida que se compila con `SPANISH`. Las diferencias de código por idioma están en `include/international_string_util.h` y en bloques `#ifdef SPANISH`, y no alteran la ROM inglesa. [Detalles](PHASE10_2.md#cómo-funcionan-las-dos-rom)

## 9.2 — Encuentros únicos y hábitats de Pokédex

El evento de Jirachi usa una plantilla ordinaria de objeto de mapa y el resultado del combate. El mapa exterior de Regio actualiza la visibilidad con el reloj de la Fase 2. El último día de intento y la captura se conservan en variables y banderas existentes de SaveBlock1. El Hall de la Fama recupera los errantes derrotados mediante el gestor de ranuras existente. El visor de hábitats consulta datos ordinarios y DexNav del horario vigente y conserva un filtro exacto para fichas de formas. [Detalles](PHASE9_2.md)

## 8.5 — Convivencia de los sistemas de competición

Los catálogos estables y el motor de cuadro reconstruyen el rival a partir de semilla y progreso. El banco comparte generación con las máscaras de intentos y premios. Battle Net y las partidas del Domo anterior conservan su propio flujo. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — Mostrador y catálogo mundial

El mostrador usa `competition_desk.c` y el motor de 8.2. El catálogo estable 0x104 referencia los catálogos regionales y los equipos de Rojo y Jessie. Los callbacks y la reanudación del Domo anterior siguen usando su propio estado. [Informe](PHASE8_4.md)

## 8.3 — entrada regional y combate

Los terminales de Liga conectan los catálogos de Hoenn, Johto y Kanto con el motor 8.2. El combate individual usa temporalmente el equipo base del rival, con el escalado normal. Al volver al terminal se liquida el resultado del ticket y se cura el equipo. El cuadro, los intentos y los premios siguen en los mismos 24 B de SaveBlock2. [Informe](PHASE8_3.md)

## 8.2 — cuadro reproducible y cobro persistente

`competition.c` reconstruye el cuadro desde la semilla y el progreso del jugador. El puente de scripts guarda temporalmente el ticket del siguiente combate. El registro persistente comparte sector con el banco. Los equipos se resolverán en la integración jugable por catálogo e índice de adversario. El Domo convencional sigue usando su propio cuadro y comparte la tabla de PB y el registro de Chapas pendientes. [Informe](PHASE8_2.md)

## 8.1 — equipos completos de Battle Net

El selector reúne candidatos completos de campaña, Ases del Frente Batalla, Máximo y plantillas por referencia. Valida el tipo, tamaño y especies antes de elegir. El equipo materializado y la identidad temporal pertenecen al combate. El jugador, los líderes y el guardado conservan sus rutas. [Fuentes y reglas](PHASE8_1.md)

## Fase 7 — integración de parcela, banco y guarderías

La parcela refleja el equipo activo con objetos temporales identificados por ranura. Los cultivos separan registros persistentes, metatiles del terreno y gráficos BG. Consola y PC actúan sobre los datos globales existentes. Banco y guarderías conservan sus propios registros y el guardado restaura la misma generación de todos los bloques. [Integración y reservas](PHASE7_CLOSE.md#guardado-y-recuperación)

## 7.7 — reparto bancario de recompensas

El comando de recompensa de entrenadores liquida los intereses, reparte el importe final y devuelve los abonos mostrados. `bank.c` conserva la preferencia al escribir el saldo y expone el servicio de premios íntegros. El derecho de cobro y su entrega pertenecen al consumidor de campeonatos de la Fase 8. [Cierre y evidencias](PHASE7_7.md)

## Parcela de Regio

`PrivateIsland_Garden` es un mapa exterior de Hoenn. Su conexión bidireccional usa los warps animados de puerta. El metatile de entrada de la planta baja se habilita al cargar el mapa mediante el predicado compartido de propiedad del chalet. Los bancales y el pozo son metatiles sólidos. [Mapa y presupuesto](PHASE7_1.md).

## 2.4 — correspondencia ambiental y de combate, 2026-12-05

Se conserva la selección y aplicación meteorológica de 2.3. La única configuración funcional nueva es `B_OVERWORLD_SNOW=GEN_8`; `battle_util.c` reutiliza `FIELD_EFFECT_OVERWORLD_WEATHER` para iniciar sin clima, sol, lluvia o granizo a partir del campo. Los movimientos y habilidades mantienen sus rutas propias, incluida nieve moderna de otros orígenes. `follower_helper.c` consulta lluvia ambiental para reacciones existentes; bayas mantienen su temporizador de 2.1 sin dependencia meteorológica directa. Sin campos de guardado ni buffers nuevos. La política de bicicletas aprobada se planifica en 5.2, sin implementación ni inventario técnico en 2.4.

## 2.3 — selección meteorológica, 2026-12-05

`SetSavedWeatherFromCurrMapHeader()` elige clima de un hash CRC32 local de día lógico, región y periodo solo para mapas exteriores naturales con cabecera sin clima fijo, excluyendo secciones con clima argumental. Un `setweather` explícito desactiva el ciclo hasta `resetweather` o nueva carga de mapa. `TryUpdateAdventuraWeather()` difiere el cambio en scripts, control bloqueado o fades y llama a la transición del motor solo si cambia el clima. Cache EWRAM volátil de día/periodo, sin RNG general ni estado persistente adicional. La integración de efectos de batalla queda en 2.4.

# Arquitectura técnica propuesta — Fase 0

**Estado vigente 2.1:** Fase 1 cerrada en alcance dirigido; servicio temporal común de 2.1 implementado y validado en alcance dirigido, con último día procesado u32 en SaveBlock2. La tabla histórica inferior describe alternativas de v3.1 descartadas; no es arquitectura operativa. Rige `v3.3/DESIGN_MASTER.md` más `DECISIONS.md` vivo.

| Contrato compartido propuesto | Reutilización mínima y límite |
|---|---|
| Región/equipo | Conservar `SaveBlock1.playerParty`, PC y tres campañas; adaptar `region_switch`/`regional_travel` al inicio Hoenn, desbloqueo y equipo continuo, sin infraestructura de regiones futuras. |
| Guardado | Reusar dos slots, versión y checksum; definir estado mínimo propio para banco/propiedad/torneos. Auditar primero equipos regionales reservados; no contarlos como espacio libre. |
| Combate | Reusar IA, equipos y Battle Net; una función común para nivel de entrenadores 85–115 % del máximo y otra ruta para media/distribución salvaje aprobada. Sin selector. |
| Tiempo | Servicio implementado en `play_time.c` con tiempo jugado y día lógico u64; `rtc.c` expone fecha sintética a consumidores heredados. Banco, clima y competiciones usarán la misma referencia al implementarse en sus fases; sin RTC real ni estaciones. |
| Campo y UI | Reusar bicicleta, vuelo tradicional, movimientos de campo, seguidor, PC, Battle Dome, Pokédex y EV/IV Changer; retirar solo componentes incompatibles tras pruebas de regresión. |
| Gráficos | Reusar mapas/sprites/interfaz; seis apariencias completas y chalet amueblado; medir combinaciones simultáneas antes de ampliar recursos. |

La Fase 1 y las subtareas 2.1–2.4 están cerradas en pruebas dirigidas. La Fase 3 y las fases posteriores requieren autorización independiente; este documento no la concede.

## Propuestas históricas v3.1 descartadas por v3.3

**Todo lo que sigue en este documento hasta el final es el análisis histórico de Fase 0 sobre v3.1.** Sus alternativas de identidad residente, EV temporal, estaciones, monturas, ropa modular y expansión de regiones no son propuestas vigentes y no deben implementarse. Se conserva para trazabilidad de la auditoría original.

Se identificó un único motor Emerald con tres campañas (`src/regions.c`, `src/region_switch.c`), viaje y equipos recordados (`src/regional_travel.c`), cajas globales (`src/pokemon_storage_system.c`), guardado v15 (`src/save.c`, `src/load_save.c`), RTC (`src/rtc.c`), campo/clima (`src/field_move.c`, `src/field_weather.c`), seguidores (`src/event_object_movement.c`), Battle Net (`src/battle_net.c`) y atuendos (`src/player_outfit.c`). Las interfaces concretas se revisan antes de cualquier edición. No se propone otro motor ni importar un repositorio completo.

| Área | Reutilización y alternativa mínima para estudiar | Coste/riesgo y prueba de entrada |
|---|---|---|
| Persistencia/identidad | Mantener structs y versionado actuales; evaluar si `RegionalTravelSave` y la ID individual sirven para asignaciones de residentes/EV/crianza, o necesitan un identificador distinto. | Alto: 1624 B máximos para SaveBlock3; medir `sizeof`, plan de migración, invariantes de unicidad y recuperación ante corte. P-02/D-05. |
| Equipo/viaje | Conservar `SaveBlock1.playerParty` y PC único; reconciliar opciones de equipos recordados y depósito de primera visita con RF-04 mediante cambios pequeños y pruebas de campaña. | Alto: pérdida/duplicación, iniciales y eventos. No alterar v3.1; diseñar transición antes de tocar código. |
| Tiempo | Usar `src/rtc.c`/`src/clock.c` como fuente común; definir una sola lectura de fecha para banco, EV, cultivos, estaciones y torneos. Alternativa: ampliar funciones existentes antes de crear servicio nuevo. | Alto: RTC ausente/retroceso/avance, doble recompensa. P-03, D-07/08/09/12. |
| Región | Extender `src/regions.c` y tablas regionales existentes, no una nueva jerarquía; aislar mapas, medallas, eventos y torneos frente a sistemas globales. | Medio/alto: `teams[3]` y otros arreglos limitan extensión; medir ROM antes de añadir regiones. |
| Dificultad/encuentros | Centralizar solo parámetros aprobados y reutilizar `src/trainer.c`, `src/wild_encounter.c`, `src/battle_net.c`; semillas fijas para pruebas. | Alto: niveles/movimientos ilegales y progresión argumental; D-02 y pruebas estadísticas. |
| Gráficos | Reutilizar sprites y paletas actuales de acompañantes/atuendos/montura; estudiar combinaciones precompiladas únicamente si se miden límites. | Alto: OAM/VRAM/ROM sin medición; D-10 condicional y permisos de arte. |

Secuencia técnica **propuesta, no aprobada**: primero build y presupuesto real; después contratos de guardado/identidad y pruebas de viajes; luego sistemas compartidos y control de tiempo; por último mecánicas dependientes y expansión visual. Cada incremento debe compilar, pasar validadores y tener prueba manual de las tres campañas, sin tocar partidas del usuario. Mantener `include/config/` como punto de configuración cuando sea viable, evitando valores duplicados.
