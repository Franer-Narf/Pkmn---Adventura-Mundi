## 2.5 · Dos ranuras de v16 a v17

La ola 3B mantiene v17 y 131.072 B de memoria de guardado. `CompetitionSave` ocupa 24 B en `SaveBlock2 + 0xF3C`. La Mundial conserva el índice 3. Sinnoh usa el 4 y el bit `0x10` de cada máscara de intentos y premios. Los 149 equipos alternativos comparten la marca de su entrenador original.

`VerifySinnohMigration.py` trabaja con una copia de `own-v16-items-mail-id.raw.sav` y prepara entradas de Pokédex y una MT para evitar comparaciones vacías. La ROM histórica `ecb5a409` carga y guarda primero, pues ya incluía la actualización de amistad para obediencia. A partir de esa referencia se comparan los seis miembros del equipo, el almacenamiento, los objetos y cantidades descifrados, las MT, el dinero, las medallas de las tres regiones y las entradas vistas y capturadas.

La ROM v17 guarda y reinicia dos veces. Se verifican ambas ranuras, los sectores y la suma regional. El progreso nuevo comienza a cero. La palabra de compensación y el bolsillo de MT migrado se comprueban aparte. La ROM v16 desactiva Continuar por versión posterior (motivo 2) y conserva la memoria completa, excluido el reloj del emulador. La prueba de progreso posterior es `SinnohPersistence.lua`. [Procedimiento](BUILD.md#ola-3b-de-sinnoh).

## 2.5 · Oratorio en la parcela

El guardado v17 no cambia. Una partida guardada en las casillas que ahora ocupa el oratorio continúa delante de la puerta de la casa. Probado con tres partidas creadas en una versión anterior. Sin comprobar con una partida real. [Informe y pruebas](ISLA_PRIVADA.md#oratorio)

## 2.5 · Obediencia desde la primera charla con el padre

El guardado v17 no cambia. Se lee `VAR_PETALBURG_GYM_STATE`, que ya guardaban las partidas anteriores. [Informe y pruebas](OBEDIENCIA.md)

## 2.5 · Regio: desniveles, casa y barco

El guardado v17 no cambia de tamaño ni de posiciones. Se usa la marca `0xDEC`, que estaba libre. Los cinco mapas nuevos van al final de su grupo y de la lista de diseños. Con 17 partidas creadas en la versión anterior dentro de la isla, la casa, la parcela y el mar, todas continúan en una casilla válida. Sin comprobar con una partida real. [Informe y pruebas](ISLA_PRIVADA.md#versión-25-desniveles-casa-de-siete-estancias-y-barco)

## 2.5 · Regalos y Pokémon fijos de la versión con nombre propio

El guardado v17 no cambia de tamaño ni de posiciones. Se usan ocho marcas que estaban libres, de `0x38` a `0x3F`. En una partida anterior valen cero: no hay regalos iniciales, y la llamada del museo llega si ya se tiene la Medalla Dinamo. Sin comprobar con una partida real de la v16. [Informe y pruebas](REGALOS_Y_EQUIPOS.md).

## 2.5 · Ari, Regio, experiencia y niveles salvajes

Se mantiene la versión 17 y la carga de v16. La propiedad, el chalet, el viaje, la opción y la experiencia acumulada sobreviven a la recarga. La espera de Regio solo vive en EWRAM. Con una copia de la partida v16, guardar y continuar dejó 14 de 14 sectores válidos en cada ranura y la suma regional correcta. [Informe y pruebas](AJUSTES_2_5.md).

## Sinnoh: espacio propio en la partida (versión 2.5)

El guardado pasa a la versión 17. `SaveBlock1` crece 372 B al final, hasta 15.124 B, y nada anterior se mueve. Las partidas v16/AMND cargan sin conversión: en cuatro partidas de prueba solo cambia el número de versión, y Sinnoh empieza a cero. La versión anterior del juego rechaza una partida v17 con el aviso de que es más nueva y no la modifica. Falta probar la partida real de Franer. [Guía](SINNOH.md)

## Boda con cualquier ayudante

El guardado v16/AMND no cambia de tamaño ni de posiciones. Usa los dos mismos bits de `0x409D` que la boda anterior. Las partidas que ya tenían pareja pueden llegar a la boda, y las que ya estaban casadas siguen igual. [Informe](AYUDANTES.md#boda-con-cualquier-ayudante)

## Obediencia según la amistad

El guardado v16/AMND no cambia de tamaño ni de posiciones. El bit 5 de `0x92` en SaveBlock2, que estaba libre y vale cero en las partidas anteriores, indica que los Pokémon con menos de 100 de amistad ya subieron a 100. [Informe](OBEDIENCIA.md)

## El juego termina en la 4.ª generación

El guardado v16/AMND no cambia de tamaño ni de posiciones, porque `P_GEN_9_POKEMON` sigue encendido. Franer descarta adaptar las partidas anteriores: si una guarda un Pokémon retirado, el juego puede detenerse al enseñarlo. [Informe](CUARTA_GENERACION.md)

## Isla y casa mejoradas tras la prueba

El guardado v16/AMND no cambia. En la isla no se cierra ninguna casilla. Una partida guardada en la casa donde ahora hay un mueble continúa en la entrada de esa planta. [Informe](ISLA_PRIVADA.md#mejoras-tras-la-rom-de-prueba)

## Boda de «censurado» y «censurada»

El guardado v16/AMND no cambia de tamaño ni de posiciones. Dos bits libres de `0x409D` guardan que la petición está lista y que están casados. En una partida anterior valen cero. La iglesia es el último mapa de su grupo y nunca se guarda la partida dentro. [Informe](AYUDANTES.md#boda-de-censurado-y-censurada)

## Pagar con efectivo y banco

El guardado v16/AMND no cambia. Se conservan el efectivo y el saldo. [Informe](BANCO.md)

## Banco activo desde el inicio

El guardado v16/AMND no cambia. Una partida anterior sin cuenta la recibe abierta y vacía al continuar, y conserva su efectivo. El bit 30 de `bankAccount`, que quitaba el ahorro automático, se ignora. Una partida de la v1.4 sigue cargando en la v1.3. [Informe](BANCO.md)

## Colores de los montañeros

El guardado v16/AMND no cambia. [Informe](MONTANEROS.md)

## Golpe Cabeza en Hoenn y Kanto

El guardado v16/AMND no cambia. Los árboles responden también en las partidas empezadas. [Informe](GOLPE_CABEZA.md)

## Dificultad de líderes y entrenadores

El guardado v16/AMND no cambia. [Informe](DIFICULTAD.md)

## Subida de nivel, Golpe Cabeza y simulación

El guardado v16/AMND no cambia. La marca `FLAG_GET_HEADBUTT` se sigue activando igual, pero Golpe Cabeza ya no la consulta. [Informe](SUBIDA_Y_SIMULACION.md)

## Rival de Hoenn con nombre propio

El guardado v16/AMND no cambia y no se usan variables ni marcas. Una partida anterior con uno de los dos nombres cambia al cargarla. El huevo solo se recibe si el primer combate de la Ruta 103 estaba pendiente. [Informe](AYUDANTES.md#versión-con-nombre-propio)

## Nivel de los entrenadores

El guardado v16/AMND no cambia. El nivel se calcula al empezar cada combate y no se guarda. [Informe](NIVEL_ENTRENADORES.md)

## 2.5 · Más encuentros y diálogos con los ayudantes

El guardado v16/AMND no cambia. Se usa una variable más, `0x40B8`, que estaba libre y vale cero en las partidas anteriores: la pareja, la etapa y las conversaciones ya oídas se conservan, y las nuevas empiezan desde el principio. El encuentro que ya tenía fecha la mantiene. Los nueve mapas y el huerto de la casa, con un personaje más, reciben su plantilla al continuar. [Informe](AYUDANTES.md#más-encuentros-y-diálogos-en-la-25)

## Encuentros con los ayudantes de los profesores

El guardado v16/AMND no cambia. Se usan cuatro variables y ocho marcas que estaban libres y valen cero en las partidas anteriores. Una partida guardada en un mapa que ahora tiene un personaje más recibe su plantilla al continuar. Una partida que ya ganó la Liga de Hoenn tiene su primer encuentro a los dos días del juego, y encuentra las escenas de Pueblo Paleta y Pueblo Primavera en su próxima visita. Las dos plantas del chalet ganan un objeto cada una, con la misma protección. [Informe](AYUDANTES.md)

## Continuidad entre regiones

El guardado v16/AMND no cambia. La recomendación de Oak usa la marca `0xDE3`, que estaba libre y vale cero en las partidas anteriores. Una partida que ya había entrado en Johto conserva el acceso sin ella. La hora que se ve avanza seis horas al actualizar, y el tiempo jugado no se toca. [Informe](CONTINUIDAD.md)

## Isla Privada — Plantas de la parcela

El guardado v16/AMND no cambia. Cada bancal conserva sus plantas en el mismo orden. Si una partida se guardó donde ahora hay un árbol o un bancal, al continuar empieza junto a la puerta. [Informe](ISLA_PRIVADA.md#parcela-ampliada)

## Isla Privada — Árboles cortados y objetos de la isla

El guardado v16/AMND no cambia. El árbol nuevo es el último de la tabla de obstáculos, así que los árboles y rocas que ya se habían quitado en una partida anterior siguen quitados. La montaña nueva no ocupa ninguna casilla por la que antes se pudiera andar. Jirachi y el árbol aparecen también en las partidas guardadas en la isla. [Informe](ISLA_PRIVADA.md#montaña-buceo-y-cavernas)

## Isla Privada — Partidas guardadas dentro de la casa

El guardado v16/AMND no cambia. Si una partida anterior se guardó en un punto que ahora ocupa un muro o un mueble, al continuar empieza en la entrada de esa misma planta. [Informe](ISLA_PRIVADA.md#casa-ampliada)

## Isla Privada — Variable del pozo

El pozo usa la variable `0x40BB`, que estaba libre y vale cero en las partidas anteriores. El guardado v16/AMND conserva su tamaño y sus posiciones. [Informe](ISLA_PRIVADA.md#pozo-de-la-parcela)

## Isla Privada — Terreno al continuar

Sin cambios en el guardado v16/AMND de 131.072 B. Al continuar una partida guardada en la isla se usa el terreno de la ROM en lugar de la copia guardada, para que los arreglos se apliquen a las partidas anteriores. [Informe](ISLA_PRIVADA.md)

## 10.8 — Sin cambios de formato

El guardado sigue en v16/AMND, de 131.072 B. La nueva regla de obediencia se aplica también a las partidas ya empezadas. [Informe](PHASE10_8.md)

## 10.7 — Nuevo nombre del archivo de guardado

Sin cambios en el guardado v16/AMND de 131.072 B. El emulador busca la partida por el nombre de la ROM, así que hay que cambiar una vez `pokemonworld.sav` por `adventuramundi.sav` y `pokemonworld-es.sav` por `adventuramundi-es.sav`. Se repitió el paso de una partida entre las dos ROM, en los dos sentidos, con el mismo resultado. [Resultado](PHASE10_7.md#comprobaciones)

## 10.6 — Nombres con Ñ y tildes

Sin cambios en el guardado v16/AMND de 131.072 B. El teclado español escribe Ñ, Ü y vocales con tilde con códigos que la ROM inglesa ya sabe mostrar. Se repitió el paso de una partida entre las dos ROM, en los dos sentidos, con el mismo resultado. [Resultado](PHASE10_6.md#teclado)

## 10.5 — Partidas entre las dos ROM

Sin cambios en el guardado v16/AMND de 131.072 B. Se repitió el paso de una partida entre las dos ROM, en los dos sentidos, con el mismo resultado. Una partida que ya estuviera detenida en Pueblo Primavera continúa al entrar y salir de un edificio. [Resultado](PHASE10_5.md#comprobaciones)

## 10.4 — Partidas entre las dos ROM

Sin cambios en el guardado v16/AMND de 131.072 B. Se repitió el paso de una partida entre las dos ROM, en los dos sentidos, con el mismo resultado. [Resultado](PHASE10_4.md#comprobaciones)

## 10.3 — Partidas entre las dos ROM

Sin cambios en el guardado v16/AMND de 131.072 B. Se repitió el paso de una partida entre las dos ROM, en los dos sentidos, con el mismo resultado que en 10.2. [Resultado](PHASE10_3.md#comprobaciones)

## 10.2 — Partidas entre las dos ROM

Sin cambios en el guardado v16/AMND de 131.072 B. Las dos versiones comparten `GAME_LANGUAGE` y todas las estructuras. Se probó una partida de la inglesa a la española y de vuelta, y al revés. [Resultado](PHASE10_2.md#comprobaciones)

## 10.1 — Idioma interno

Sin cambios en el guardado v16/AMND. Se recomienda conservar `GAME_LANGUAGE` en inglés, porque cada Pokémon guarda su idioma de origen y cambiarlo afectaría a los motes de las partidas existentes. [Análisis](PHASE10_1.md#idioma-interno-y-partidas)

## 9.4 — Apariencia del protagonista

Se reutiliza `VAR_PLAYER_PALETTE` (`0x40FC`). Los valores antiguos se interpretan al leerlos sin reescribirse: estilo Kanto → Kanto (6), Johto → Johto (12), Hoenn, Original o inválido → Hoenn (18). Los armarios guardan el valor canónico. Se conservan v16/AMND, tamaño, offsets, ambos slots y checksums. [Conversión y pruebas](PHASE9_4.md#guardado-y-conversión)

El 24 de diciembre de 2026 se añaden dos valores: 24 («censurado» o «censurada» de blanco) y 30 («censurada» de negro; en un chico se lee como Hoenn). Los valores 6, 12 y 18 significan lo mismo que antes. Una ROM anterior lee 24 y 30 como Hoenn. [Apariencias](ROPA.md)

## 9.2 — Reservas usadas por los encuentros únicos

SaveBlock1 asigna las banderas `0xDE0` y `0xDE2` a la captura de Jirachi y la derrota recuperable del errante de Hoenn. Las variables comunes `0x40DB–0x40DC` registran la noche del último combate de Jirachi. Se conservan la estructura, el tamaño, el formato v16/AMND y los checksums. [Persistencia](PHASE9_2.md#jirachi-y-persistencia)

## Fase 9 — Box Link retirado

El ID de objeto 717 sigue reservado. Una partida que ya tenga el Box Link lo conserva en la mochila y puede conservar su asignación a un atajo. En la revisión actual ambos usos lo tratan como inactivo. Una ROM anterior que aún tenga el manejador original podría volver a permitir su uso. Se mantienen los campos, el formato y las reglas de guardado existentes. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto)

## 8.5 — Compatibilidad desde 7.9 y recuperación integrada

La partida propia de 7.9 parte del registro de competición vacío. Ambos slots modernos conservaron 14/14 sectores y checksum regional. Una copia dañada recupera juntos cuatro derechos pendientes, los intentos, el cuadro y la cuenta cerrada. Los 44 B en 0xF54–0xF7F siguen libres. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — Guardado del campeonato mundial

El Mundial usa los 24 B de competición de 8.2 en 0xF3C. El catálogo 0x104 mantiene un orden fijo. Se conservan v16/AMND, offsets, checksums y el estado independiente del antiguo campeonato del Domo, incluidos sus derechos a Chapas Doradas. [Informe](PHASE8_4.md)

## 8.3 — persistencia de las copas

Las tres copas reutilizan los 24 B de 8.2 en 0xF3C–0xF53. Se fijan las versiones de catálogo 0x101–0x103. Se conservan v16/AMND, offsets, tamaño físico y alternancia de ambos slots. Una ROM 8.2 entiende el estado persistente, pero sus mapas carecen del terminal que lo gestiona. [Informe](PHASE8_3.md)

## 8.2 — registro común de competiciones

SaveBlock2 añade 24 B en 0xF3C–0xF53. El intervalo 0xF54–0xF7F conserva 44 B libres. Banco e intereses permanecen en 0xF30 y 0xF34. El escritor de 8.1 y los anteriores ponían a cero la cola del sector, así que las partidas anteriores propias parten de un registro vacío y conservan sus checksums. Una ROM anterior puede rechazar un sector escrito con un registro nuevo. Para regresar a 8.1 se debe conservar una copia previa a la participación. Ambos slots y el formato v16/AMND conservan su estructura física. [Informe](PHASE8_2.md)

## 7.9 — migración y recuperación integrada

Continuar admite las partidas propias probadas de 6.9 y 7.7. Ambos slots modernos tienen 14/14 sectores y checksum regional correcto. Tras invalidar el reciente, la generación anterior restaura conjuntamente saldos, fecha de interés, ahorro, propiedades, base decorada, equipo, cajas, cultivos y guarderías. [Inventario y límites de compatibilidad descendente](PHASE7_CLOSE.md#guardado-y-recuperación)

## 7.8 — persistencia de ambas guarderías y del huevo inicial

El huevo inicial ocupa el antiguo bit Block Box RS de `BoxPokemon` y reutiliza su contador de incubación. El bit 3 de SaveBlock2 0x92 indica migración aplicada. Se mantienen v16/AMND, offsets y tamaños. Una ROM anterior interpreta el contador de pasos como ciclos mientras el huevo esté pendiente. [Informe y evidencias](PHASE7_8.md#cierre-estable-y-regla-de-100-pasos)

Desde la v2.4, una partida nueva sin huevo inicial también marca los dos bits, porque no tiene nada que migrar. El bit 4 del mismo byte (`starterLearnedDragonBreath`) indica que el Latios o Latias inicial ya recibió Dragoaliento. Estaba a cero en las partidas anteriores, que lo reciben al continuar, en el equipo o en el PC. Quedan libres los bits 5 a 7. Se mantienen v16/AMND, offsets y tamaños. [Decisión](DECISIONS.md#huevos-del-principio-y-latios-de-censurado)

`SaveBlock1.daycare` (0x3434, 288 B) y `SaveBlock3.region.route5DayCareMon` (0x3E8 desde SaveBlock3, 140 B) conservan sus intervalos. Ambos estados, el huevo pendiente y los saldos se recuperan como una sola generación.

## 7.7 — preferencia de ahorro en la cuenta

`SaveBlock2.bankAccount` sigue en 0xF30 con 4 B. Bits 0–29 para el saldo, bit 30 para ahorro desactivado y bit 31 para cuenta abierta. Se mantienen los offsets, el tamaño y los checksums. Una ROM 7.6 interpreta el bit 30 activo como saldo inválido. Para regresar a 7.6 se puede usar un respaldo anterior o reactivar el ahorro y guardar dos veces en 7.7. [Cierre y evidencias](PHASE7_7.md)

## 7.6 — registro del último día de intereses

SaveBlock2 usa los 8 B de 0xF34–0xF3B para el último día procesado más uno. Su tamaño es 3.900 B y queda libre el intervalo 0xF3C–0xF7F (68 B). La cuenta sigue en 0xF30. El escritor anterior ponía a cero esa cola, lo que conserva la suma de comprobación de los slots previos. Se mantienen los offsets, v16/AMND, tamaño físico y alternancia de slots. El abono y su fecha están en el mismo sector. Para volver a una ROM previa se utiliza una copia de antes de 7.6, porque la ROM previa comprueba una longitud menor y puede rechazar el nuevo slot. [Cierre y evidencias](PHASE7_6.md)

## 7.4 — asignación persistente para el huerto privado

La reserva `reservedUnionRoomChat` de 212 B solo tenía una declaración en 7.3. La asignación aprobada ocupa 200 B en 0x38A0–0x3967 y 4 B en 0x3968–0x396B para `GRD4`. Los 8 B de 0x396C–0x3973 quedan libres. Los 24 B de 0x1E84–0x1E9B, correspondientes a los IDs nativos 125–127, quedan asignados al huerto. Los IDs 0, 57, 101, 104 y 122 quedan fuera de futuras reasignaciones sin auditoría. La reserva separada de 16 B de Record Mixing Gift se conserva. Estos intervalos son relativos a SaveBlock1.

Se conserva el tamaño de 14.752 B de SaveBlock1 y el de 3.892 B de SaveBlock2, el formato v16/AMND, los offsets posteriores y ambos slots. Sin marcador, el primer arranque válido de 7.4 vacía los 28 registros privados en memoria, también si la reserva tenía datos. Al guardar se persiste el marcador con las plantas y la mochila. La sonda y las dos recuperaciones de slot comprueban estos límites.

La carga de partidas propias de 7.3 en 7.4 está acreditada. Para volver a 7.3, utilizar una copia guardada antes de 7.4. Una ROM anterior que admita el archivo v16 puede ignorar los 25 registros adicionales y volver a procesar como regionales los tres registros de la cola que aún estuvieran creciendo. Mantener el formato permite continuar hacia adelante, pero no garantiza conservar el huerto al guardar y volver desde una versión anterior. [Auditoría y pruebas](PHASE7_4.md#auditoría-y-asignación-del-guardado)

## 7.1 — persistencia de la posición en la parcela

El mapa 0x6503 se añade sin renumerar IDs existentes. Las banderas 0xDD8 y 0xDD9 protegen el acceso. Coste de persistencia 0 B, SaveBlock2 3.892 B con cuenta en 0xF30 y margen 76 B. El candidato carga partidas propias de 6.9. Verificación de ambos slots, checksums y recuperación de la generación anterior con la posición, el reloj, ambos saldos y todo el estado de la misma generación. [Pruebas de guardado](PHASE7_1.md#resultados).

## 6.9 — recuperación integrada banco, chalet y base secreta

Dos generaciones sobre una copia de 6.8. Continue recupera la generación 15 anterior a las compras tras invalidar el sector bancario de la 16. Se conserva la combinación de posición, propietario, efectivo, banco, equipo activo, cajas, equipos regionales, base, decoraciones, acompañante y reloj de la misma generación. El comprobador compara los cuatro bloques de la recuperación con el slot anterior válido. Se conservan v16/AMND, bankAccount en 0xF30, 0xDD8 y 0xDD9 y los tamaños de 6.8. [Detalle de ambas generaciones](PHASE6_CLOSE.md)

## 6.8 — guardado de bases secretas y propiedades

Se conservan v16/AMND y todos los offsets. SavePatch acredita el comienzo de las bases en SaveBlock1 (0x1E9C), los 160 B de la entrada, los arrays de muebles y posiciones, y las ubicaciones de la habitación y su inventario. La única entrada propia sigue siendo la primera.

La generación 14 guarda una base roja con escritorio, neumático y muñeco. La 15 guarda la base marrón tras el traslado con el inventario conservado. Las dos conservan 14/14 sectores, checksum regional, ambas propiedades, 5.001 ₽ de efectivo, 899.999.998 ₽ de banco y un muñeco independiente en la habitación del jugador. Invalidar un byte del sector del banco de la 15 en una copia desechable restaura la base roja decorada mediante Continue.

## 6.7 — persistencia de los servicios domésticos

Sin campos, banderas ni guardado automático adicionales. Se conserva v16/AMND, bankAccount en 0xF30 y las banderas 0xDD8 y 0xDD9. Se verifica la carga del dormitorio desde 6.6. Ambas generaciones nuevas tienen 14/14 sectores y checksum regional válido. El slot 12 guarda en el dormitorio el equipo recuperado y los 5.000 ₽ de efectivo y 899.999.999 ₽ de banco. El slot 13 guarda el resultado desde el PC con 5.001 ₽ de efectivo y 899.999.998 ₽ de banco. Al invalidar su sector bancario en una copia, Continue recupera la generación 12 con sus dos propiedades y saldos coherentes.

## 6.6 — carga de partidas con los interiores revisados

Al continuar dentro de las dos estancias se reconstruye la vista con su layout fijo en lugar de aplicar la copia de metatiles de la sesión guardada. Así se carga correctamente una partida del candidato inicial, aun cuando sus índices gráficos correspondan al mobiliario anterior. El cambio se limita a los layouts 1046 y 1047. Partida, coordenadas, v16/AMND, bloques, indicadores de propiedad, bankAccount y procedimiento de guardado conservan el formato y sus offsets.

Las generaciones 10 y 11 de la revisión tienen ambas 14/14 sectores y su checksum regional válido. Al alterar el sector bancario de la generación 11 se restaura la planta baja de la generación 10 con sus dos propiedades, 5.000 ₽ de efectivo y 899.999.999 ₽ de banco.

## 6.6 — persistencia dentro del chalet

El candidato carga una partida propia de 6.5 guardada delante del chalet. Save/Continue verifica (6,2) en la planta baja y (1,2) en la planta alta, con formato v16/AMND, propiedades, selección del acompañante, fondos, equipo y PC intactos. Los nuevos mapas usan IDs añadidos en 0x6501 y 0x6502 y los layouts 1046 y 1047.

La generación 10 guarda la planta baja y la 11 la planta alta. Ambos slots conservan 14/14 sectores y checksums regionales válidos. Al dañar un byte del banco del slot 11, Continue selecciona la generación 10. Se comprueba que 5.000 ₽ de efectivo, 899.999.999 ₽ de banco y las dos propiedades permanecen juntos y se puede subir de nuevo. La vivienda no cambia el punto de curación. Guardar dentro de una planta requiere una versión que reconozca su nuevo mapa.

## 6.5 — chalet y recuperación anterior

`FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET` (0xDD9) usa el bit contiguo a la propiedad de la isla en el byte ya cubierto de SaveBlock1. Mantiene v16/AMND, el tamaño de los bloques, `bankAccount` en 0xF30, los equipos regionales y los checksums. Una partida propia de 6.4 con la isla adquirida carga el solar vacío.

El guardado anterior a la compra conserva la isla y el banco de 949.999.999 ₽. El posterior conserva isla y chalet y 899.999.999 ₽. Los dos tienen 14/14 sectores y checksum regional válido, con 5.000 ₽ de efectivo. Al modificar un byte del saldo del slot 9 sin actualizar su checksum, Continue recupera la generación 8 y reconstruye el estado vacío. La compra solo se hace persistente con el siguiente guardado del jugador.

La comprobación de compatibilidad cubre cargar partidas anteriores con el candidato. El caché de vista de un guardado 6.5 junto al chalet puede incluir metatiles incorporados en 6.5, por lo que la prueba de recuperación usa ambos slots en la ROM nueva.

## 6.4 — propiedad y pago coherentes entre slots

La propiedad usa la bandera `0xDD8` del banco persistente de SaveBlock1. Su bit reside en un byte ya cubierto por el checksum del sector. Las partidas propias anteriores conservan el bit libre y la inicialización de partida nueva deja el banco cerrado y la propiedad desactivada.

El guardado ordinario escribe el saldo y la propiedad en la misma generación de 14 sectores. La prueba guardó en Calagua antes de comprar, generación 6, con 999.999.999 ₽ de banco y 5.000 ₽ de efectivo. Guardó después en el muelle, generación 7, con la propiedad activa, 949.999.999 ₽ de banco y 5.000 ₽ de efectivo. Ambas generaciones conservaron 14/14 sectores y el checksum regional. Cambiar un byte del saldo del slot reciente sin recalcular el checksum recuperó la generación 6, con el saldo completo y la isla sin adquirir.

Se mantienen v16/AMND, SaveBlock1 14.752 B, SaveBlock2 3.892 B, SaveBlock3 1.408 B, PokemonStorage 34.144 B, `bankAccount` en 0xF30, `followerSlot` en 0x93 y `teams[3]`. El pago se hace persistente con el siguiente guardado del jugador. La compatibilidad comprobada es carga de partidas propias anteriores con la ROM 6.4.

## 6.3 — identificadores y guardado de Isla Privada

El mapa `0x6500` y el layout 1045 se añaden al final de sus registros. La nueva sección 267 conserva `MAPSEC_NONE` en 266. SaveBlock1, SaveBlock2, SaveBlock3 y PokemonStorage se mantienen en 14.752, 3.892, 1.408 y 34.144 B. Se conservan `bankAccount` en 0xF30, `followerSlot` en 0x93, `teams[3]` y ambos slots v16/AMND. No hay estado persistente de propiedad.

La copia de 6.2 cargó con dos slots válidos. Un ingreso instrumental a la isla permitió guardar y continuar con la posición del muelle, el acompañante, el equipo, las cajas, ambos saldos y el progreso regional. Inspección posterior de ambos slots con 14/14 sectores y checksums regionales coincidentes. El slot que contiene el mapa nuevo es un estado exclusivo de pruebas de 6.3. El guardado habitual del jugador sigue cargando los destinos existentes.

El rediseño conserva esos identificadores. Se probó el muelle (45,68) desde una copia continental de 6.2. No reutilizar como fixture de entrada un guardado instrumental del antiguo muelle (19,26), ya que sus coordenadas pertenecen a la distribución anterior. Ninguna partida de progresión normal podía haberse guardado en la isla. No hay migración ni acceso de depuración en ROM.

## 6.2 — persistencia conjunta de efectivo y saldo

Conserva v16/AMND, SaveBlock2 de 3.892 B, offset 0xF30 y margen 76 B. Sin cambios en los otros tamaños, `teams[3]`, los sectores o sus checksums. La cartera y la cuenta se escriben en la misma generación de 14 sectores. La prueba jugable crea dos slots válidos, el 4 con 0 de efectivo y 5.000 en el banco tras un ingreso, y el 5 con 5.000 de efectivo y 0 en el banco tras una retirada. Dañar únicamente la palabra bancaria más reciente recupera ambas cantidades del slot 4 sin reaplicar la transferencia. La compatibilidad comprobada es hacia adelante desde v16/AMND propio. La limitación de volver a ROM anteriores a 6.1 con la cuenta abierta sigue vigente.

## 6.1 — extensión compatible del guardado propio v16/AMND

`SaveBlock2.bankAccount` es un `u32` global a **0xF30**, después de AMND (0xF2C). El bloque pasa de **3.888 a 3.892 B**. La palabra cero significa cerrada; el bit 31 identifica abierta y los bits 0–30 codifican un saldo de hasta 999.999.999. La apertura ocupa un bit dentro de esos cuatro bytes. El coste de alineación añadido es 0 B. Se conservan todos los offsets anteriores, `SaveBlock1`, `SaveBlock3`, `PokemonStorage`, `RegionSave`, `teams[3]` y las capacidades sectoriales.

El sector lógico 0 sigue teniendo 3.968 bytes de datos. Los escritores v16 anteriores inicializan el sector completo a cero y copian 3.888 bytes de SaveBlock2. Leer los cuatro bytes sucesivos con 6.1 añade una palabra cero al checksum anterior. Por eso se conserva la lectura de partidas propias v16/AMND, sin migración, sin cambiar marcadores y sin abrir cuenta automáticamente. `ClearSav2` aplica el mismo estado inicial en partida nueva. El escritor de 6.1 incluye los cuatro bytes en el checksum normal de cada slot. SaveBlock3 y su checksum regional siguen independientes. Frontier usa el escritor completo alterno de `SAVE_LINK`.

La compatibilidad acreditada es hacia adelante. Un binario anterior no conoce la nueva palabra y puede rechazar un slot con cuenta abierta o retroceder a otro válido. Para volver a una ROM antigua hay que conservar la copia previa a la apertura. La validación normal del slot usa el checksum del motor. Una palabra inválida con checksum válido queda intacta y la API rechaza operaciones; el resto de la partida conserva la ruta de carga ordinaria.

## 5.1 — Sky Charm de partidas anteriores, 2026-12-06

El formato propio sigue siendo v16/AMND. Se conservan tamaños, offsets, slots, checksums y `teams[3]`. El vuelo libre usaba solo memoria temporal y la versión anterior impedía guardar en pleno vuelo. Un guardado de 4.6 con `ITEM_SKY_CHARM` conserva el objeto en la bolsa como recuerdo inerte. Continue borra exclusivamente sus registros de Select, con los demás atajos intactos. Se comprobó con una copia desechable creada desde una partida v16 mediante el menú de guardado de 4.6 y un nuevo Save/Continue en 5.1. Ambos slots conservaron 14/14 sectores válidos y el checksum regional coincidió antes y después. Los contadores pasaron de 2/1 a 2/3. La fixture propia original conserva su SHA-256.

## 4.5 — carga del Buscapelea en v16/AMND, 2026-12-06

La carga reutiliza el byte inferior de `trainerRematchStepCounter`. El byte superior antiguo y `trainerRematches[]` conservan sus offsets. Las solicitudes nuevas son volátiles y los datos de solicitud antiguos quedan reservados. Un valor legado superior a 100 permite una activación y se satura en el siguiente paso válido. La partida nueva empieza con una copia totalmente cargada. Una partida propia existente conserva su inventario. Si carece del objeto y la entrega original sigue disponible, puede obtenerlo en Ciudad Carmín. Se comprobó guardado, Continue y descarte de solicitudes con una partida propia v16/AMND. `SavePatch.py --check` devolvió 0. Los tamaños, slots, checksums y `teams[3]` conservan el contrato original.

## 3.1 — huevo inicial sin cambio de contrato, 2026-12-05

El huevo reside en el primer miembro del equipo y utiliza el guardado Pokémon ya existente. Se crea únicamente en `NewGameInitData`; no se añade al cargar. Formato v16/AMND, SaveBlock1/2/3, PokemonStorage, offsets, checksums y dos slots intactos; `teams[3]` no reasignado. `SavePatch.py --check` código 0. `HoennStarter` 44/44 guardó y continuó con huevo e inicial iguales byte a byte; fixture propia v16 anterior cargó sin huevo retroactivo 3/3 y mantuvo SHA-256 `aac96ac15b830ceea6e7d17a05f356643d7f66e201b76a70398b03eb901261ea`. ABI 53/53 previa aplicable porque no cambió ningún struct persistente.

## 2.4 — sin cambio de guardado, 2026-12-05

Se cambió solo `B_OVERWORLD_SNOW` en configuración de combate. El clima sigue derivado del día lógico, región y periodo, sin campo persistente propio. Formato v16/AMND, SaveBlock1/2/3, PokemonStorage, offsets, checksums y dos slots intactos; `teams[3]` no reasignado. `SavePatch.py --check` código 0. Las pruebas de Continue y recuperación de 2.1–2.3 permanecen aplicables porque no se tocó el guardado; no se repitió la sonda ABI.

## 2.3 — meteorología sin cambio de contrato, 2026-12-05

La previsión es función determinista de día lógico propio, región y periodo; no se guarda un nuevo campo ni se usa RTC real. El cache de mapa es volátil y se reconstruye desde la partida v16/AMND al cargar. SaveBlock1/2/3, PokemonStorage, offsets, checksums y slots alternos no se modificaron; `SavePatch.py --check` código 0. `AdventuraWeather` 31/31 y `AdventuraWeatherRollover` 10/10 verificaron guardado, Continue y reajuste visible con meteorología reproducible. No se repitió la sonda ABI 53/53 por ausencia de cambios estructurales.

## 2.1 — estado vigente del guardado propio, 2026-12-05

`AMND`/v16, SaveBlock2 **3.888 B**, 80 B de margen sectorial, offsets, dos slots, contadores y checksums sin cambios. El offset 0xA4 antes reservado ahora es `u32 adventuraLastDailyDay`; sonda ABI **53/53** y `SavePatch --check` pasaron. Marcador interno 0x4D42 distingue el estado nuevo de 0x4D41 WIP y de partidas propias v16 anteriores sin marcador. La migración de ambas clases inicializa el último día procesado al día lógico actual, sin interpretar los bytes antiguos de 0xA4 ni otorgar progreso diario ficticio; en WIP se conservan reajustes y minuto de bayas. El cooldown semanal anterior se preserva. Guardado/Continue tras día 65.537 mostró slots 2/1 íntegros, marcador y día persistentes; el guardado rico conservó equipo, PC, identidad y progreso. Recuperación del slot anterior válido tras corrupción del reciente pasó 10/10. Fixtures propias desechables y hashes en `BUILD.md`. `RegionalTravelSave.teams[3]` mantiene 156 B ocupados. La garantía se limita a escenarios probados; no se investigaron partidas ajenas a Adventura Mundi.

## Histórico — límite de 2.1 resuelto


## 2.1 — límite pendiente antes de cierre estable

El layout v16/AMND, checksums y slots se conservaron y pasaron las pruebas dirigidas indicadas abajo, pero el registro diario `VAR_DAYS` u16 puede omitir una transición tras exactamente 65.536 días virtuales sin procesamiento. Los 4 B de 0xA4 siguen reservados; convertirlos en último día procesado u32 y verificar migración de partidas propias v16 y recuperación de slots antes de declarar estable. No se ha modificado ese campo todavía.

## 2.1 — evolución interna compatible de partidas propias v16, 2026-12-04

Se conserva `AMND`/v16, SaveBlock2 de **3.888 B** y sus offsets previos, ambos slots, checksums y contador. La sonda `SavePatch.py --probe` pasó **53/53** y `--check` código 0. `adventuraTimeMarker` (u16, 0x96) ocupa los dos bytes antes reservados; la pareja u32 de reajustes ocupa los 8 B del antiguo `localTimeOffset` (0x98); el minuto acumulado de bayas ocupa 4 B del antiguo `lastBerryTreeUpdate` (0xA0), más 4 B reservados en 0xA4. El marcador ausente en una partida propia v16 previa activa inicialización única al cargar: contador de reajustes cero, día `VAR_DAYS` sincronizado con tiempo jugado y último minuto de bayas actual; se evita progreso ficticio. Si el TM semanal ya estaba reclamado, su fecha se mueve al día virtual actual para mantener el cooldown. La fixture propia v16 previa, una variante con offset antiguo no nulo y otra con flag de premio semanal se cargaron satisfactoriamente; fixture rica con seis Pokémon, cajas, correo, identidad y progreso pasó guardar/Continue 14/14. Slots anterior íntegro/reciente corrupto y recuperación previa se probaron en casos dirigidos; ver `BUILD.md`. No se ensayaron todas las combinaciones posibles de corrupción ni se alteró la política de rechazo de 1.1. `OW_USE_FAKE_RTC` permanece desactivado; SaveBlock3 y `teams[3]` intactos. Las partidas históricas ajenas al proyecto siguen fuera de alcance.

## Histórico — revisión previa de viabilidad 2.1

## 2.1 WIP — sin cambio de contrato

La decisión de reloj interno **no** ha alterado v16/AMND, tamaños, offsets ni checksum. Antes de usar `localTimeOffset` o `filler_96[2]` de SaveBlock2 como acumulador/marcador se requieren sonda ABI, verificación de referencias y carga de fixture propia v16 anterior. `struct Time.days` tiene 16 bits con signo; `VAR_DAYS` 16 bits. Activar `OW_USE_FAKE_RTC` desplaza SaveBlock3 y no está autorizado sin transición segura. `teams[3]` 156 B permanece asignado. No se ha compilado ni probado 2.1.

## 1.4 — estado vigente del guardado propio

La conexión de Johto/Kanto y el texto final del tour mantienen formato **v16/AMND** y el layout propio; no se modificaron estructuras persistentes. Los casos dirigidos de 1.4 prueban Continue, equipo/PC y progreso regional en los escenarios de `BUILD.md`; las garantías de slots, checksum y rechazo seguro de 1.1 permanecen como evidencia previa, sin repetición. `teams[3]` sigue asignado (156 B), no se ha reutilizado. Campañas completas y futuras migraciones entre versiones propias quedan fuera de la aceptación dirigida de 1.4.

# Guardado y compatibilidad — contrato propio v16

## 1.3 — progreso internacional en partida propia

Formato v16 y marca AMND intactos; ninguna estructura persistente, offset, slot o checksum modificado. `FLAG_ADVENTURA_INTERNATIONAL_UNLOCKED` usa una bandera persistente previamente libre. `HoennInternational.lua` 33/33 verifica que autorización de Abedul, 107 capturas y equipo persisten tras guardar, reiniciar y Continue antes y después del ferri; el primer viaje asigna al Pokémon de fixture su identidad regional faltante y recalcula su checksum, y luego lo preserva byte a byte. SaveBlock2 conserva el margen medido de 80 B. Sin pruebas de formatos Pokémon World, excluidos por decisión vigente. Ver `BUILD.md`.

## 1.2 — cierre de persistencia regional

La ROM 1.2 conserva v16/`AMND`, slots y checksums. C 4/4, viaje Lua 65/65 y centros/whiteout Lua 57/57 acreditan persistencia del equipo global, centros visitados y guardado/Continue en los escenarios dirigidos; las entradas originales 12/12 conservan equipo y PC hasta la llegada. El whiteout de prueba se produjo en combate real con resultado y PS forzados; la fixture preservó el Pokémon que el menú de depuración reemplaza antes del combate. No hay migración de formato ni ABI nuevo: SaveBlock2 mantiene la medición 1.1 de 80 B libres. `teams[3]` conserva 156 B asignados, con dependencias heredadas, y no es memoria liberada. Campañas completas e introducciones posteriores quedan fuera de la aceptación de 1.2. No se probaron formatos históricos ajenos al proyecto.

## 1.2 — formato propio intacto (checkpoint histórico)

El build 1.2 conserva las definiciones persistentes v16/`AMND`; no se alteraron offsets ni tamaños en código. Las pruebas C 4/4 y Lua 21/21 acreditan equipo/cajas y guardado/Continue en sus escenarios. La referencia de 80 B de margen en SaveBlock2 procede de la medición 1.1; no se repitió la ABI porque no se editaron structs. `teams[3]` sigue asignado (156 B) y no es espacio libre. Cortes durante viaje y transiciones futuras de partidas propias permanecen pendientes.


## 1.2 WIP — equipo global

El cambio previsto mantiene el layout propio v16/`AMND`: `RegionalTravelSave.teams[3]` sigue ocupando 156 B. La ruta activa propuesta deja de escribir equipos regionales, pero aún hay referencias heredadas, por lo que esos bytes no se declaran reserva recuperada. La integridad de partidas propias tras viajes, guardado y reinicio permanece **sin validar** en 1.2.


## Estado vigente — decisión de cierre 1.1, 2026-12-03

El usuario aprobó el cierre de 1.1 y descartó definitivamente la compatibilidad/migración de partidas originales de Pokémon World. La ausencia de una fixture v14 auténtica es un escenario histórico **no probado y fuera de alcance**, no un bloqueo. No se buscarán ni generarán fixtures históricas adicionales. Los párrafos inferiores sobre pruebas históricas pendientes y propuesta de aceptación son fotografías previas, no tareas activas. Mantener v16/`AMND`, rechazo sin escritura de formatos no admitidos, dos slots, firmas, contadores, checksums, recuperación y confirmación de sobrescritura. La evolución futura de partidas **propias** exige migraciones explícitas y verificadas cuando sean viables o rechazo seguro sin escritura. Evidencia técnica detallada en `BUILD.md` y `PROJECT_STATUS.md`.

Base `2c690f10`. `include/constants/global.h:8-9` declara `SAVE_FORMAT_VERSION 15` y `SAVE_FORMAT_LAYOUT_MIN 14`. `FEATURES.md:42` aún dice «Save format 14»: discrepancia documental heredada. `src/load_save.c:436-441` inicializa v15 y contiene ruta v14→v15 para títulos de cintas; no se probó. `src/save.c:880-941` rechaza versiones menores que 14 o mayores que 15 antes de cargar layout. Compatibilidad con guardados de otras versiones/proyectos no aprobada ni demostrada; corresponde a P-02.

## Distribución e integridad en código

- `include/save.h:7-29`: flash nominal 128 KiB, 32 sectores de 4096 B; dos slots alternos de 14 sectores (0–13 y 14–27), cuatro sectores especiales (Hall of Fame, Trainer Hill, batalla grabada). Cada sector lleva 3968 B de datos, 116 B de fragmento SaveBlock3 y 12 B de pie.
- `src/save.c:58-83`: por slot, 1 sector SaveBlock2, 4 SaveBlock1 y 9 PokemonStorage; aserciones de tamaño. Los fragmentos SaveBlock3 suman 1624 B de capacidad. En el ELF compilado `gSaveblock3` ocupa 1408 B, margen 216 B. `src/load_save.c:123-140` fija offsets y `sizeof(RegionSave)==1400`.
- `src/save.c:471-568` usa contador, firma y checksum para elegir slot válido. El checksum sectorial cubre `data`; `src/load_save.c:82-109` mantiene checksum adicional de bancos regionales SaveBlock3 en `SaveBlock2.regionChecksum`. No se debe asumir recuperación automática de un banco corrupto; el código indica que no lo repara indiscriminadamente.
- `include/global.h:1211-1348`: `SaveBlock1.playerParty`, dinero, bayas, guardería, flags/variables y Pokédex; `PokemonStorage` guarda cajas globales. `SaveBlock2.currentRegion`, `saveVersion`, `followerSlot` y `regionChecksum` tienen offsets fijados en `src/load_save.c:144-154`. `RegionSave` de SaveBlock3 aloja bancos de progreso, guardería Route 5, obstáculos y `RegionalTravelSave` con identidades/equipos recordados.

## Riesgos y pruebas pendientes

Los sistemas de huevo especial, vivienda, residentes, banco, EV, estaciones y torneos diarios no tienen campos propios acreditados. No asignar bytes libres ni ampliar structs sin medir, diseñar migración y obtener aprobación del comportamiento ambiguo. Ampliar la cobertura de viajes con PC lleno/correo/huevos, rotación de slots, corte de escritura, checksums y carga v14→v15 con **partidas generadas para pruebas**. Ensayar formato anterior/nuevo solo sobre copias autorizadas, nunca sobre guardados del usuario. Registrar byte por byte los campos nuevos y capacidad restante tras un build. No se modificó el formato; las pruebas dinámicas acotadas se detallan al final.

El build de referencia permite medir también: SaveBlock1 14 752/15 872 B (margen 1120), SaveBlock2 3884/3968 B (margen 84), PokemonStorage 34 144/35 712 B (margen 1568). Los símbolos RAM `gSaveblock1`, `gSaveblock2` y `gPokemonStorage` incluyen 128 B ASLR cada uno, descontados según `include/load_save.h`. En Ubuntu, `python3 test/overworld/SavePatch.py --probe` terminó con código 0 y **43/43 expresiones de ABI coincidentes**. Esto verifica los desplazamientos y tamaños compilados que usa la herramienta; sigue sin probar carga, integridad o migración de partidas. Véase `MEMORY_BUDGET.md`.

En la reanudación, el `smoke` original de mGBA pasó `StoryProgress` (31 aserciones; guardado desde menú, reinicio y Continue después de cambios de contexto regional) y `RefuseV13` (10 aserciones; rechazo de fixture anterior al mínimo de layout). Pasaron también `TravelSaveContinue` (292/292; región, equipo, PC, dinero y memoria tras guardar y continuar), `RegionalTravelStorage` (58/58; ida y vuelta de un huevo, censo de 422 Pokémon sin duplicación en la fixture y Continue), y `SaveResetStress` (149/149 en 50 rondas, con reinicios durante escritura, viaje y combate; cada carga correspondió a una versión íntegra anterior o nueva). Son pruebas dinámicas importantes **en los escenarios descritos**, no una demostración universal de integridad. Sigue sin ejecutarse migración v14→v15 con una fixture representativa, ni una prueba manual de partidas completas; no se usó ningún guardado del usuario. Evidencia en `BUILD.md`, `phase0-lua-smoke-evidence.tgz` y `phase0-targeted-evidence.tgz`.

## Política vigente v3.3 y entrada a desarrollo

La decisión O-02 permite empezar partida nueva; la migración de guardados originales Pokémon World v14→v15 deja de ser requisito de Adventura Mundi. La ruta heredada sigue existiendo en el motor y **no está validada**. Las partidas propias sí requieren persistencia íntegra y evolución segura entre versiones: contrato de campos, versión, migración o rechazo seguro, checksums, recuperación ante corte y pruebas con copias. No reutilizar bytes de `RegionalTravelSave.teams[3]` antes de demostrar eliminación de referencias y definir la transición de partidas propias. El banco, dos compras, calendario de abonos y torneos requieren esquema compacto por diseñar y medir; no sumar márgenes de bloques. Antes del primer cambio persistente, fijar un fixture propio de partida nueva y criterios de carga/rechazo, sin tocar guardados del usuario.

## Subtarea 1.1 — propuesta de contrato propio (planificación; sin implementación)

**Identificación y admisión.** Proponer una pareja «versión de formato propia + marca de proyecto» verificada antes de exponer datos cargados o guardar. El byte `SaveBlock2.saveVersion` está fijado en offset `0x91`; v15 es la base. Una versión propia posterior (por ejemplo 16, **propuesta técnica**, no valor aprobado ni implementado) rechazaría v14/v15. `SaveBlock2.filler_96[2]` es candidato a marca corta dentro de datos con checksum de sector, **solo si** se prueba que no tiene usos ocultos y se fija su offset; dos bytes por sí solos no son identificador suficiente. Comparar ambos campos y el estado de checksum/slots. Si la marca, la versión, el layout, el checksum regional o cualquier sector necesario falla, mostrar rechazo explícito y no escribir sobre la partida. No atribuir a `saveVersion` por sí solo identidad inequívoca frente a futuras ramas del motor. El lugar y tamaño definitivos de la marca se fijarán tras la prueba ABI de 1.1.

**Slots y evolución.** Conservar los dos slots alternos de 14 sectores, contador, firma y checksum sectorial (`src/save.c:471-568`), más `regionChecksum` en SaveBlock2 para `RegionSave` (`src/load_save.c:82-109`). No reemplazar ni reducir esas salvaguardas. Para una versión propia anterior conocida, migrar únicamente mediante rutina explícita, con lectura completa y validación previa, copia de trabajo, escritura en slot alterno y verificación de recarga; si la migración segura no existe, rechazar sin regrabar. Una versión futura desconocida se rechaza sin degradar. Si el slot más reciente es incompatible, no forzar carga del otro ni sobrescribir ninguno sin política probada. No se promete migración desde Pokémon World.

**Invariantes que deberán quedar en pruebas:**

| Área | Invariante de aceptación |
|---|---|
| Equipo/PC | Cada Pokémon conserva especie, PID/OT, IV/EV, movimientos/PP, estado, objeto, correo, huevo y seguidor; ningún viaje, depósito, rechazo o reinicio duplica o pierde individuos. |
| Identidad | `MON_DATA_REGIONAL_ID` debe seguir siendo único para Pokémon presentes en equipo, cajas, guarderías y fusiones; se preserva al eclosionar/evolucionar/intercambiar cuando proceda. No reutilizar `nextIdentity` antes de decidir la estrategia de equipo global. |
| Progreso | Región actual, banderas/variables regionales, medallas, liga, Pokédex y punto de regreso siguen asociados a la campaña correcta tras Continue y cambio regional. |
| Atomicidad | Un corte durante escritura recupera un slot íntegro previo o nuevo; una versión/marca incompatible nunca se convierte en partida guardada por esta compilación. |

**Fixture desechable de referencia.** En la primera compilación propia autorizada, crear una partida nueva Hoenn en emulador con RTC y flash 128 KiB, con identidad de ROM/commit/herramientas, semilla y hash de `.sav`. Registrar equipo de al menos un Pokémon y un huevo, objeto/correo, varias cajas, progreso y datos regionales; conservar una copia inmutable antes de viajes o cortes. Mantener variantes derivadas para PC lleno, corrupción controlada, slot antiguo/nuevo, versión anterior propia y versión futura. La fixture original de Fase 0 sirve de referencia del motor, **no** se presenta como partida propia ni se modifica. Ninguna fixture de usuario.

**Pruebas previas a modificar structs:** inventario de lectores/escritores y offsets; ABI 43/43 existente como referencia, `sizeof`/`offsetof` y límites sectoriales nuevos; verificación de marca bajo checksum y bytes inicializados; ensayo de rechazo de v14/v15 y versión futura sin escritura; selección de slots íntegros ante corrupción; lectura/guardado/Continue de fixture propia; estrés de cortes y reinicios; viaje con PC lleno/correo/huevos; comparación de inventario y progreso antes/después. Las pruebas Fase 0 aprobadas no sustituyen estos casos propios. No ejecutar aún; requerirán autorización de implementación y compilación incremental.

### `RegionalTravelSave.teams[3]`: referencias y espacio

`include/global.h:937-952` fija `RegionalTeamMemory` en 52 B y `teams[3]` en **156 B** dentro de `RegionalTravelSave` de 168 B; el resto contiene `nextIdentity`, `center[3]` y reserva. La auditoría de referencias estrictamente acotada encontró en `src/regional_travel.c`: `IdentityIsReferenced` (línea 129), `RecordDeparture` (181), `RestoreOpeningTeam` (277) y `PlanExchange` (420); el modo `REGIONAL_TEAM_RECALL` también se usa en 517/575/619. `src/region_switch.c:291` deposita el equipo al cruzar el hub. `MON_DATA_REGIONAL_ID` tiene usos adicionales en eclosión, evolución, intercambio y `pokemon.c`; `src/load_save.c:139` fija el offset regional. Eliminar equipos recordados no implica eliminar identidad ni centros seguros. **Hipótesis:** hasta 156 B podrían reutilizarse tras rediseñar viaje global; **medición disponible:** 216 B libres en el segmento SaveBlock3 actual y 84 B en SaveBlock2, reservas distintas y no sumables. No contar esos 156 B como liberados ni asignarlos al banco/torneos antes de cambios, build, mapa y pruebas de migración propia.

### Comprobación mínima del umbral Hoenn, antes de 1.3

Usar `GetHoennPokedexCount(FLAG_GET_CAUGHT)` (`include/pokedex.h:9`, `src/pokedex.c:4614`) como punto de partida y cotejarlo con la lista/denominador regional vigente; `GetRegionalPokedexCount` remite a Hoenn en la vista actual (`src/pokedex.c:4603`). Inventariar especies contadas, excluir Arceus y comprobar rutas de obtención **antes** del viaje internacional, incluyendo evoluciones, regalos y métodos no dependientes de Johto/Kanto. Calcular el umbral entero como `ceil(total/2)` sin redondeo ambiguo. Solo después, en una fixture desechable, comprobar Liga no superada, Liga superada con una captura menos que el umbral y con el umbral exacto, guardar/cargar y viajar. Esto es un procedimiento pendiente, no evidencia de que el 50 % sea alcanzable.

## 1.1 — implementación parcial, no validada

El usuario aprobó v16 y marca permanente de cuatro bytes `AMND`. Se eligió append-only al final de SaveBlock2 (`0xF2C`) tras ABI previo 43/43; ABI posterior 44/44 confirma tamaño 3888 B, offset y campos previos. `NewGameInitData` inicializa marca; `LoadGameSave` comprueba versión y marca antes de copiar equipo/objetos; se añade rechazo `OTHER_GAME`. Se conservan slots y checksums sin editar `RegionalTravelSave.teams[3]`. No hay build completo ni pruebas dinámicas; no afirmar rechazo sin escritura ni persistencia propia probados. `test/save.c` y `SavePatch.py` cambiaron y están sin ejecución completa. Ver `PROJECT_STATUS.md` para reanudar.

## 1.1 — contrato implementado y validación parcial (vigente, 2026-12-02)

Formato propio **16** con marca permanente `AMND` en `SaveBlock2.adventuraMagic` offset `0xF2C`, tamaño SaveBlock2 3888 B y margen sectorial 80 B. Se verifica versión y marca antes de copiar equipo/objetos. Se rechazan versiones originales y futuras sin migración; las futuras migraciones propias deberán ser explícitas. Se conservan dos slots, firmas, contadores y checksums. Una partida rechazada se presenta sin Continue, pero conserva motivo de rechazo y exige confirmación específica de sobrescritura, con No preseleccionado. `RegionalTravelSave.teams[3]` permanece intacto. ABI previo 43/43 y posterior 44/44 aprobados; no hubo cambio de layout después.

Con ROM propia se probó creación/guardado/Continue/reinicio, rechazo de v15 auténtica, v14 **derivada** del layout v15, variantes sintéticas v14/v15, marca incorrecta y versión futura. Todos los rechazos probados conservaron exactamente el hash de flash. Se probó slot reciente futuro frente a anterior propio sin degradación y slot reciente corrupto frente a anterior íntegro con recuperación; SaveResetStress completó 50 rondas de cortes/reinicio sin mezcla observada. La ROM final probó Opciones/reinicio, cancelación sin escritura, confirmación explícita, nuevo slot v16/`AMND` y Continue. Ver `BUILD.md` y `phase1-1-*.log`. Esto no demuestra todos los layouts históricos ni todos los estados de jugador.

**Pendiente de aceptación:** fixture auténtica v14; comprobación dirigida con objetos, correo e identidad regional no triviales; ejecución aislada de `test/save.c` afectado. `SavePatch.py --check` y parser estructural pasaron; el comando inspector sin opciones falla por `KeyError: SB1.location`, por lo que no se usa como prueba de carga. El texto de aviso del título anticipa «Starting NEW GAME will erase»; la UI real solo escribe tras elegir guardar y confirmar la sobrescritura, como verificó el caso dirigido. No declarar 1.1 terminada. Los párrafos anteriores marcados como planificación/checkpoint son históricos.

## 1.1 — evidencia nueva y límite v14 (2026-12-03)

El inspector de `SavePatch.py` ya enumera los cinco `WarpData` de SaveBlock1 (offsets `0x04`, `0x0C`, `0x14`, `0x1C`, `0x24`) sin `KeyError`; `--check` e inspección de v16/v15 pasaron. Estos cinco desplazamientos coinciden con la definición y comentarios de `include/global.h`; no se repitió la sonda ABI 44/44 porque ningún struct cambió.

La fixture propia con PC, bolsa, correo e identidades no triviales pasó guardado/Continue tras reinicio (13/13) y un examen independiente de flash confirma nuevo contador y persistencia de Potion ×7/×9, palabra de correo 1, item de correo 200, versión 16 y `AMND`. Evidencia `phase1-1-save-payload-persistence2.log` y `phase1-1-save-payload-postflight.log`. La prueba verifica un registro de correo persistente; no demuestra todos los enlaces posibles entre correo y Pokémon.

**v14 auténtica:** no apareció en fixtures existentes ni en los tres archivos de evidencia Fase 0. `original-layout-v14-derived.sav` parte de una partida v15 original, cambia la versión a 14 y recalcula sus checksums: prueba rechazo 6/6 y flash idéntica (SHA-256 `ec5fb5e1f211b23e393a52e14f8e23229078d691d087d56988bbaf3a38cbe79d`), pero **conserva la geometría v15**. Diferencia conocida: v14 carecía del campo de título de cinta v15; la antigua `MigrateV14RibbonTitles` lo limpiaba en equipo, cajas, fusiones y guarderías. Los tamaños/desplazamientos exactos de una partida escrita por un ejecutable v14 real no están acreditados. El rechazo v16 se comprueba antes de `CopyPartyAndObjectsFromSave`; la prueba de slot histórico fabricado en `test/save.c` complementará esta evidencia si termina.

**Propuesta de aceptación alternativa, pendiente de autorización:** si no se obtiene una fixture auténtica v14 razonablemente, aceptar el contrato 1.1 con la prueba de v14 derivada, la v15 original y el caso dirigido de slots históricos, dejando expresamente abierta la validación con una v14 real antes de afirmar compatibilidad/rechazo universal de ese layout. Riesgo residual: un patrón sectorial propio de v14 podría clasificarse como corrupto en vez de incompatible o elegir un slot distinto. No crear etiqueta estable basándose en esta propuesta sin aprobación del usuario. No se propone migración.

## 1.1 — valoración técnica final previa a decisión v14

`test/save.c` terminó **8/8 PASS**, incluyendo rechazo de versión 14 construida en prueba, distinción de versiones y sectores dañados, límites de IDs, persistencia de título y tamaños de bloques. Esto no sustituye una fixture auténtica v14. La v14 derivada de una partida v15 original pasó 6/6, y sus bytes de flash conservaron SHA-256 `ec5fb5e1f211b23e393a52e14f8e23229078d691d087d56988bbaf3a38cbe79d` antes y después; la v15 auténtica, marca incorrecta y versión futura también fueron rechazadas sin escritura en sus casos documentados. El motor v16 exige versión 16 y marca `AMND`; verifica versión antes de copiar equipo/objetos y rechaza versiones futuras.

Diferencia conocida: v15 introdujo el título de cinta en `BoxPokemon`; la antigua ruta v14→v15 limpiaba ese campo en equipo, cajas, fusiones y guarderías. La v14 derivada conserva geometría v15; no acredita tamaños, offsets ni selección de slots de un escritor v14 real. **Riesgo residual:** una v14 auténtica con geometría sectorial diferente podría mostrarse como corrupta o elegir un slot distinto en vez de mostrar el rechazo esperado. Propuesta pendiente de aprobación del usuario: aceptar 1.1 con la cobertura convergente actual, manteniendo explícitamente abierta esa validación histórica si una fixture auténtica aparece. Hasta recibir autorización, 1.1 y su etiqueta permanecen WIP. No se implementa migración.
