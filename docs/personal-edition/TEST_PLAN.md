## 2.5 · Oratorio en la parcela

La lista de recorridos no cambia. `PrivateGardenPlot.lua` comprueba también que el oratorio es sólido, que responde desde sus tres casillas y que una partida guardada en su sitio continúa junto a la puerta. `VerifyPrivateGarden.py` comprueba su dibujo, su paleta y sus textos. [Informe](ISLA_PRIVADA.md#oratorio)

## 2.5 · Colores de los árboles de bayas

`KantoBerrySites.lua` comprueba también con qué paleta se dibuja cada árbol: 78/78, y 66/78 con la versión que tenía el fallo. Además se han comparado una vez los 334 personajes y árboles que hay junto a las bayas en las tres regiones con los de antes de Sinnoh: 0 diferencias. `PrivateGardenCrops.lua` solo sirve para la ROM inglesa, porque busca un texto en inglés.

## 2.5 · Obediencia desde la primera charla con el padre

`GlobalObedience.lua` comprueba ahora que antes de la charla se obedece siempre, también con 0 de amistad, juega la charla y la lección de Blasco, y comprueba que desde entonces se cumplen los porcentajes en las cuatro regiones. `test/pokemon.c` cubre `HasObedienceStarted`. La lista de recorridos no cambia. [Informe y pruebas](OBEDIENCIA.md)

## 2.5 · Regio: desniveles, casa y barco

`PrivateIslandBoat.lua` es nuevo y obligatorio, y la lista queda en 435 recorridos obligatorios. `PrivateIslandHome.lua` recorre las siete estancias. `VerifyPrivateIsland.py` falla si se puede entrar al mar fuera de la playa, si dos alturas se tocan sin escalera, si una puerta no vuelve a su sitio o si un mueble no se puede usar. `VerifyFlyDestinations.py` cuenta 51 destinos. [Informe y pruebas](ISLA_PRIVADA.md#versión-25-desniveles-casa-de-siete-estancias-y-barco)

## 2.5 · Regalos y Pokémon fijos de la versión con nombre propio

`RivalGifts.lua` y `RivalGiftsPlayed.lua` son nuevos y obligatorios, y la lista queda en 434 recorridos obligatorios. El segundo juega sin preparación desde el camión hasta la Pokédex. El primero prueba cada regalo por separado. Comprueba los regalos, una sola vez y sin sitio, la cita del museo y los equipos de los 18 combates de cada rival. `test/battle/rival_signature_mons.c` cubre los equipos sin la ROM. `PW_GIFTS_ONLY=<texto>` elige escenarios. [Informe y pruebas](REGALOS_Y_EQUIPOS.md).

## 2.5 · Ari, Regio, experiencia y niveles salvajes

La regresión dirigida cubre la tarjeta de Ari, el acceso y la espera de Regio, la experiencia por destinatario, la distribución de niveles y la carga de v16. Al integrar mapas de Sinnoh, repetir los casos de encuentros ordinarios, exclusiones y recompensas sobre sus rutas reales. [Informe y pruebas](AJUSTES_2_5.md).

## Boda con cualquier ayudante

El escenario `wedding` de `Companions.lua` recorre cinco bodas por jugador: las tres parejas con un nombre cualquiera, y el nombre propio con el rival de Hoenn y con otra pareja. Comprueba también los trajes de la iglesia. `PW_COMP_WEDDING=1..5` elige una. La lista de recorridos no cambia. [Informe](AYUDANTES.md#boda-con-cualquier-ayudante)

## Entrega de la v2.4

`VerifyPrivateIsland.py` acepta mapas y diseños nuevos si van al final de su lista, como los de la Carpa Pokéathlon, y sigue fallando si se mueve uno que ya estaba, porque las partidas guardan su número. `PokeblockFeedScene` comprueba que un Pokémon lleno sigue comiendo, y `BoxRenameStress` ya no espera la opción «Fondo» de las cajas. Otros seis recorridos dejan de depender del azar o de la entrada del combate. La lista sigue en 429 recorridos obligatorios. [Resultados](POKEATHLON.md#entrega-de-la-v24)

## Pokémon en la Ruta Helada

`IcePathWild.lua` es nuevo y obligatorio, y la lista queda en 429 recorridos obligatorios. Comprueba en las cinco plantas las especies, los niveles, que hay uno a la vista, la pausa y los combates al caminar. `DexNavHudFrames` ya no compara la ventana de mensajes al final si la búsqueda avisó antes de que no encontraba nada, como hacía en los demás pasos. [Informe](CUARTA_GENERACION.md#ruta-helada-v24)

## Obediencia según la amistad

`GlobalObedience.lua` comprueba ahora que con 100 de amistad se obedece siempre sin medallas en las tres regiones, que con 50 se desobedece cerca de la mitad de los turnos y que con 0 se desobedece siempre, también con las 24. `test/pokemon.c` cubre los porcentajes y la subida única de las partidas anteriores. `BadgeSpeechRules` y `ValidateConfigRules.py` fallan si una medalla promete obediencia. `HatchMetLocation` ya no espera que desobedezca un Pokémon de otro entrenador. Como casi todos los Pokémon empiezan en 50, `lib.lua` sube a 100 la amistad del equipo al empezar cada combate para que los demás recorridos no dependan del azar. Los que prueban la amistad lo evitan con `F.ownFriendship = true`. `F.setFriendship` fija la de un Pokémon. [Informe](OBEDIENCIA.md)

## Toda la 4.ª generación sin legendarios

`ChaletRotom.lua` es nuevo y obligatorio, y la lista queda en 428 recorridos obligatorios. Toca los cinco puntos de la cocina, comprueba que Rotom sale una de cada diez veces, su nivel, huir, capturarlo y que vuelve. `PrivateIslandHome` fija el azar (`F.holdRandom`) mientras mira los muebles. `AuditPokedex.py` espera 479 entradas y `ValidateGen13.py` acepta las 31 familias aprobadas. [Informe](CUARTA_GENERACION.md#los-que-faltaban-v23)

## Pokémon salvajes en la Isla Privada

`PrivateIslandWild.lua` es nuevo y obligatorio, y la lista queda en 426 recorridos obligatorios. Comprueba las especies y los niveles de las tres zonas, que nunca hay más de un Pokémon a la vista y que se puede combatir, huir y seguir andando. `PrivateIslandHome`, `PrivateIslandRoute`, `PrivateIslandJirachi` y `Companions` apagan los Pokémon salvajes para que no los interrumpan. `AuditPokedex.py` espera 427 entradas, `VerifyPrivateIsland.py` lee las tablas de la isla y `ValidateGen13.py` acepta solo las cuatro familias aprobadas. [Informe](ISLA_PRIVADA.md#pokémon-salvajes)

## Ataques acordes al nivel

`trainer_scaling.c` comprueba que los Pokémon de entrenador solo conocen movimientos cercanos a su nivel natural o de su propia lista, y `nature_power.c` qué ataque da Adaptación a cada nivel. `AdventuraTrainerScaling.lua` lo repite en la ROM, en terreno llano. `validate-host.py` comprueba que la tabla de niveles está al día. [Informe](DIFICULTAD.md#comprobaciones)

## Veneno y quemaduras fuera del combate

`FieldPoisonText.lua` comprueba los PS paso a paso, cómo se debilita un Pokémon con cada estado, los diálogos y la caída del equipo entero. `BugContestFieldFaint.lua` es nuevo y obligatorio, y la lista queda en 425 recorridos obligatorios. `test/field_poison.c` es nuevo y tiene cinco pruebas. Seis recorridos se adaptan a los textos y los tiempos de la v2.2. [Cuáles](REVISION_ESPANOL.md#resultado-de-los-recorridos) [Informe](VENENO_Y_QUEMADURAS.md)

## Entrenadores más difíciles

`test/battle/trainer_scaling.c` tiene veintitrés pruebas y `test/battle/ai/ai_check_viability.c` dos más, sobre bajar la velocidad. `AdventuraTrainerScaling.lua` comprueba los Pokémon al azar y que el rival no pasa dos turnos seguidos sin atacar. `AdventuraExperience.lua` lee de la ROM la experiencia de cada especie, porque los equipos cambian en cada combate. La lista de recorridos no cambia. [Informe](DIFICULTAD.md#comprobaciones)

## Diálogos en las revanchas

`VsSeekerRematch.lua` comprueba que el entrenador habla antes de la revancha y al perderla, y que cada caso carga la frase que le toca. La lista obligatoria no cambia. [Informe](REVANCHAS.md)

## El juego termina en la 4.ª generación

`AuditGenerationCap.py` es nuevo y `AuditPokedex.py` espera 415 entradas. Cambian los recorridos que usaban megapiedras, mentas, formas regionales o ataques modernos: `BattleNetShardEdges`, `BagRareCandyMoves`, `RelearnerLongLearnset`, `HeldItemTradeEvolution`, `LevelUpSummary`, `EvoMoveLearnChord`, `EvolutionMashStress`, `BattleYesNoFrames`, `ServiceNpcStress`, `RelearnerDeclineHeartScale`, `CutGrassStubble`, `OweApproachLatency`, `OweContactCoordEvent`, `OweStressFuzz`, `LegendWorldGuards`, `SpecialFormsIdentity` y `MartEvoStock`, y las campañas posteriores a la Liga. La lista sigue en 423 recorridos obligatorios. [Informe](CUARTA_GENERACION.md)

## Isla y casa mejoradas tras la prueba

La lista de recorridos no cambia. `PrivateChaletStats.lua` recorre las explicaciones del ordenador, y `PrivateIslandHome.lua`, los muebles nuevos y el terreno abierto. `VerifyPrivateIsland.py` comprueba que cada roca va con su suelo, que ninguna pared queda suelta, que no hay arena bajo la cascada, que las macetas están en el suelo y que las estanterías tienen sus dos mitades. [Informe](ISLA_PRIVADA.md#mejoras-tras-la-rom-de-prueba)

## Boda de «censurado» y «censurada»

`Companions.lua` tiene un escenario nuevo, `wedding`. No hay recorridos nuevos en la lista. `VerifyPrivateIsland.py` conoce el mapa de la iglesia, y junto con `VerifyPrivateGarden.py` acepta ya los árboles marcados para Golpe Cabeza, que los hacían fallar. [Informe](AYUDANTES.md#boda-de-censurado-y-censurada)

## Colores de los montañeros

`HikerColours.lua` es nuevo y obligatorio. La lista queda en 422 recorridos obligatorios. [Informe](MONTANEROS.md)

## Golpe Cabeza en Hoenn y Kanto

`HeadbuttHoennKanto.lua` es nuevo y obligatorio. La lista queda en 421 recorridos obligatorios. [Informe](GOLPE_CABEZA.md)

## Dificultad de líderes y entrenadores

`test/battle/trainer_scaling.c` tiene quince pruebas y cubre las frecuencias del mejor ataque y los IV y EV de cada grupo. `AdventuraTrainerScaling.lua` comprueba los IV y EV de ocho rivales y repite un mismo turno con 60 secuencias al azar para medir qué movimiento elige el rival. En `LevelUpSummary.lua`, el Psyduck que gana sin subir de nivel tiene ya la primera medalla, porque sin ella desobedecía a veces. [Informe](DIFICULTAD.md#comprobaciones)

## Clima en Hoenn y Kanto y amanecer

`WeatherHoennKanto.lua` es nuevo y obligatorio, y `SunsetLight.lua` comprueba también el amanecer. La lista queda en 420 recorridos obligatorios. [Informe](CLIMA.md)

## Subida de nivel, Golpe Cabeza y simulación

`BattleNetForfeit.lua` es nuevo y obligatorio. `LevelUpSummary.lua` comprueba el tamaño de la ventana con uno a seis Pokémon y un combate sin subidas. `JohtoHeadbuttTrees.lua` golpea el árbol sin medalla. La lista queda en 419 recorridos obligatorios. [Informe](SUBIDA_Y_SIMULACION.md)

## Ficha de la jugadora en la Cúpula Batalla

`DomePlayerCard.lua` es nuevo y obligatorio. La lista queda en 418 recorridos obligatorios. [Informe](REVISION_ESPANOL.md#quién-habla)

## Atardecer y luz después de la mochila

`BagKeepsLight.lua` y `SunsetLight.lua` son nuevos y obligatorios. La lista queda en 417 recorridos obligatorios. [Informe](ATARDECER.md)

## Recorridos sobre la ROM española definitiva

`PersonalNameTyped.lua` es nuevo y obligatorio. La lista queda en 415 recorridos obligatorios, y todos pasan sobre la ROM española. `run.py --name` empieza la partida automática con otro nombre. [Informe](REVISION_ESPANOL.md#resultado-de-los-recorridos)

## Rival de Hoenn con nombre propio

`Companions.lua` añade los casos `variant` y `egg`, y `PW_COMP_NAME` repite cualquier caso con otro nombre. [Informe](AYUDANTES.md#versión-con-nombre-propio)

## Comienzo de la partida más suave

`test/battle/wild_scaling.c` comprueba el límite de los salvajes con todas las referencias menores de 12. Pasa 4/4. `test/battle/trainer_scaling.c` tiene una prueba más, la del primer combate contra el rival, y `make check TESTS="Trainer"` pasa 58/58. La lista de recorridos no cambia.

## Repaso de pantallas en español

`widths.py` comprueba también que las listas de premios no pisen el rótulo de las fichas. `PlayerAppearance.lua` usa la posición nueva del armario.

`DoubleBattleStress.lua`, `BattleYesNoFrames.lua` y `CatchSummaryStress.lua` dejan a un punto de subir a los Pokémon que deben subir, porque los combates salvajes dan ahora el 30 % de la experiencia. La lista de recorridos no cambia. [Informe](REVISION_ESPANOL.md)

## Nivel de los entrenadores

`test/battle/trainer_scaling.c` tiene nueve pruebas. `AdventuraTrainerScaling.lua` sigue siendo manual y añade el primer combate de la Copa de Hoenn. La lista de recorridos no cambia. [Informe](NIVEL_ENTRENADORES.md)

## Experiencia por tipo de combate y textos españoles corregidos

Los recorridos de mGBA se pueden pasar sobre la ROM española con `PW_TEXT_MAP`. `PrivateGardenCrops.lua`, `PrivateChaletServices.lua` y `PrivateChaletStats.lua` se adaptan a la casa y la parcela nuevas y pasan a ser obligatorios. La lista queda en 414 recorridos obligatorios y 41 manuales. `PlayRomNoDebugMenus.lua` es manual, porque solo vale para la ROM de jugar. [Informe](REVISION_ESPANOL.md)

## Encuentros con los ayudantes de los profesores

`Companions.lua` es obligatorio. La lista queda en 411 recorridos obligatorios y 43 manuales. [Informe](AYUDANTES.md)


## Continuidad entre regiones

`KantoBeforeJohto.lua`, `VirtualDayHours.lua` y `DailyMatchCalls.lua` son obligatorios. La lista queda en 410 recorridos obligatorios y 43 manuales. La hora de los recorridos se fija con `F.setLocalTime`, que ya cuenta el día desde las 6:00. [Informe](CONTINUIDAD.md)

## Isla Privada — Parcela ampliada

`PrivateGardenPlot.lua` es obligatorio. La lista queda en 407 recorridos obligatorios y 43 manuales. [Informe](ISLA_PRIVADA.md#parcela-ampliada)

## Isla Privada — Ruta de la isla

`PrivateIslandRoute.lua` es obligatorio. La lista queda en 406 recorridos obligatorios y 43 manuales. [Informe](ISLA_PRIVADA.md#montaña-buceo-y-cavernas)

## Isla Privada — Baño

`PrivateIslandHome.lua` cubre también el baño: 85/85 en las dos ROM. [Informe](ISLA_PRIVADA.md#baño)

## Isla Privada — Casa ampliada

`PrivateIslandHome.lua` cubre las dos plantas nuevas, la escalera, la puerta trasera y las partidas guardadas en un punto que ahora está ocupado. Los recorridos manuales del chalet y la parcela (`PrivateChalet*`, `PrivateGarden.lua`, `PrivateGardenCrops.lua`, `PrivateGardenParty.lua`) y `phase6_residential.lua` usan coordenadas de la casa anterior, así que hay que adaptarlos antes de volver a usarlos. [Informe](ISLA_PRIVADA.md#casa-ampliada)

## Isla Privada — Pozo

`PrivateGardenWell.lua` es obligatorio. La lista queda en 405 recorridos obligatorios y 43 manuales. [Informe](ISLA_PRIVADA.md#pozo-de-la-parcela)

## Isla Privada — Recorrido nuevo

`PrivateIslandHome.lua` es obligatorio y cubre los arreglos, la pesca, la puerta, los muebles, el guardado en la isla y las fachadas de día y de noche. La lista queda en 404 recorridos obligatorios y 43 manuales. [Informe](ISLA_PRIVADA.md)

## 10.8 — Obediencia entre regiones

`GlobalObedience.lua` se añade a la lista, que queda en 403 recorridos obligatorios y 43 manuales. `test/battle/capture.c` comprueba que solo las medallas de Hoenn quitan la penalización de captura. [Informe](PHASE10_8.md)

## 10.7 — Lista de recorridos y máximos de memoria

`test/overworld/cases.tsv` tiene 402 recorridos obligatorios y 43 manuales. Los manuales prueban funciones retiradas o necesitan partidas que no están en el repositorio. Con `PW_RESOURCES=1`, cada recorrido anota sus máximos de memoria, sprites, paletas y tareas. [Resultados](PHASE10_7.md)

## 10.1 — Controles de la localización

`inventory.py --verify-rom` comprueba que la ROM no contiene textos ajenos al inventario y `check.py --require 10.x` exige que cada subtarea de traducción quede sin pendientes. Los diálogos se miden con `ValidateTextWidth.py`. [Alcance y límites](PHASE10_1.md)

## 9.5 — Regresión integrada de la Fase 9

Matriz de diez suites por seis apariencias con muestreo continuo del sprite del protagonista y control de mutación, más la regresión de 9.1, 9.2 y 9.4 sobre la misma ROM y las comprobaciones estáticas. Los casos que necesitan partidas no disponibles quedan identificados como no reproducidos. [Matriz, resultados y reproducción](PHASE9_CLOSE.md)

## 9.2 — Vías de obtención y encuentros únicos

El censo enlazado exige 430 rutas, incluidos los cuatro singulares opcionales. Las comprobaciones dirigidas usan los comercios, evolución desde la bolsa, DexNav, Pokédex, encuentros de evento y Guardar y Continuar. [Resultados y reproducción](PHASE9_2.md)

## Fase 9 — Alcance tras retirar RF-34

Se retiran los casos específicos de PC remoto de la matriz vigente. En la compilación posterior, las regresiones existentes del PC convencional (`BankPC.lua`, modo `services`, 14/14) y del chalet (`PrivateChaletServices.lua`, modo `main`, 35/35) acreditan almacenamiento y banco en mGBA. Guardar y Continuar desde el chalet deja ambos slots con 14/14 sectores válidos y checksum regional coincidente. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto)

## 9.1 — Plantel, procedencia e interfaz de Pokédex

Las pruebas verifican la frontera internacional 106/107, marcas de visto y capturado, navegación Hoenn/nacional, hábitats y formas, obtención representativa y exclusión compilada de Arceus. El informe conserva por separado los diagnósticos de las suites amplias. [Censo y evidencias](PHASE9_1.md)

## 8.5 — Regresión integrada de la Fase 8

Se añade una partida de 7.9 con las cuatro competiciones, viajes, dos generaciones, recuperación y un combate ordinario tras cobrar los premios. Se documenta por separado la victoria de una ronda de Kanto con equipo legal y sin ajustes de combate. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — Regresión y validación mundial

Los recorridos del mostrador distinguen victorias aceleradas y combates sin ajustes de combate. Se comprueban las tres Ligas, los cruces, los premios, los slots y la reanudación de un Mundial guardado en la ROM anterior, además de las tres copas, el Domo y Battle Net. [Informe](PHASE8_4.md)

## 8.3 — pruebas dirigidas de copas regionales

48/48 comprobaciones mGBA de Hoenn, Johto y Kanto y 31/31 de regresión de Domo y Battle Net. Los 38 equipos enlazados pasaron la auditoría. ABI 84/84, constantes 26/26, exclusión de Arceus 18/18, y los dos slots de cada partida tienen 14/14 sectores y checksum regional válido. [Resultados y reproducción](PHASE8_3.md#validación)

## 8.2 — motor, persistencia y regresiones dirigidas

7/7 pruebas C del motor y 11/11 del banco. En mGBA se verificaron 16/16 comprobaciones del motor, 2/2 de recuperación, 23/23 del Domo convencional y 8/8 de Battle Net. ABI 84/84, constantes 26/26, Arceus 18/18 y ambos slots con 14/14 sectores. [Resultados y reproducción](PHASE8_2.md#validación)

## 8.1 — validación de Battle Net

162/162 aserciones en mGBA y 54/54 pares de tipo y tamaño en datos enlazados. Se ejercitan los tipos que faltaban, racha, nivel 100, derrotas y premios, y se verifica la conservación de Nivel 50, Little Cup y los viajes. [Matriz de resultados](PHASE8_1.md#validación)

## 7.9 — regresión integrada de la Fase 7

143/143 comprobaciones en once casos de mGBA, además de ABI 82/82, constantes 26/26, exclusión de Arceus 18/18 y ambos slots con 14/14 sectores y checksum regional válido. Las cifras de las subtareas anteriores se conservan como evidencia reutilizada. El resultado histórico de recuerdo regional 6/29 permanece sin aprobar. Sus expectativas de restauración de equipos regionales están sustituidas por el equipo global, evaluado con las puertas reales del Hub. [Matriz de resultados y reproducción](PHASE7_CLOSE.md#regresión-integrada-en-mgba)

## 7.8 — validación dirigida de guarderías y del huevo inicial

El checkpoint de guarderías pasó 221/221 comprobaciones Lua y 13/13 pruebas C. La ROM final pasó 119/119 comprobaciones Lua adicionales, con los pasos 99 y 100, PC, migración, viajes y recuperación. ABI 82/82, constantes 26/26, Arceus 18/18 y 14/14 sectores por slot. [Informe y evidencias](PHASE7_8.md#cierre-estable-y-regla-de-100-pasos)

## 7.7 — pruebas dirigidas de ahorro y premios

306/306 comprobaciones Lua y 11/11 pruebas C en mGBA. Incluyen victorias ordinarias, dobles y revanchas, exclusión de Día de Pago y ventas, PC, intereses, premios en ROM de prueba, viajes, guardado y recuperación. ABI 72/72, constantes 26/26, Arceus 18/18 y 14/14 sectores por slot. [Cierre y evidencias](PHASE7_7.md)

## 7.6 — comprobaciones de intereses

288/288 comprobaciones en mGBA, más 20/20 con el RTC deshabilitado. Incluyen el cruce al fotograma, tiempo offline, pagos, guardado, recuperación, los tres viajes regionales y las regresiones de banco, chalet, equipo, editor, cultivos y bases secretas. ABI 69/69, constantes 26/26, Arceus 18/18 y ambos slots con 14/14 sectores. [Cierre y evidencias](PHASE7_6.md)

## 7.5 — validación de la consola doméstica

129/129 comprobaciones de mGBA. Incluyen consola, PC, viajes, rollback de guardado, objeto portátil, servicios del chalet y cultivos con seis Pokémon. Se ejecutaron 11/11 comprobaciones adicionales del objeto portátil en 7.4 como comparación. ABI 67/67, constantes 26/26 y Arceus 18/18. [Cierre y evidencias](PHASE7_5.md)

## 7.4 — validación del huerto privado

El cierre estable reutiliza 192/192 comprobaciones de mGBA del candidato aprobado, más 50/50 al repetir el ciclo con el RTC desactivado. Incluyen los 28 cultivos, la coexistencia con seis Pokémon de 64 × 64, los tres viajes regionales, el cultivo convencional y la recuperación conjunta de plantas y mochila. ABI 67/67, constantes 26/26, Arceus 18/18 y ambos slots de cada recuperación con 14/14 sectores. [Resultados y comandos](PHASE7_4.md#validación-dirigida)

## 7.3 — validación de las interacciones en la parcela

El cierre reutiliza las 180/180 comprobaciones de mGBA del candidato aprobado. La validación incluye dos ejemplares idénticos, iconos asociados por ranura, animaciones en el propio sitio, los umbrales de regalo, guardados 7.2 y regresión del acompañante. [Casos y reproducción](PHASE7_3.md#validación-dirigida)

## 7.2 — validación del equipo en la parcela

El cierre reutiliza las 97/97 comprobaciones de mGBA del candidato aprobado. `PrivateGardenParty.lua` cubre composición e identidad del equipo, recursos con seis sprites grandes, movimiento, PC, eclosión, evolución y una partida propia de 7.1. `PrivateGarden.lua` acredita el recorrido, acceso por propiedad, ambos slots y retorno al chalet. Se mantiene la comprobación de regresión del acompañante fuera de la parcela. [Resultados y comandos](PHASE7_2.md#validación-dirigida-en-mgba)

## 7.1 — validación de altura y accesos

24/24 comprobaciones mGBA del recorrido, 3/3 de compatibilidad y 5/5 de recuperación del guardado. Validación estática del perímetro y las 28 posiciones con suelo ocupado. [Detalle](PHASE7_1.md#altura-de-la-fachada-y-acceso-a-los-bancales)

## 7.1 — validación de la revisión gráfica

Se repitieron 18/18 comprobaciones del recorrido en la parcela y se añadieron 3/3 de Continuar desde el candidato anterior. Los 28 emplazamientos, el pozo, los metatiles exteriores al cambio y todas las colisiones conservan su verificación. Se reutilizan el acceso restringido, la recuperación en mGBA y las 17/17 comprobaciones del chalet del primer candidato. [Detalle de la revisión](PHASE7_1.md#revisión-gráfica-del-candidato)

## 7.1 — validación dirigida

26/26 aserciones mGBA de parcela, acceso protegido y recuperación, más 17/17 de regresión del chalet. Comprobaciones de conectividad, colisiones, aislamiento del mosaico, ABI 63/63, constantes 26/26 y exclusión de Arceus 18/18. Ambos slots verifican 14/14 sectores. Las pruebas de ferri, adquisición y base secreta conservan las dependencias de la Fase 6. [Casos, evidencias y reproducción](PHASE7_1.md#resultados).

## 6.9 — regresión integrada sobre la ROM estable

| Caso nuevo | Resultado |
|---|---|
| Phase6Residential | 16/16. PC convencional y depósito, compras consecutivas, ferri gratuito, dos plantas, cama, depósito Pokémon, banco doméstico, Continue y ferri de vuelta. |
| Phase6Recovery | 5/5. Continue tras invalidar el sector bancario de la generación 16. Comprueba los datos de la generación 15 por posición, estado, contenido del equipo y de las cajas, reloj y opciones del puerto. |

Ambos casos terminaron con VERDICT PASS, case-result passed y código 0. VerifyPhase6Save verificó 14/14 sectores por slot, checksum regional y la identidad de los cuatro bloques recuperados. ABI 63/63, constantes 26/26 y Arceus 18/18. Los análisis de mapa, metatiles, scripts y puertas se ejecutaron de nuevo. Se reutilizan las 91/91 comprobaciones de 6.7 y las 178/178 de 6.8 en la misma ROM, además de casos de fases anteriores donde se conservan las dependencias. [Inventario y límites de la validación](PHASE6_CLOSE.md)

## 6.8 — validación de RF-12

| Caso en mGBA | Comprobaciones |
|---|---|
| SecretBaseTerrains | 88/88. Cuevas roja, marrón y amarilla. Daño Secreto en el repertorio, cancelaciones, PC, suelo ocupado y colisión, escritorio retirado y reutilizado, neumático y muñeco, Guardar y Continuar, acompañante. Pase del Hub y puertas reales a Johto, Kanto y Hoenn. Traslados, cierre de entradas y desmantelamiento. |
| SecretBaseMoveStress | 25/25. Cueva azul, árbol y arbusto con las 120 decoraciones originales, PC y salidas reales. Cierre del hueco y las lianas anteriores. |
| SecretBaseHousingPurchase | 26/26. Las compras de la isla y el chalet desde el puerto conservan la base ya decorada. Se vuelve a la entrada y se verifica su decoración con ambas propiedades. |
| SecretBaseDecoratedFixture | 32/32. Genera mediante interacción real la partida decorada y comprueba su carga. |
| SecretBaseChaletVisit | 6/6. Visita en ferri, entrada y salida del chalet y retorno. Conserva base, muebles, habitación del jugador, cajas, acompañante y saldos. |
| SecretBaseSlotRecovery | 1/1. La corrupción del slot reciente devuelve al jugador a la cueva roja decorada de la generación anterior con las propiedades y los saldos coherentes. |

Los seis casos dieron VERDICT PASS, case-result passed y código 0. ABI 63/63, constantes 26/26, dos slots de 14/14 sectores, checksums regionales y exclusión de Arceus 18/18. Se reutilizan las evidencias de elegibilidad por especie y forma de 5.4, compra y ferri de 6.4–6.5 y servicios domésticos de 6.7. Quedan fuera las campañas completas y la regresión general de 6.9.

## 6.7 — validación dirigida de la cama y el PC

| Caso mGBA | Comprobaciones |
|---|---|
| PrivateChaletServices | 35/35. Partida de 6.6, cancelación, curación de seis, PS, PP, estados, debilitado, acompañante, reloj y reaparición. Save/Continue tras descansar. PC con monitor encendido y apagado, depósito y retirada con registros idénticos, objetos, correo, Hall de la Fama, banco con cancelación y transferencias, y Save/Continue. |
| PrivateChaletEgg | 13/13. Huevo preparado con los indicadores originales en una copia de la partida. Se conservan su identidad y ambos indicadores al curar, repetir y continuar. |
| PrivateChaletTour | 18/18. Regresión de 6.6 desde el guardado de 6.5 con puertas animadas, pasillo, acompañante, exterior y las dos plantas. |
| StandardPCServices | 14/14. PC convencional de Hoenn con cajas, objetos, correo, banco y Hall de la Fama. |
| PrivateChaletSlotRecovery | 2/2. Al invalidar la generación 13, Continue recupera la 12 con el equipo descansado, las propiedades y los saldos anteriores. |
| PrivateChaletFerry | 9/9. Después de usar ambos servicios, salida del chalet, recorrido a pie, ferri a Calagua y viaje gratuito de vuelta. Se conservan equipo, propiedades y saldos, con los incrementos de amistad normales por caminar. |

Los seis casos dieron VERDICT PASS, case-result passed y código 0. ABI 56/56, constantes 26/26, exclusión de Arceus 18/18, checksums regionales y 14/14 sectores de cada slot. Los identificadores, las 260 elevaciones y colisiones y los gráficos aprobados pasan los controles estáticos. Se reutilizan las evidencias de las operaciones bancarias y PC regionales de 6.2 y de la compra y el transporte de 6.5.

## 6.6 — regresión dirigida de la revisión gráfica

| Prueba | Resultado |
|---|---|
| PrivateChalet | 18/18. Recorrido real desde una partida 6.5. Incluye apertura y cierre de las puertas entre plantas, orientación tras ambas transiciones, umbral sur, salida, paso del PC con acompañante y Save/Continue en ambos pisos. |
| PrivateChaletPriorInterior | 3/3. Carga de una partida de f93599a3 en la planta superior. Compara los metatiles cargados con el layout nuevo, verifica posición y datos económicos y usa la puerta animada. |
| PrivateChaletRecovery | 3/3. Deja inválida la generación 11. Continue recupera la planta baja de la generación 10 con ambos saldos y propiedades, y permite volver a subir. |
| Mapa, puertas, scripts, ABI y exclusión | Se conservan las 260 colisiones y elevaciones, los mapas y warps. Validación de metatiles y scripts sin hallazgos nuevos. ValidateDoorAnims con 415 puertas animadas operativas y 8 warps fuera de los límites de sus mapas ya presentes. ABI 56/56, constantes 26/26, exclusión de Arceus 18/18. |

Ambos slots tienen 14/14 sectores y checksums regionales válidos antes de dañar la copia reciente. Las pruebas previas de compra y ferri, banco, rechazo de entrada sin chalet y las pruebas C de propiedad se reutilizan por conservar sus dependencias. El acabado se coteja con el mapa completo de cada planta y las capturas nativas.

## 6.6 — validación dirigida del candidato interior

| Evidencia | Resultado y cobertura |
|---|---|
| `PrivateChalet` | 18/18. Entrada desde guardado propio de 6.5, salida y vueltas entre plantas, paso completo del PC, puerta trasera cerrada, mobiliario sólido, reloj, acompañante único, acceso a cama/armario/consola y Continue por piso. Se conservan banco, efectivo, equipo, PC, equipos regionales y posición de curación. |
| `PrivateChaletDenied` | 3/3. El guardado con isla y sin chalet puede pisar el solar y permanece en el exterior. |
| `PrivateChaletRecovery` | 3/3. Recupera planta baja, saldo y dos propiedades al invalidar el slot de la superior. La puerta interior sigue operativa. |
| `PrivateIslandChalet` | 23/23, regresión dirigida sobre la puerta ahora transitable. Compra por el menú real, ida y vuelta por ferri, economía, huella, día/noche y Continue. |
| Estática y ABI | `VerifyPrivateIsland.py`, límites de metatiles, scripts y desembarcos. `ValidateLandings.py` conserva el único hallazgo conocido de Ruta 26. ABI 56/56, constantes 26/26, ambos slots 14/14, Arceus excluido 18/18. |

47/47 aserciones Lua con `VERDICT`, `case-result` y salida 0. Se conservan las 5/5 pruebas C de transacción de 6.5 porque esa ruta y la API bancaria siguen iguales. No se añadieron tests C para el uso de warps originales. Se reutiliza la evidencia de Surf, Cascada y límites exteriores de las fases anteriores. Las capturas son de mGBA en los dos mapas del candidato.

## 6.5 — cobertura dirigida del candidato de chalet

| Evidencia | Resultado y cobertura |
|---|---|
| `test/private_island.c` | 5/5 grupos, veinte parametrizaciones/casos. Cuenta cerrada e inválida, Liga, isla previa, bit huérfano, precio menos una unidad, precio exacto, exceso, saldo y cartera intactos ante rechazos, compra única. Incluye los dos grupos de 6.4. |
| `PrivateIslandChalet` y `PrivateIslandChaletExact` | 23/23 cada uno. Partida de 6.4, solar vacío, compra real desde el puerto, cancelación, saldo cambiado durante la confirmación, precio exacto o saldo superior, viajes separados, solo 54 casillas modificadas, acceso por escaleras, puerta cerrada, acompañante, luz diurna y nocturna, Save/Continue y vuelta al puerto. |
| `PrivateIslandChaletRecovery` | 5/5. Continue tras invalidar el sector bancario más reciente. Restaura la isla, el saldo anterior, el solar vacío y el paso por la casilla de la futura puerta. |
| `PrivateIslandFerry` y `PrivateIslandPurchase` | 16/16 y 20/20. Isla del Sur, primera presentación y tablero desplazable de hasta nueve filas. Compra de la isla y ferri de 6.4 con el nuevo menú. |
| Estática y ABI | `VerifyPrivateIsland.py` valida colisiones, conectividad, tile IDs, posiciones gráficas disponibles y paletas de los mapas que comparten Rustboro. Scripts, límites, ABI 56/56 y constantes 26/26. Arceus excluido 18/18. |

Las 87 aserciones Lua registraron `VERDICT`, `case-result` y salida 0. Se prepararon saldos y reloj en copias desechables. Compra, recorridos, ferri y guardado se ejecutaron con entrada real. Se conservan las 61/61 comprobaciones de emplazamiento, Surf y Cascada de 6.3 porque el estado base y la navegación son los mismos. Interiores y servicios quedan fuera de esta validación.

## 6.4 — compra, embarque y persistencia de Isla Privada

| Evidencia | Resultado y cobertura |
|---|---|
| `test/private_island.c` | 2/2 grupos, diez parametrizaciones. Liga incluso con propiedad preexistente, cuenta cerrada e inválida, saldo a una unidad del precio, saldo exacto, una unidad de excedente y saldo máximo. Rechazo íntegro, segundo intento sin cobro y cartera intacta. |
| `PrivateIslandPurchase` / `PrivateIslandExact` | 20/20 cada una. Desde la partida propia de 6.2, servicio real sin billete, cancelación, cotización con saldo de hasta nueve cifras, revalidación ante saldo cambiado, compra confirmada, embarque separado, acompañante, partida guardada antes y después, regreso y repetición gratuita. |
| `PrivateIslandFresh` / `PrivateIslandRecovery` | 2/2 y 4/4. Nueva partida sin cuenta ni propiedad. Continue restaura la generación anterior al dañar el slot reciente y permite cancelar la nueva cotización. |
| `PrivateIslandFerry` | 14/14. Viaje y regreso originales de Isla del Sur, tablero de ocho filas y su cancelación, primera presentación de varios tickets en su ruta original. |
| Estática y ABI | `ValidateScripts.py` código 0, mapa aprobado y única llegada autorizada, constantes 26/26, ABI 56/56, slots 14/14 antes del daño, checksums regionales coincidentes y Arceus 18/18. |

Las 60 aserciones Lua finales tienen `VERDICT`, `case-result` y código 0. La posición inicial, Liga, estado del barco, tickets y saldos de partida se preparan en copias desechables. La compra, el embarque, el desplazamiento, la vuelta y Save/Continue se ejecutan por el flujo de juego. Se reutilizan las 61/61 comprobaciones de `PrivateIsland` para el exterior, Surf, Cascada, las cinco escaleras, el acompañante, el reloj y el retorno, dado que sus datos y rutinas siguen intactos. Se conservaron las evidencias del banco y la Carta regional de entregas anteriores. Las campañas completas, `SecretBaseTerrains`, la suite general y los máximos dinámicos globales siguen pendientes.

## 6.3 — mapa, ferri y persistencia de Isla Privada

| Evidencia sobre el rediseño aprobado | Resultado y cobertura |
|---|---|
| `VerifyPrivateIsland.py` | Numeración 6.2 conservada, comparación con `33939bc0` de 7.360 casillas, comparación adicional con `4cfb023c`, cambios restringidos a las marcas de la franja norte, prefijo de Rustboro intacto, boca sólida con `MB_NORMAL` y sin warp, 70 árboles grandes completos y 37 copas emparejadas con su base, procedencia de las piezas y paletas, uso exclusivo de los índices nuevos en la isla, colisiones y dimensiones, sitios alcanzables, ausencia de referencia de entrada, destino de Vuelo, encuentro y punto de cura. |
| `PrivateIsland` | 61/61. Carga real de 6.2, llegada instrumental, caminata, interacción con Pikachu, bicicleta, apariencia diurna y nocturna, agua animada, cinco escaleras, bosque, Surf en el estanque, el arroyo y toda la costa, ascenso y descenso por Cascada, límites oceánicos y montaña, pesca, Save/Continue, cancelación, animación de retorno y atraque en Calagua. |
| `PrivateIslandFerry` | 10/10 reutilizadas de `60e5a2b3`. Embarque denegado antes de la Liga. Tablero original con sus destinos ordinarios y cancelación. Viaje y regreso reales a Isla del Sur con el Ticket Eón preparado en copia desechable. |
| `Fly-global` | 62/62 reutilizadas de c7dee506. El rediseño no cambia las secciones, los scripts del puerto ni el selector. Selector, destinos, animaciones, guardado y viaje entre regiones por los transportes existentes. |
| Guardado y exclusión | `SavePatch.py --check -v` 26/26, `--probe` 56/56, 14/14 sectores por slot, checksums regionales coincidentes y Arceus 18/18. |

`PrivateIsland` comprobó `VERDICT`, `case-result` y código 0. Se reutilizó la prueba del ferri continental porque las tablas y los mapas de sus rutas coinciden con la revisión anterior. Se conserva la evidencia de 6.2 de ingresos, retiradas y recuperación monetaria, porque sus rutas de banco y guardado son las mismas. La prueba nueva compara la cartera, el banco, el equipo, el PC, la elección del acompañante y los datos regionales al continuar y regresar. También comprueba que la isla ignora un registro anterior de embarque a una isla legendaria. Se reutilizan las pruebas independientes de clima, ciclos largos, habilidades, encuentros y Teletransporte de entregas anteriores. Las capturas son de escenas del candidato. La entrada, Lapras, medallas, objetos, valores del reloj y saldos de prueba se prepararon en el emulador. Se conservaron los 543.210.987 ₽ bancarios y 7.123 ₽ de efectivo al guardar, continuar y volver al puerto. La comprobación de identidad antes y después del recorrido permite las variaciones normales de amistad por pasos. La comparación completa del equipo empieza al volver al muelle. El movimiento, las interacciones, el cambio de medio, el guardado y los regresos se ejecutan por sus rutas de juego.

**Revisión visual.** Se contrastó el mapa completo a 1.472 × 1.280 con 30 vistas de mGBA de 240 × 160. La comparativa muestra la variante mixta y la cueva. El paquete incluye una ampliación y dos capturas nativas del sector. La inspección visual de los puntos recorridos complementa el control estático de todo el terreno. El usuario aprobó expresamente este diseño el 13 de diciembre de 2026. Se repitió la comprobación estática al cierre y se reutilizaron las 61 aserciones de mGBA sobre la misma ROM.

**Cobertura de conectividad.** El recorrido estático parte del muelle y alcanza 1.547 casillas terrestres tras descontar al marinero. Se verifican las cinco escaleras, las elevaciones compatibles y el solar libre. El análisis separa los 12 bloques de Cascada del resto del agua y cuenta casillas de frontera y puntos de tierra adyacentes aptos por elevación y colisión.

| Zona | Agua navegable | Frontera | Casillas de tierra adyacentes |
|---|---:|---:|---:|
| Costa | 2.277 | 580 | 89 |
| Estanque oriental | 84 | 41 | 37 |
| Arroyo | 38 | 26 | 10 |
| Poza superior | 32 | 20 | 0, salida por Cascada |

La prueba Lua planifica sobre la cuadrícula cargada y ejecuta los pasos mediante cruceta. Comprueba en juego puntos representativos de la frontera y varios desembarcos. El censo completo es estático. El acompañante vuelve a seguir al jugador tras cambiar de medio. Se registraron objetos, paletas, tareas, tiles, sprites y OAM en el muelle, el bosque, la noche, Surf y Calagua.

Se conserva la comparación previa del validador de eventos con 6.2 porque los eventos no cambiaron. Se volvió a comprobar la carta con los mismos siete avisos. Los comprobadores de metatiles, terreno de bordes y scripts superaron la ejecución, con los avisos o excepciones ya inventariados. `ValidateLandings` informó el caso conocido de Ruta 26. Las meteorologías extremas, las campañas completas, `SecretBaseTerrains`, la suite general de combate, los máximos dinámicos globales y las suites heredadas sin clasificar conservan sus pendientes.

## 6.2 — banco, PC y guardados

| Ejecución | Resultado | Evidencia |
|---|---:|---|
| C, `test/bank.c` | 8/8 | Cinco grupos de 6.1 y tres nuevos de transferencias. Extremos, ambos límites, importes cero y excesivos, fondos insuficientes, datos inválidos y conservación del patrimonio. |
| `BankPC` | 34/34 | Menú real, cancelaciones, apertura gratuita, cantidades por posición, depósitos y retiradas exactos, máximo mediante SELECT, datos inválidos, cambio de límite antes de confirmar y liberación de recursos. Capturas del selector, la confirmación y los nueve dígitos. |
| `BankPCServices` | 14/14 | Filas originales antes y después de Liga, entradas y retorno de almacenamiento Pokémon, objetos, correo, menú personal, Hall de la Fama y apagado. |
| `VerifyBedroomPC` | 77/77 | Acceso al banco, altura e índices, encendido/apagado y guion de salida en los cuatro dormitorios más Johto femenino. Entrada original a Decoración en los cuartos de Hoenn. |
| `BankPCLegacy`, `BankPCClosed61` | 6/6 cada una | Apertura gratuita desde guardados cerrados escritos con las ROM de 5.9 y 6.1. La escritura de la segunda fixture se validó aparte en `BankPCWrite61` 2/2 sobre la ROM de referencia. |
| `BankPCRegional` | 39/39 | Partida nueva cerrada. Abre e ingresa en Hoenn, retira una unidad en Johto y la vuelve a ingresar en Kanto. Se usan las puertas y el pase reales con posiciones controladas dentro de cada región. Retorno y Continue en Hoenn. |
| `BankPCPersistence`, `BankPCRecovery` | 14/14 y 3/3 | Guardado tras apertura, ingreso y retirada por mando, y recuperación coherente del par de saldos. Equipo, PC, bolsa, medallas, reloj, acompañante y `teams[3]` conservados. |
| `FollowerPartyReorder` | 38/38 | Depósito y retirada originales de Pokémon, orden e identidad del acompañante, combate, clima y bicicleta. |

Las nueve ejecuciones Lua sobre la ROM final suman **231/231 aserciones**. Se reutilizan la preparación de viajes, las fixtures desechables y la evidencia de `BankFrontier` de 6.1 para el escritor de competición, cuya ruta no se modificó. La instrucción de posicionamiento de las pruebas no abre la cuenta ni efectúa las transferencias. Las operaciones jugables se hacen con menú y mando. Los diagnósticos durante el ajuste de índices, selección y capturas no se cuentan. Pendientes las pruebas completas de bases secretas, las campañas, la suite general, la clasificación heredada y los máximos dinámicos globales.

## 6.1 — cuenta interna y persistencia

| Ejecución | Resultado | Alcance |
|---|---:|---|
| C, `test/bank.c` | 5/5 | Cuenta cerrada, apertura idempotente, separación del efectivo, operaciones parametrizadas sobre los doce importes solicitados, créditos y débitos íntegros, rechazo seguro de palabras inválidas y conversión a nueve cifras. |
| C, `test/save.c` | 8/8 | Regresión de tamaños, rechazo de formatos fuera del contrato, sectores malformados y recarga de datos de Pokémon. |
| Lua, `BankPersistence` | 15/15 | Continue de un archivo escrito durante 5.9. Tres guardados consecutivos con cuenta abierta a 0, 50.000.000 y 999.999.999. Comprueba alternancia, equipo y PC, efectivo e inventario, medallas, región, `teams[3]`, acumulador de reloj y acompañante. |
| Lua, `BankRecovery` | 3/3 | Un byte alterado en la palabra bancaria del sector 0 del slot reciente invalida su checksum. Continue lee el slot anterior con 50.000.000 y conserva efectivo y acompañante. |
| Lua, `BankRegional` | 40/40 | Cuenta cerrada en partida nueva. Tras preparar un saldo, usa las puertas y el pase reales en Johto, Kanto y Hoenn, con guardado y Continue en Ciudad Portual. |
| Lua, `BankFrontier` | 14/14 | Guarda y continúa una pausa real con equipo temporal en la Sierpe Batalla. El saldo preparado tras el guardado de entrada solo puede recuperarse desde el nuevo slot de pausa. Después restaura el equipo y conserva el acompañante. |

Los casos Lua instrumentan únicamente el registro bancario para preparar su estado y ejercitan los guardados y Continue reales. Los resultados acreditan la ruta de persistencia y el banco interno. Se excluyeron un intento C diagnóstico que agotó tiempo en un segundo guardado de competición dentro del arnés y una primera ejecución regional cuyo nombre de salida no coincidía con el solicitado. La ruta de competición definitiva se comprobó con los guiones reales de la Sierpe sobre la ROM de cierre. Se reutilizaron la fixture propia y el resultado de 5.9 como entrada de compatibilidad; los casos Lua de 6.1 se ejecutaron sobre el candidato nuevo. No se repitieron campañas completas, suite general ni suites de base secreta.

## 5.9 — regresión integrada sobre la ROM de 5.8

| Escenario | Caso y resultado | Evidencia nueva o repetida |
|---|---|---|
| A, exploración terrestre | `FollowerInteractions` 47/47, incluidos A y D. `AdventuraBikes` 82/82. | Elección del sexto Pokémon desde el submenú, caminar, correr, dialogar con A, acelerar en 16/8/4/4 fotogramas, pasar a saltos Acro, desmontar y recuperar al elegido. Abra usa Teletransporte y Pikachu conserva su posición y datos. La segunda suite repite restricciones y maniobras de los tres objetos. |
| B, exploración acuática | `WaterFieldMoves-final` 77/77. | Bicicleta a Surf con Lapras mientras Pikachu está oculto, regreso a tierra y diálogo con Pikachu. Diez ciclos de recuperación de sprites, tiles y paletas, Cascada en las tres regiones y Buceo con reemergencia desde el agua. Las Cascadas y la zona de Buceo usan puntos de partida controlados independientes del muelle de Surf. |
| C, viajes y Vuelo | `Fly-global` 62/62. | Ferri y puertas del hub ejecutados desde el perfil post-Liga de prueba. Aterrizajes con Pluma en Johto y Kanto, cartas locales, rechazo de destino no descubierto, validación final de medalla, reanudación en Kanto y retorno a Hoenn. Se añadió A tras cada aterrizaje extranjero y comprobación de las identidades del equipo. Las pruebas del umbral de Abedul y otros destinos bloqueados se reutilizan. |
| D, persistencia y recompensas | `FollowerInteractions` 47/47, compartido con A. | Reordenar mediante Cambio con la oportunidad ya cargada por pasos, regalo real desde el quinto puesto, un solo objeto, agotamiento, Save/Continue, mismo individuo, un solo acompañante visible y comienzo conservador del intervalo. Se repiten conversación, caricia, sustituto, límites de bolsa y clima. |
| Contexto y partida nueva | `FollowerContext` 13/13 y `FollowerInteractionsFresh` 5/5. | Regresiones repetidas de orientación cuando coinciden terrenos, salud, amistades límite y conversación inicial sin regalo gratuito. |
| Tapices giratorios | `SpinTileFollowerMenu` 14/14. | Prueba heredada recuperada. Se mantiene la apertura de Start en el fotograma de llegada a (1,4) con movimiento copiable 3. Se cierra directamente o tras entrar y salir de la Tarjeta de Entrenador. En ambos casos avanzó el reloj, se recuperaron controles y el acompañante reapareció junto al jugador. |
| Daño Secreto | `secret` 6/6. | Se repitió la creación real en una entrada de cueva desde el submenú sin MT ni movimiento aprendido. |

Las ocho ejecuciones del candidato de cierre registran **306/306 aserciones**. Son aserciones de escenario, con comprobaciones repetidas. El caso A/D se cuenta una vez. No hubo ejecución C nueva de jugabilidad. Se reutilizan las pruebas C ligadas a los módulos sin cambios y se volvió a comprobar la ABI ARM.

**Diagnóstico del tapiz.** En 5.5 y 5.6 la ruta de preparación falló en (20,5). El recluta Rocket del B2F está en (20,6), tiene alcance 2 y su batalla abre el guion en ese punto. La copia de prueba propia continúa en campo y marca su derrota con la bandera normal de Kanto (0x6400 + 1359 − 1096). Se recorren después la ruta y los tapices reales. La adaptación se limita a la fixture y preserva los dos casos de apertura y todas sus expectativas. La corrección es de preparación; los mapas, guiones y controles conservan su comportamiento.

**Procedencia de las cifras históricas.** 5.1 a 5.8 registraron respectivamente 236, 306, 190, 320, 380, 338, 245 y 53 aserciones Lua de cierre. Se contrastaron los casos con la ROM de cada versión, incluyendo los resultados finales de C (5.4 a 5.8: 15, 20, 6, 2 y 3). En 5.4 el intento de 18 de `JohtoHeadbuttTrees` comparte ROM con el cierre, pero la evidencia final de ese caso usa 15 aserciones tras corregir la preparación. Las regresiones históricas repetidas y los controles en candidatos anteriores conservan su procedencia y quedan fuera de las cifras de 5.9.

Se conservan las evidencias de `FollowerPartyReorder`, `FollowerBattle`, las competiciones temporales, `MauvilleGymFollowerBarrier`, `EggHatchBike`, `JohtoBadgeFieldMoves`, `JohtoHeadbuttTrees`, `JohtoWhirlpool` y el progreso de `AdventuraRegionalReturn`. No se acredita la suite heredada `SecretBaseTerrains`: un intento previo de 5.4 conserva 9/26 y asumía una fila fija de Daño Secreto anterior al repertorio completo. En 5.9 se acredita solo la creación dirigida de una base. Quedan pendientes sus decoraciones, mudanzas y el resto de las 42 suites heredadas sin clasificar, las campañas completas, la suite general de combate y los máximos dinámicos globales.

## 5.8 — validación de RF-23

| Prueba | Resultado | Evidencia |
|---|---:|---|
| Auditoría reproducible | Aprobada | Once emociones en los siete valores de amistad exigidos, once grupos, seis índices especiales, 32 entradas condicionales y 13 listas de textos alternativos. |
| C de regalos | 3/3 | Dos casos de 5.7 repetidos en el mismo binario de prueba y uno nuevo de 8.192 oportunidades con amistad 191 y semilla fija. Tolerancia mayor de cuatro desviaciones estándar alrededor de la media por baya y reventa verificada. |
| Lua `FollowerContext` | 13/13 | Entrada A con dos terrenos simultáneos, dirección del diálogo seleccionado, caricias reservadas y entusiastas, datos intactos, poca salud y parálisis. |
| Lua `FollowerInteractions` / `FollowerInteractionsFresh` | 35/35 y 5/5 | Regresión de la entrada de diálogo cambiada. Incluye sustituto, estado de veneno, regiones, clima, regalo, límites de inventario, contadores y Save/Continue. |

La prueba regional dirigida modifica solo dos metatiles en memoria de la copia de prueba y los restaura. El caso fallaba sobre 5.7. Las pruebas nuevas de frecuencias C acreditan la uniformidad del catálogo, y los casos Lua acreditan que las respuestas aparecen. Las conversaciones manuales no se emplean para estimar probabilidades.

Se conserva la evidencia de 5.6 y 5.7 sobre identidad con PID/OT coincidentes, equipos temporales y sus guardados, obstáculos, Vuelo, habilidades acuáticas, bicicletas, desplazamientos regionales y eclosión, porque sus rutas permanecen intactas. La exclusión de regalos en equipos temporales y Antídoto se comprobaron por código. Quedan fuera del alcance dirigido las campañas completas, la suite general, `SpinTileFollowerMenu`, los máximos dinámicos globales y la clasificación de las 42 suites heredadas.

## 5.7 — validación dirigida de interacción natural

| Grupo | Resultado | Cobertura |
|---|---:|---|
| C, `follower_interaction.c` | 2/2 | Saturación, consumo y fronteras de amistad. Mil oportunidades por cada amistad 0, 80, 81, 170, 171 y 255, con semilla fija y tolerancias del orden de cuatro desviaciones estándar. |
| Lua, `FollowerInteractions` | 35/35 | A real, caricia y textos variados, identidad del sexto integrante, cambio desde menú, sustituto consciente, conservación de bytes, 128 pasos efectivos, acierto y fallo, bolsa llena y pila máxima, recarga y Continue. Interacción en las tres regiones en posiciones controladas, interior con NPC, lluvia, nieve, veneno, bicicleta y contadores de pasos. |
| Lua, `FollowerInteractionsFresh` | 5/5 | Nuevo archivo, aparición e interacción con el elegido y comienzo sin regalos gratuitos con el huevo inicial presente. |
| Lua, regresión dirigida | 205/205 | `FollowerPartyReorder` 38/38, `WaterFieldMoves` 72/72, `MauvilleGymFollowerBarrier` 22/22, `EggHatchBike` 15/15 y `Fly-global` 58/58, sobre la ROM de cierre. |

Se acreditan **245/245 aserciones Lua** en siete ejecuciones. Las pruebas de comparación de especies idénticas, PID/OT coincidentes, evolución, contextos de competición y guardados anteriores se apoyan además en la evidencia de 5.6. La cobertura de acciones incluye el menú original de elección, bicicletas, habilidades acuáticas, viaje efectivo en ferri/hub y Vuelo. Son muestras de campo y regresión. Las campañas completas, la suite general de combate, SpinTileFollowerMenu y las otras suites heredadas siguen pendientes. Las comprobaciones de identidad para todas las combinaciones y diálogos se limitan a las rutas originales compartidas y los casos representativos.

## 5.6 — validación dirigida de la elección del acompañante, 2026-12-07

| Validación y procedencia | Resultado | Evidencia |
|---|---:|---|
| C, `follower_choice.c` | 6/6 | Pruebas nuevas de seis posiciones, elegibilidad, ausencia de integrantes conscientes, colisión PID/OT, compactación, guardado de plantilla temporal, cambio real de forma con Meteorito y mote, y consulta gráfica segura. |
| Lua, `FollowerPartyReorder` y `FollowerBattle` | 38/38 y 4/4 | Ampliación dirigida de la prueba de menú, intercambio, gemelos, PC, Save/Continue y recuperación en Centro Pokémon. Desplazamiento, recursos, tamaño, Vulpix de Alola, lluvia, nieve y bicicleta. Se añade un combate real en que el elegido se debilita por retroceso y su aliado le sustituye en el campo. |
| Lua, `FollowerPriorLoad` | 2/2 | Carga de una copia desechable escrita por 5.5 con Latias elegida desde el menú. La preparación `FollowerPriorWrite` hizo 4/4 sobre la ROM de 5.5. |
| Lua, `FrontierFollowerChoice`, `PikeFollowerChoice` y `BugContestPartyLock` | 19/19, 25/25 y 10/10 | Pruebas reutilizadas de Arena y Fábrica con batalla y retirada, Sierpe con reto terminado y pausa/Continue/retirada, y Concurso de Bichos con elección intacta al volver a la plantilla real. |
| Lua, `EvolutionMashStress` | 16/16 | Caso dirigido de Piedra Trueno desde Bolsa, no consume una piedra en un huevo y conserva los datos de identidad del Raichu elegido. |
| Lua, `Fly-global` y `AdventuraRegionalReturn` | 58/58 y 35/35 | Pruebas de 5.5 y regionales repetidas. Ahora `Fly-global` también selecciona a un acompañante distinto del usuario de Vuelo. Ida y regreso por ferri y hub, esperas y escenas regionales, persistencia en Kanto y exclusión del huevo en el menú. |
| Lua, `MauvilleGymFollowerBarrier`, `WaterFieldMoves` y `AdventuraFieldAbilities` | 22/22, 72/72 y 37/37 | Regresiones dirigidas de dos ciclos de barreras con colisión, Surf/Cascada/Buceo con acompañante en las tres regiones y repertorio/Continue de 5.4. |

Los veredictos de las doce ejecuciones del candidato final suman **338/338 aserciones Lua**. El recuento incluye aserciones de regresión repetidas. La partida de 5.5 se preparó en una ejecución aparte. El diagnóstico heredado `SpinTileFollowerMenu`, con arranque adaptado localmente, quedó en 1/3 en ambos binarios. La ruta de preparación se detiene en (20,5) antes de llegar al tapiz, por lo que queda pendiente y fuera de la cobertura aprobada.

Se reutilizan pruebas de 5.1–5.5 para monturas retiradas, controles y sprites de las tres bicicletas, el resto de habilidades y medallas, transiciones de Buscapelea y eclosión. La lógica de temporización, clima, contadores, obstáculos y generación de encuentros conserva sus rutas. Guardería, liberación, intercambios, fusiones, sustituciones argumentales, Isla Sete y demás equipos temporales se inspeccionaron según sus rutas compartidas. Las pruebas nuevas no sustituyen campañas completas, la suite general de combate, el inventario de suites heredadas ni máximos dinámicos globales.

## 5.5 — validación de medallas regionales y Vuelo, 2026-12-06

| Grupo | Resultado | Evidencia |
|---|---:|---|
| C, `field_move.c` | 8/8 | Cuatro pruebas de compatibilidad de 5.4 más cuatro casos nuevos. Siete MO locales por tres regiones, medallas equivocadas y exactas, nueve combinaciones de Vuelo, habilidades libres, alcance de las dos acciones de Johto y contextos de mapas con campaña residual. |
| C, `regional_centers.c` | 12/12 | Once regresiones de entrega y seguridad más un caso nuevo. Ciudad Orquídea reconoce Vuelo por una medalla de otra región si el equipo propuesto puede usarlo. Se conservan las comprobaciones de medalla, herramientas, Ligas y escenas. |
| Lua nuevos, `Fly-global` y `Fly-existing` | 59/59 | 51/51 desde archivo nuevo y 8/8 desde uno guardado por 5.4. Rechazo inicial y ante otra medalla, comprobación al confirmar, uso real en las tres cartas, ferri, dos llegadas, descubrimiento real en Ciudad Cerezo, aterrizajes, dos regresos al hub y retorno a Hoenn. Continue en Kanto verifica la medalla de Hoenn y las dos series de ocho medallas extranjeras vacías. |
| Lua, cartas y restricciones de Vuelo | 91/91 | Hoenn 48/48, Johto 11/11, Kanto 20/20, Frente Batalla 12/12. Se vuelven a ejercer descubrimiento, cancelación, Isla del Sur, Islas Sete, Safari, interiores y condiciones de retorno del Frente. |
| Lua, medallas y obstáculos | 125/125 | `JohtoBadgeFieldMoves` 22/22, `JohtoHeadbuttTrees` 15/15, `JohtoWhirlpool` 16/16 y `WaterFieldMoves` 72/72. |
| Lua, viajes y repertorio | 105/105 | `HoennInternational` 33/33 con Abedul, Liga y frontera 106/107 especies, `AdventuraRegionalReturn` 35/35 y `AdventuraFieldAbilities` 37/37. |

Las 13 ejecuciones Lua sobre la ROM final pasaron con `VERDICT`, `case-result` y código 0. Se prepararon las medallas y los requisitos de viaje en copias desechables. La travesía parte del ferri real, usa a los encargados de las puertas del hub y ejecuta las escenas de llegada. La posición para probar el guía de Ciudad Cerezo se preparó dentro de Johto. Se recorrió a pie su disparador original. La prueba de partida 5.4 usa un origen controlado en Kanto y conserva las banderas del guardado anterior.

Se reutiliza la evidencia de 5.4 de Excavar, Teletransporte, Dulce Aroma, Treparrocas, Daño Secreto y Despejar. El código de sus efectos conserva su base y la prueba unitaria de 5.5 confirma que esas acciones carecen de medalla. Sus aserciones previas quedan fuera de las 380 ejecutadas. Siguen pendientes las campañas completas, la suite general de combate, los máximos dinámicos globales y las 42 suites heredadas sin clasificar.

## 5.4 — validación dirigida de habilidades de campo, 2026-12-06

| Grupo | Resultado | Evidencia |
|---|---:|---|
| C, `test/field_move.c` | 4/4 | Formas, compatibilidad de las vías originales, excepciones aditivas, 18 entradas distintas, Esquema, exclusión de huevos y vacíos, PS y PP a cero. |
| C, `test/regional_centers.c` | 11/11 | Equipo propuesto y ruta de destino, medalla original y rechazo del atajo con herramienta. |
| Lua, `AdventuraFieldAbilities` | 98/98 | Repertorio 27/27 en partida nueva y 37/37 en partida propia con Continue y transferencias. Treparrocas 5/5, Despejar 6/6, Excavar 6/6, Teletransporte 6/6, Dulce Aroma 5/5 y Daño Secreto 6/6. |
| Lua, obstáculos y medallas | 125/125 | `JohtoBadgeFieldMoves` 22/22, `JohtoHeadbuttTrees` 15/15, `JohtoWhirlpool` 16/16 y `WaterFieldMoves` 72/72. |
| Lua, regresiones de Vuelo e inventario | 97/97 | Vuelo en Hoenn 48/48, Johto 11/11 y Kanto 20/20. Enseñanza efectiva con MT reutilizables 18/18. |

Los 16 casos Lua pasaron sobre el artefacto final, con `VERDICT`, `case-result` y códigos 0. La cifra de 320 corresponde a aserciones y agrupa comprobaciones repetidas de preparación, control y retorno. Las pruebas usan el menú y los efectos reales con partidas desechables. `AUDIT.md` detalla la evidencia de cada habilidad. Los intentos intermedios de ajuste de fixtures se conservan localmente y quedan fuera del recuento final.

Las rutas de conservación de Destello, Fuerza, Torbellino y demás barreras se revisaron sin alterar scripts de progresión. Se ejecutaron solo los grupos de campo, guardado e inventario indicados. Siguen pendientes las campañas completas, la suite general de combate, los máximos dinámicos globales y las 42 suites heredadas sin clasificar.

Las cuatro suites de obstáculos y agua sumaron otras **125/125 aserciones** al ejecutar sus entradas de partida nueva. Son regresiones repetidas con preparación distinta.

## 5.3 — validación dirigida de Vuelo, 2026-12-06

| Ejecución | Aserciones | Evidencia |
|---|---:|---|
| `Fly-hoenn` | 48/48 | Descubrimiento, N/S de Colosalia, Frente Batalla, Isla del Sur reservada, ruta ordinaria, icono obsoleto tras revocar una bandera en la copia, cancelación, interiores y Safari, vuelo desde bicicleta, clima, equipo/HP/PC/inventario/dinero, medalla, reloj y Continue. |
| `Fly-fresh` | 26/26 | Partida nueva de Hoenn con requisitos de Vuelo preparados en emulador, selección y viaje real a Pueblo Villa Raíz. |
| `Fly-johto` y `Fly-kanto` | 11/11 y 20/20 | Pueblo Primavera, Pueblo Paleta y ambas Mesetas Añil. Rechazo de Segunda Isla sin visita y aterrizaje tras prepararla como descubierta en la copia. |
| `Fly-shared` | 12/12 | Rechazo de salida del Frente al continente sin autorización y salida original a Hoenn con la autorización y los requisitos completos. |
| `Fly-offers` | 9/9 | Se obtuvo una solicitud real en Ruta 102 y expiró al aterrizar en otro mapa. La carga se conservó. |
| `JohtoFlyTeleport` | 31/31 | Regresión de Teletransporte y Vuelo real al acceso exterior del Centro de Azalea. |
| `HoennInternational` | 33/33 | Apertura de Abedul mediante Liga y 107 capturas, ferri real al hub y Continue. Se corrigió la prueba de identidad para validar las subestructuras cifradas con la permutación de cada Pokémon. |

Las ocho ejecuciones pasaron **190/190 aserciones** sobre el candidato final con `VERDICT`, `case-result`, código 0 y hash coincidente. `VerifyFlyDestinations.py` comprobó **50/50** puntos en sus cartas y metatiles libres. Las pruebas usaron el selector mediante pulsaciones y observaron ambas tareas originales de animación, con copias descartables para preparar requisitos. Las cartas de Islas 4–5 y 6–7 se comprobaron por datos. El viaje general entre cartas queda fuera del alcance acreditado. Siguen pendientes las campañas completas, la suite general de combate, los máximos dinámicos globales y las 42 suites heredadas sin clasificar.

## 5.2 — validación dirigida de bicicletas, 2026-12-06

| Ejecución sobre 5.2 | Aserciones | Evidencia |
|---|---:|---|
| `AdventuraBikes` | 82/82 | Los tres objetos aceleran a 16, 8, 4 y 4 fotogramas entre casillas sucesivas, como la Mach de 5.1. Caballito fijo y en movimiento, saltos, pendientes Mach y Acro, raíles, salto lateral, frenado, gráficos, acompañante y avance de carga por casilla. |
| `Bikes-regional` | 48/48 | Gráficos masculino y femenino y música de las tres regiones, acciones por Bolsa y Select, entrada y salida de la tienda de Goldenrod con restricción de montaje, paso real por el carril de Hoenn, guardado y Continue. |
| `Bikes-legacy` | 3/3 | Continue de un guardado escrito por 5.1 con los tres IDs originales, equipo y atajo Mach. La bicicleta registrada hace un caballito en 5.2. |
| `CyclingRoadAnyBike` y `CyclingRoadSaveContinue` | 10/10 y 19/19 | Entrada real de Kanto, montaje por guion, rechazo sin bicicleta o de desmontar, descenso y frenado, Save/Continue y salida por Hub Pass. |
| `BikeShopsAcrossRegions` | 18/18 | Entrega e intercambio de Rydel y comprobación de unicidad en la tienda de Goldenrod. |
| `SurfFromBike` y `EggHatchBike` | 53/53 y 15/15 | Transición a Surf desde bicicleta con el acompañante, y eclosión real iniciada por un paso en bici en una partida nueva. |
| `AdventuraRegionalReturn`, `WildScaling-OWE` y `NoFreeFlight-Fresh` | 35/35, 9/9 y 14/14 | Viajes regionales y progreso, encuentro visible con Repelente y combate, juego nuevo sin Sky Charm y usos originales de Select. |

Las 11 ejecuciones suman **306/306 aserciones** de 5.2. Se verificaron `VERDICT`, `case-result`, código 0 y hash del candidato. Aparte, la referencia `Bikes-baseline` y la preparación `Bikes-legacy-write` registraron **6/6 y 3/3 en 5.1**. Las pruebas estáticas incluyeron el contrato ARM del guardado y la exclusión de Arceus 18/18. Las rutas de tiempo y clima se revisaron estáticamente. Continúan pendientes las 42 suites heredadas sin clasificar, las campañas completas, la suite general de combate y los máximos dinámicos globales.

## 5.1 — regresión dirigida de exploración, 2026-12-06

| Ejecución en el candidato 5.1 | Aserciones | Evidencia |
|---|---:|---|
| `NoFreeFlight-Fresh` | 14/14 | Partida nueva con el huevo original, acceso al antiguo NPC con la medalla y MO exigidas por el guion anterior, ausencia de entrega, paseo, carrera y movimiento real en Mach y Acro. |
| `NoFreeFlight-Legacy` | 14/14 | Continue de un guardado real de 4.6 con Sky Charm, comprobación del bolsillo y de Cancelar como acción, limpieza selectiva de atajos, rechazo de Select, paseo y nuevo Save/Continue con equipo, medalla e inventario conservados. |
| `WaterFieldMoves` | 72/72 | Surf tradicional, diez ciclos de salida y regreso del acompañante, Cascada en las tres regiones, Buceo, reemergencia y rechazo en superficie inválida. |
| `JohtoFlyTeleport` | 31/31 | Teletransporte al último centro, Vuelo tradicional con selección real de Azalea y aterrizaje, puertas y recorridos de Johto. |
| `HoennInternational` | 33/33 | Autorización argumental de Abedul, rechazo anterior al umbral, ferri real al hub y Save/Continue. |
| `AdventuraRegionalReturn` | 35/35 | Entradas y salidas, viajes efectivos entre regiones, progreso y equipo/PC globales con Continue. |
| `VsSeeker-charge` | 14/14 | Pasos 99/100, saturación, carga en las tres regiones y preservación mediante Continue. |
| `AdventuraEggHatch` | 14/14 | Eclosión por pasos del huevo especial y conservación de Latios. |
| `WildScaling-OWE` | 9/9 | Repelente y encuentro visible real. Conserva especie y nivel del objeto al contacto e inicio de combate. |

Se verificaron los **236/236** resultados con `VERDICT`, `case-result` y código 0, vinculados a la ROM candidata. Aparte, `NoFreeFlight-LegacyWrite` obtuvo **6/6** sobre la ROM de 4.6. Comprobó despegue, aterrizaje y guardado anterior antes de transferir una copia desechable. Se comprobó estáticamente la retirada de las rutas exclusivas, la permanencia de las restricciones de mapas, la estructura del guardado y la exclusión de Arceus 18/18. Reloj, clima y Teletransporte conservan sus rutas. Teletransporte se ejercitó también en emulador.

Los ocho escenarios exclusivos de vuelo libre conservan su historial en `adventura-4.6-stable`. El inventario global de pruebas arrastra suites antiguas sin clasificar desde 4.6. Se usaron ejecuciones directas auditadas y continúa pendiente la validación del inventario completo. Los escenarios no recorren las campañas completas, la suite general de combate ni los máximos dinámicos globales.

## 4.6 — consolidación y regresión dirigida de la Fase 4, 2026-12-06

| Subtarea | C | Lua | Procedencia de la evidencia |
|---|---:|---:|---|
| 4.1 | 17/17 | 32/32 | EXP 16 y objeto Repartir Exp 1. Partida nueva y Continue con 16 aserciones cada una. |
| 4.2 | 40/40 | 147/147 | C específicos 4, control de entrenadores 20 y EXP repetida 16. Lua escalado 70 y regresiones de inicio 45 y EXP 32. |
| 4.3 | 24/24 | 209/209 | C salvajes 4 y regresión 20. Lua salvajes 62 y 147 regresiones que incluyen los casos de 4.2. |
| 4.4 | 8/8 | 76/76 | Casos de inventario y unicidad. Lua de enseñanza, compra y venta, PC y casino. |
| 4.5 | 24/24 | 230/230 | C Buscapelea 4 y regresión 20 sobre el motor final. Lua Buscapelea 222 y Match Call 8 sobre la ROM final. |

Se cotejaron los resúmenes C y los estados finales disponibles. Cada resultado Lua de la tabla tiene `VERDICT`, `case-result`, resultado estructurado y sello `.PASS` concordantes con el MD5 del paquete publicado para su subtarea. `NativeRunner.py` solo marca un caso como aprobado después de la salida 0 del emulador. Se excluyeron los candidatos de diagnóstico y se conservaron los totales históricos por separado. Los casos C de EXP y escalado y las reejecuciones Lua entre fases se solapan.

**Ejecutado en 4.6 sobre la ROM final de 4.5.** Se reutilizaron guiones existentes. Pasaron 9 ejecuciones Lua con **123/123 aserciones**, `VERDICT`, `case-result` y código 0.

| Ejecución | Aserciones | Riesgo cubierto |
|---|---:|---|
| WildScaling-grass, -owe, -dexnav y -legendary | 7/7, 9/9, 8/8 y 6/6 | Paso o interacción de campo, Repelente, nivel visible conservado al entrar en combate y Rayquaza. |
| ReusableTm-teach y -storage | 18/18 y 10/10 | Entregas repetidas, enseñanza, incompatibilidad, MO, consumibles, bolsa, PC y Continue. |
| AdventuraEggHatch | 14/14 | Eclosión original de Latios por movimiento y conservación de sus datos. |
| AdventuraExperienceContinue | 16/16 | Guardado propio anterior, EXP real a ×1 y ×2, persistencia de la opción y exclusiones. |
| AdventuraRegionalReturn | 35/35 | Acceso y retorno de las tres regiones, equipo y PC globales, y progreso regional tras Save/Continue. |

Un intento con `GlobalTeamTravel` terminó antes de preparar el escenario porque el script antiguo espera arrancar en el hub y la partida nueva vigente arranca en Hoenn. Se conservó su `case-result` fallido y se usó `AdventuraRegionalReturn`, preparado para el inicio vigente. El intento antiguo queda fuera de las 123 aserciones.

**Reutilizado o revisado por código.** En 4.6 no se reejecutaron grupos C. Se reutilizaron los resultados de entrenador y EXP del motor final de 4.5, su rechazo del Buscapelea en las Ligas y sus combates y cargas reales. Se conservaron los ensayos estadísticos de salvajes, los métodos sin cambios, la economía de MT y las modalidades de nivel fijo de sus candidatos originales. Se comparó el orden de pasos del Buscapelea y la eclosión y se comprobó la ausencia de cambios en las secuencias de Liga desde 4.4. No se reprodujeron regresiones materiales.

El análisis de guardado y exclusión de Arceus consta en `BUILD.md`. Campañas completas, suite general de combate y máximos dinámicos globales pendientes.

## 4.5 — RF-17 en el candidato final, 2026-12-06

- C **4/4** del Buscapelea. Recarga, saturación y transición, exclusión de las salas y pasillos de las tres Ligas, desbloqueo por medallas y última variante de Ben. La prueba Bernoulli usa 8.192 pares con semilla fija. Cada pareja esperada tiene frecuencia media de 2.048 y tolerancia de ±240, aproximadamente seis desviaciones típicas binomiales.
- C **20/20** de regresión dirigida. Escalado de entrenadores 4/4 y EXP 16/16, que comprueba el 100/75 y los ajustes individuales. Lua también mide las cantidades reales en los combates. En el caso de Steven, el participante sube de nivel antes que el observador y cambia el ajuste individual. Los niveles rivales permanecen fijos durante la pelea.
- Lua **222/222** del Buscapelea. Partida nueva 2/2, carga y Continue 14/14, Hoenn y siguiente variante 24/24, Kanto 15/15, última variante de Ben en dos revanchas 24/24, cueva 14/14, Johto 14/14, Roxanne 15/15, Lorelei 15/15, Koga 15/15, dobles y deduplicación 14/14, Wally 15/15, Steven 14/14, rechazo durante Liga 8/8, entrega original en Ciudad Carmín 6/6 y vida útil de solicitudes 13/13. Se condujeron el objeto, los pasos, el combate y el guardado reales. Las fixtures preparan requisitos de acceso, equipos del jugador y semillas.
- Lua **8/8** de Match Call. Roxanne y Calvin continúan atendiendo en PokéNav. Los bytes antiguos permanecen disponibles para lectura de guardado y carecen de efecto sobre las solicitudes y el aviso de disponibilidad.

Todas las ejecuciones finales aceptadas produjeron `VERDICT`, `case-result` y código 0. `SavePatch.py --check` devolvió 0. La exclusión de Arceus confirmó 18/18 entradas deshabilitadas. Campañas completas, suite general y máximos dinámicos globales siguen pendientes.

## 4.4 — máquinas técnicas reutilizables y RF-33, 2026-12-06

- **C 8/8** en `test/bag.c`. Se reutilizaron los casos de inventario. El caso de objetos únicos incluye entrega repetida, alta directa de varias unidades, posesión en el PC, retirada y conservación de las MO y objetos ordinarios.
- **Lua 76/76**. Enseñanza 18/18, compra y venta en Lilycove 10/10, PC 10/10, compras de casino 25/25 y posesión en el PC ante esos mismos casinos 13/13. Se condujeron los menús reales. La fixture usa el comando de eventos para retirar Semilladora antes de volver a enseñarla y para preparar la copia antigua del PC. Se verificaron `VERDICT`, `case-result` y códigos de salida.
- La ROM base de 4.3 reprodujo dos copias de Semilladora al ejecutar las entregas originales de Ruta 104 y Bugsy. El mismo recorrido dejó una copia en 4.4. La prueba de partida propia anterior usa una copia desechable y guarda antes de probar Continue.

Las pruebas de combate de 4.1–4.3 conservan su evidencia previa. Siguen pendientes las campañas completas, la suite general de combate y los máximos dinámicos globales. La Colina Desafío se revisó por código.

## 4.3 — nivel de Pokémon salvajes y RF-21, 2026-12-06

- **C 4/4 de RF-21.** Media redondeada y exclusiones del equipo, 19 especies o formas muestreadas para cada referencia de 1 a 100, tablas de nivel completas y truncadas, alternativa de nivel único, porcentajes de especie, fallback de mapas, rutas de instalación, Repelente y Señuelo. El ensayo usa cuatro escenarios de 24.000 sorteos con semillas fijas. Evalúa cada frecuencia frente a la esperanza, con tolerancia de seis veces la raíz de la esperanza más margen de redondeo. La causa matemática de la exactitud es el sorteo uniforme por rechazo, independientemente de las tolerancias empíricas.
- **Lua 62/62 de RF-21.** Hierba 7/7, cueva 7/7, Surf 8/8, pesca 7/7, visible con Repelente 9/9, enjambre visible 10/10, DexNav 8/8 y Rayquaza 6/6. Se observaron niveles efectivos en combates reales. Las fixtures preparan el equipo, mapa, posición y datos del enjambre. Los niveles se generan en el motor y se leen al aparecer y al comenzar el combate. La captura del HUD de DexNav muestra a Zigzagoon de nivel 12 y el combate registra nivel 12.
- **Regresiones dirigidas.** C escalado de entrenadores 4/4 y EXP 16/16. Lua entrenadores 70/70, rescate inicial de Abedul a nivel 2 y nuevo guardado/Continue 45/45, EXP nueva 16/16 y desde partida propia anterior con Save/Continue 16/16. Arceus y sus 17 formas siguen deshabilitados en la ROM de juego. Validación de guardado y hashes en `BUILD.md`.

Los casos de C y Lua tienen código de salida 0. Se verificaron `VERDICT` y `case-result` en cada ejecución Lua aceptada. Golpe Roca, Safari, Parque Nacional, Feebas específico y las rutas salvajes especiales del Frente se inspeccionaron estáticamente. Siguen pendientes las campañas completas, la suite general de combate y los máximos dinámicos globales.

## 4.2 — dificultad única y niveles de entrenadores, 2026-12-06

- **C 4/4** específicos. Se probaron 512 muestras para cada N de 1–100 y 3.072 pares consecutivos a N=50, con semillas fijas. Los extremos se alcanzaron en cada intervalo y las 225 combinaciones ordenadas de 43–57 aparecieron. También se probaron equipo, PC, huevo y huecos, mayor nivel debilitado, referencia cero, reducción de una especie evolucionada, conservación de MT e ítem, sustitución de un movimiento por nivel y recálculo de PS.
- **C de regresión 36/36.** Control de entrenadores 20/20 y EXP 16/16. Los casos con variantes sintéticas de test mantienen su configuración aislada.
- **Lua 70/70** en encuentros reales con equipos desechables. Calvin, rival de Ruta 103, Roxanne, Tate y Liza, dos entrenadores, Sidney y Wallace, revancha de Roxanne con su IA, simulador de líder, Battle Net abierto y fijo, Battle Tower abierto y fijo. Se verificaron opciones, variables de partidas antiguas, rechazo con equipo sin nivel válido, nuevos sorteos, especie, orden, PS y estabilidad de la reserva durante una subida real a nivel 51. Los niveles adversarios los produjo el juego.
- **Lua 77/77** adicionales. Rescate original de Abedul y Continue 45/45, con Zigzagoon salvaje a nivel 2. EXP de partida nueva y Continue con ×2, 16/16 cada uno. Guardado v16/AMND y exclusión de Arceus comprobados.
- **Límites:** se probaron rutas representativas y accesos por script, no campañas completas, todos los entrenadores, todos los formatos del Frente Batalla ni enlace. Los datos de movimientos comprueban restricciones conocidas de nivel y vías aprendibles. Los movimientos ya escritos en equipos antiguos sin historial en el learnset vigente se conservan para respetar regalos, transferencias y estrategias diseñadas.

## 4.1 — experiencia y persistencia, 2026-12-06

- **C 17/17 en total**, con 16/16 en `test/battle/exp.c` y 1/1 del objeto Repartir Exp. Lectura de la EXP ganada por cada receptor: un participante y cinco observadores, tamaños uno y seis, bit antiguo y objeto, cambio en combate de entrenador, dos participantes en dobles, exclusión de vacíos, debilitados y nivel 100, EV aplicables, cuatro tasas, truncado y mínimo, escalado por nivel, Huevo Suerte e intercambio, crecimiento y movimientos, captura, Transformación y excepción del concurso de bichos. La prueba C del objeto confirma que se admiten varias copias (**1/1**).
- **Lua 16/16** partida nueva y **16/16** Continue de una partida propia anterior v16/AMND. Equipos equivalentes midieron **65/48** a ×1 y **129/96** a ×2 después de guardar desde el menú y reiniciar. El huevo y el registro en PC quedaron intactos. Un Caterpie observador subió a nivel 7 y evolucionó a Metapod. Ambos casos produjeron `VERDICT` y `case-result` aprobados. Las pruebas prepararon los equipos y el encuentro, y ejecutaron el combate y el guardado reales.
- **Formato y exclusión:** `SavePatch.py --check` código 0, fixture v16 con hash original, cinco PASS en comprobación estática de Arceus. Las suites generales, campañas completas y máximos dinámicos quedan fuera de esta ejecución.

## 3.3 — consolidación y cierre de Fase 3, 2026-12-06

La verificación de integridad de `phase3-3-integrity.log` pasó: hashes ROM/ELF/mapa coincidentes; sin diferencias funcionales desde 3.1; nueve `VERDICT` y `case-result` de 3.1, **149/149**; cinco PASS de 3.2 y **18/18** entradas de Arceus/formas deshabilitadas. 3.3 no ejecutó nuevas pruebas funcionales porque la ROM es la misma y no se detectó una carencia material. RF-01 y RF-02 se cierran **en alcance dirigido**, sin atribuirles regresión integral. Pendientes: campañas completas, suite general de combate, máximos dinámicos globales, examen exhaustivo de menús y revisión transversal de Arceus al incorporar futuros generadores, torneos, textos o código externo. La frecuencia variocolor no fue medida estadísticamente.



## 3.2 — validación dirigida de exclusión, 2026-12-05

`python3 tools/verify_arceus_exclusion.py`: código 0 y cinco comprobaciones PASS en `phase3-2-exclusion-check.log`. Confirma `P_FAMILY_ARCEUS=FALSE` en configuración de juego, `TEST=0` predeterminado, hash ROM/símbolos coincidente, 18/18 entradas de Arceus y formas sin HP ni número nacional en la ROM, especies de control habilitadas y ausencia de referencias directas en datos de mapas, entrenadores, Frente Batalla y encuentros. Inspección de rutas Pokédex, generador y objetos en `AUDIT.md`. No se ejecutó prueba dinámica ni suite general: ningún código funcional cambió y no se encontró acceso normal que requiriese reproducción. En 3.3 y tras importaciones, traducciones o nuevos pools/torneos, repetir la verificación y revisar narración accesible; campañas completas siguen pendientes de estabilización.



## 3.1 — pruebas dirigidas vigentes, 2026-12-05

ROM y comandos en `BUILD.md`. Partida nueva masculino Latios 10/10, femenino Latias 11/11; primer combate e inicial Hoenn, Save/Continue 44/44; eclosión original Latios 14/14 y Latias 15/15; huevo ordinario 15/15; introducción masculina/femenina 17/17 y 20/20; partida propia v16 anterior sin huevo retroactivo 3/3. **149/149** aserciones efectivas, `VERDICT` y `case-result` aprobados. Se aceleró solo la fixture en memoria para eclosionar; no se alteraron ciclos en la ROM. Comprobación estadística de variocolor, recorridos completos y regresión global no realizados.

## 2.4 — resultados dirigidos y pendientes de estabilización, 2026-12-05

Sobre ROM `aaaab2af…3faf33dd445`: `AdventuraWeatherCombat.lua` pasó normal 10/10, sol 12/12, lluvia 10/10, granizo 10/10, entrenador 8/8 y clima de script 10/10. Comprueba clima de combate real, retorno al campo, cruce 20 min y recursos muestreados. Los ocho filtros C pasaron 28/28: daño Fuego/Agua, daño residual e inmunidad de granizo, Cloud Nine, ausencia de bono defensivo de nieve bajo granizo, Danza Lluvia, Aviso Nieve, Sequía, Llovizna, duración y nieve de otros orígenes. Ver logs y comandos de `BUILD.md`. Filtro inicial sin casos encontrado: no cuenta. El servicio temporal, probabilidades, climas de mapa, Save/Continue y visuales 2.1–2.3 conservan evidencia previa; no se repitieron.

Pendientes de estabilización: suite general de combate, campañas completas, combinaciones exhaustivas de combates especiales y máximos dinámicos globales. No atribuir a los casos C aislados la comprobación de todas las rutas del overworld, ni a las muestras del primer menú los picos de animaciones.

## 2.3 — validación dirigida, 2026-12-05

Final ROM `83630801…81314`: `AdventuraWeather` 31/31 (20/30 min, estabilidad, mapas, interiores/cueva, cuatro efectos, Save/Continue); `AdventuraWeatherPriority` 14/14 (script, climas fijos/especiales, semillas por región); `AdventuraWeatherDistribution` 6/6 (1.000 días y noches: día 592/162/148/98, noche 712/0/195/93 en normal/sol/lluvia/nieve); `AdventuraWeatherRollover` 10/10; `AdventuraWeatherResources` 24/24; `AdventuraWeatherScene` 7/7 (diferimiento y aplicación al liberar control); `AdventuraWeatherBattle` 12/12 (combate salvaje y retorno). Regresión visual 2.2 22/22 sobre ROM final. Log, bundle, comandos y capturas en `BUILD.md` y `PROJECT_STATUS.md`. En 2.4 validar efectos climáticos en combate, incluidas reglas nieve/granizo, sin declararlos probados aquí. Suite general y picos dinámicos globales pendientes.

## 2.2 — resultado dirigido, 2026-12-05

`AdventuraVisualCycle.lua`: 22/22 PASS, capturas de Johto día/noche, casa/cueva, Kanto/Hoenn, Continue. `AdventuraVisualBattle.lua`: 11/11 PASS, cruce 20 min durante combate salvaje y actualización al volver al campo. `AdventuraTimeScene.lua` 4/4 de 2.1 acredita escena no interrumpida. Sin inspección frame a frame exhaustiva de todas las escenas. Logs y reproducción en `BUILD.md` y `PROJECT_STATUS.md`.

El límite de 65.536 días sin eventos quedó cubierto por `AdventuraTimeDaily` **27/27**: transición ordinaria, 65535→65536, salto completo y superior, ciclos heredados, no duplicación y Save/Continue. Migraciones v16 propia previa/WIP, slot anterior, ABI y presupuesto: resultados y logs en `BUILD.md`. La lista de “pendiente imprescindible” inferior pertenece al checkpoint WIP de 2026-12-04 y está resuelta; no se declaran campañas completas, suite general ni memoria dinámica global.
## 2.1 — pruebas dirigidas y cierre, 2026-12-05

ABI 53/53, `SavePatch --check`, build incremental, partida nueva, fixture propia v16 anterior, fixture rica, guardado/Continue, ausencia de avance offline, independencia del RTC, límites 20/30 min, combate, escena inicial, continuidad entre tres regiones, reajustes sucesivos 998→620, día 65535→0, no repetición del evento diario y conservación de slot anterior íntegro tras corrupción reciente: aprobados en los casos y ROM identificados en `BUILD.md`. La transición del TM semanal ya reclamado se probó con fixture propia desechable. El contador visible conserva el ciclo; el día u64 debe emplearse para consumidores nuevos. Los registros heredados `VAR_DAYS` y temporizadores de fans/TM son vistas u16 modulares; verificar cualquier consumidor nuevo con su propio marcador antes de conceder recompensas. Cultivos conservan minuto real jugado; banco, torneos, clima y paletas nuevas quedan fuera de 2.1. No se probaron campañas completas, suite general de combate ni picos dinámicos globales.

**Pendiente del checkpoint WIP, resuelto el 2026-12-05:** fixture de 65.536 días virtuales sin `DoTimeBasedEvents`, corrección del registro diario en u32 y repetición de ABI, build, guardar/Continue y recuperación afectados. Ver `PROJECT_STATUS.md`.

## Histórico — plan previo de 2.1

## 2.1 — pruebas pendientes; ninguna ejecutada

Antes de aceptar el servicio: ABI y fixture propia v16 anterior; fuente independiente del RTC, 30 min/día, día 20 y noche 10, fronteras exactas, continuidad regional, combate y escenas, guardado/Continue sin avance offline, reajuste 998→620 y múltiples reajustes, no duplicación diaria, consumidores heredados de horas visibles, eventos diferidos a contexto seguro, límite de desbordamiento y memoria estática. Usar fixtures de tiempo controladas; no esperar horas reales. No se han ejecutado build ni pruebas 2.1. Mantener evidencia de Fase 1 sin repetirla.

## Estado vigente de 1.4 — cierre dirigido, 2026-12-04

Los siete casos existentes suman **161/161** en la ROM anterior al texto final del tour. El cambio exclusivamente textual se compiló y se comprobó con `AdventuraTourClosing.lua` **13/13**, `VERDICT` y `case-result` aprobados, más captura legible del texto Johto/Kanto y liberación del control. Ver `BUILD.md` para hashes, comandos y logs. No repetir los siete casos si no cambia su código. El regalo posterior de inicial Johto por Abedul usa `VAR_DEX_UPGRADE_JOHTO_STARTER_STATE` tras la mejora de Pokédex, separado del flujo inicial de Elm. Probar ambas oportunidades juntas durante estabilización de campañas; no bloquea la continuidad inicial comprobada ni autoriza retirar regalos. Centros/whiteout 57/57 son evidencia conservada de 1.2. Permanecen pendientes recorridos completos de campañas, suite general de combate y picos dinámicos globales.

## 27. Validación

## Histórico — 1.4 antes del último build

En la ROM 1.4 anterior al último texto del tour: entrada 11/11; Johto/Elm/Mr. Pokémon/Silver 31/31; Kanto/Oak/rival 21/21; capacidad, cancelación, PC lleno, regalo único y Continue Johto 26/26 y Kanto 24/24; retornos/casas/progreso/Continue 35/35; tren magnético 13/13. Casos, logs y precondiciones exactas en `BUILD.md`. La elección regional se hizo mediante profesores y scripts originales; las fixtures no marcaron como superados los sucesos comprobados. Regalos en equipo de un miembro y equipo de seis con PC lleno/reintento están cubiertos; no se recorrieron campañas completas. El solapamiento con el regalo Johto posterior de Abedul permanece sin prueba integral.

Pendiente antes de aceptar 1.4: compilar el cambio posterior de `RegionHub_Text_TourClosing`, comprobar su diálogo y revisar regresiones estrictamente afectadas. Reutilizar resultados 1.2 de centros/whiteout y 1.3 de desbloqueo internacional cuando el código afectado no cambió; no contarlos como nuevos ensayos de 1.4. Campañas completas, suite de combate y picos dinámicos globales siguen fuera de la prueba dirigida. No declarar aprobadas las verificaciones pendientes.


## 1.3 — ejecución dirigida y pendientes de regresión

Resultados finales: C internacional 4/4 (checkpoint previo), masculino hasta Norman 17/17 (previo), femenino hasta Norman 20/20, inicial/primer combate/guardado/Continue 44/44, Abedul/ferri/persistencia 33/33 y cierre de bypass del Frente Batalla 5/5. `HoennInternational.lua` prueba 107 sin Liga, Liga+106, Liga+107, ferry bloqueado y habilitado, flag y equipo tras Continue antes/después de viajar. `HoennStarter.lua` recorre escenas reales, no solo banderas. Ver logs y comandos en `BUILD.md`. Las pruebas de nombres y apariencias ampliadas, recorridos completos de campañas, rutas alternativas postgame exhaustivas, suite de combate y picos dinámicos no se declaran superadas. En 1.4 validar entradas conectadas de Kanto/Johto y viaje desde hub sin eludir la progresión; conservar los resultados 1.3 salvo modificación que los invalide.

## 1.2 — validación dirigida completada

ROM propia de 1.2: C `test/global_team.c` 4/4; Lua `GlobalTeamTravel.lua` 65/65; `GlobalTeamCenters.lua` 57/57; `GlobalTeamOpenings.lua` 12/12. Se probaron seis sentidos regionales, cancelación, equipo 1/6, debilitado, huevo, correo, PC lleno, orden/censo, guardado/Continue, centros y retornos seguros. Whiteout: combate real con derrota forzada en la fixture; reaparición en centro de Johto, identidad individual y cajas conservadas, guardado/Continue posterior. Entradas originales: llegada a cada región y conservación inmediata del equipo/PC; **no** elección de inicial ni recorrido completo de introducciones. Estas escenas corresponden a 1.3/1.4. Logs/comandos en `BUILD.md`; no repetir sin cambio relevante.

## 1.2 — ejecución dirigida en Ubuntu nativo (checkpoint histórico)

`test/global_team.c`: 4/4 PASS (seis con debilitado/huevo/correo, uno con PC lleno, preview/hub). `GlobalTeamTravel.lua`: 65/65 PASS en ROM 1.2 (los seis sentidos entre Hoenn/Johto/Kanto, cancelación real, orden/censo, guardar/Continue y PC 420/420). Pendiente: whiteout real tras derrota, centros visitados e introducciones originales. El reinicio tras viaje no guardado pasó; la escritura interrumpida de partidas propias ya se cubrió en 1.1 y no se repitió. No ejecutar pruebas de formatos Pokémon World. Logs y comandos en `BUILD.md`.


## 1.2 — plan inicial (histórico; estado vigente arriba)

No se ejecutó ninguna prueba dinámica de 1.2. Tras build válido: adaptar `test/regional_travel.c` al equipo global; probar tres regiones en ambos sentidos, cancelación, equipo 1/6, debilitados, huevos, objetos/correo, PC lleno, orden y datos de Pokémon, censo global, guardado/Continue/reinicio, cortes, progreso regional, centros y reaparición. Usar solo fixtures propias v16. Las pruebas históricas de recuperación regional no son criterio del nuevo comportamiento.


# Estado vigente de guardado 1.1 — 2026-12-03

La subtarea 1.1 está completada por aprobación del usuario. La prueba dirigida `test/save.c` pasó 8/8; persistencia con objetos, correo e identidad regional no triviales pasó 13/13; el resto de pruebas dirigidas y evidencia se conserva en `BUILD.md`. Las filas inferiores que reclaman una fixture v14 auténtica o migración v14→v15 son históricas y **no forman parte del plan activo**. La fixture v14 auténtica no se probó. En futuras fases, validar únicamente creación, integridad, rechazo seguro y evolución de partidas propias v16/`AMND` y posteriores. No repetir pruebas ya superadas sin cambios que las afecten.


Pruebas automatizadas y manuales, con semillas reproducibles y logs/códigos de salida. Fase 0: caracterizar motor original, compilar y validar campañas, guardado y recursos; registrar diferencias respecto a v3.3 como no implementadas, no como regresiones nuevas. No ejecutar casos de funcionalidades inexistentes ni declararlos superados. No repetir pruebas exitosas sin razón.

Para fases de implementación, comprobar:

- Inicio Hoenn único; Liga y umbral del 50 % capturado; bloqueo antes de ambas condiciones, enlace Abedul/ferri, continuidad Johto/Kanto, tres campañas completas, iniciales disponibles, datos globales intactos y guardado/carga durante transiciones.
- Huevo único directo al equipo inicial, eclosión original sin regla de 100 pasos, IV/EV, naturaleza Seria, amistad 191 tras eclosión, shiny natural y huevos normales; Arceus pendiente de 3.2.
- Experiencia, multiplicadores, dificultad única sin selector ni desactivación; entrenadores 85–115 % del máximo del equipo, huevos/vacíos excluidos y debilitados incluidos; ejemplos N=5,50,80,100, equipo desequilibrado y equipo con huevos, sorteos independientes y límites 1–100. Salvajes: media aritmética y tabla original intacta; validar límites evolutivos, redistribución, semillas, sumas de probabilidades y movimientos legales.
- Todas las habilidades de campo según aprendizaje y excepciones, medallas cuando procedan, PP intacto, contexto; bicicleta universal, animaciones, no monturas ni vuelo libre; no saltos de historia.
- Acompañante, interacciones, amistad, colisiones y seis apariencias; Buscapelea 100 pasos, 50 % independiente, carga consumida aunque no acepte nadie, revanchas ilimitadas contra todos los derrotados; equipos originales o variantes progresivas existentes, niveles recalculados y no repetir eventos únicos.
- Isla y chalet: desbloqueo tras Liga, 50.000.000 ₽ cada compra, orden, atomicidad, no duplicación; chalet amueblado desde construcción sin catálogo, cama, PC, consola, parcela, base secreta; seis representaciones del equipo sin almacenamiento independiente, cambios de equipo y transiciones, bayas persistentes.
- Banco virtual global desde PC sin oficinas: apertura, 25 % ahorro, depósito/retirada, límites, 2 % compuesto diario, redondeo y RTC según decisiones; protección contra overflow, doble abono y pérdida de premios; pagos directos.
- Editor IV/EV gratuito e ilimitado, límites reales, recalcular sin alterar otros datos; guardería y huevos ordinarios y MT reutilizables.
- Día/noche, clima fijo y aleatorio, 60/15/15/10 de día y 70/0/20/10 de noche, estabilidad al cargar, combate climático; interiores/scripts protegidos, no estaciones ni cambios de hábitat.
- Battle Net indefinido y legal, equipos completos existentes, semillas reproducibles, equipos nivel 100; torneos regionales 8 y mundial 32, desbloqueos, 10.000.000 ₽ regional y 30.000.000 ₽ mundial, depósito íntegro y límites diarios sin doble pago; cuadro de nombres y resultados NPC aleatorios reproducibles, cargar equipos solo para combates del jugador.
- Pokédex original, colección en solitario, recuperación de legendarios, traducción integral, ausencia de Arceus, regresiones de campañas, memoria ROM/EWRAM/IWRAM y picos dinámicos de heap/pila/VRAM/OAM, capacidad y guardado de partidas nuevas y versiones propias cuando sea viable; no exigir migración desde Pokémon World.

Probar avances/retrocesos y ausencia de RTC, guardar/cargar, integridad de partidas, ausencia de duplicación de dinero, Pokémon, huevos, objetos o propiedades. Nunca usar guardados del usuario en pruebas destructivas.



## Matriz técnica complementaria v3.3 (propuesta de pruebas, no resultados)

| Grupo | Casos mínimos por fases autorizadas | Puerta de aceptación |
|---|---|---|
| Partida propia/guardado, RF-03/04/26/31/32 | Partida nueva, viaje, PC lleno, huevos, guardado/Continue, dos slots, corte de escritura y evolución entre versiones propias | Integridad sin pérdida/duplicación, rechazo seguro de formato incompatible; fixtures desechables |
| Progresión, RF-03/04/19 | Hoenn como origen; Liga y Pokédex capturada a 49/50 %; Johto/Kanto sin nuevas familias; tres campañas completas | Acceso solo con ambas condiciones, equipo íntegro y progreso separado |
| Combate, RF-07–10/16/17/21 | Huevo/debilitado/espacio vacío; semillas y límites 85–115 %; media salvaje intacta; revanchas, Battle Net y suite de combate | Niveles y equipos legales, sorteos por Pokémon, sin premios únicos duplicados; `Front anims work` no queda implícitamente aprobada |
| Exploración, RF-05/06/20/22/23 | Bici, vuelo tradicional, habilidades compatibles y seguidor | Sin vuelo libre/monturas, sin saltos de script ni bloqueo de equipo |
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

## 1.1 — prueba de payload y reproducción de fixture (2026-12-03)

`SavePayloadPersistence.lua` pasó 13/13 en una copia desechable del bundle ya validado. La base inmutable `phase1-1-fixtures/regional-storage-base-v16.raw.sav` es la flash de 131 072 B del caso `RegionalTravelStorage-0czf_hfj`, SHA-256 `160d9d93eb4d5f7815a77b865e913b88a66a8c06485761cb716608016862fd0c`. La variante `own-v16-items-mail-id.raw.sav` tiene SHA-256 `69e2c05f3bff5401b04671ad9b6dac84ffd320730a81bf81a89927624140e853`. Se reproduce sobre una **copia** de la base con `SavePatch.Save`: fijar `pcItems[0]` en offset SB1 `0x4A0` a `(ITEM_POTION=28,7)`; `bag.items[0]` en `0x6F8` a `(28,9 XOR low16(encryptionKey))`; `mail[0].words[0]=1` en `0x2FE4`, `species=113` en `0x2FE4+0x1E`, `itemId=200` en `0x2FE4+0x20`; llamar `writeback()` y guardar `flash`. La variante conserva los 422 registros de Pokémon, incluido un huevo, creados por la prueba regional; no es una partida personal. La fixture original no se modifica.

El caso comprueba valores no nulos, guarda por el menú real, reinicia el emulador, entra por Continue y compara PC, cantidad descifrada en bolsa, correo, bytes del equipo e identidades regionales de equipo/cajas. El postflight inspecciona el nuevo slot de flash y sus checksums. Los 13 casos pasaron; el intento previo 11/13 no emitió un guardado. La prueba dirigida `make check TESTS=test/save.c` se interrumpió antes de ejecutar casos; sin veredicto. Objetos y logs conservados. Fixture v14 auténtica pendiente; ver `SAVE_COMPATIBILITY.md` para propuesta de aceptación.

## 1.1 — filtro `test/save.c` concluido

Los ocho casos de `test/save.c` pasaron con código 0 en `phase1-1-test-save-resume.log`; nombres y resultados individuales en `BUILD.md`. La fixture v14 auténtica sigue ausente y su limitación requiere decisión del usuario. No repetir el filtro sin cambio técnico.
