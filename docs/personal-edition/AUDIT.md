## 2.5 · Pruebas de la ola 3B

[El apartado 9 de Sinnoh](SINNOH.md#9-pruebas) distingue las pruebas ejecutadas de las que pertenecen a otros bloques. Se verificaron los 18 destinos y la denegación antes de la visita, los 66 centros de las cuatro regiones y las cinco copas. El verificador de catálogos ahora lee los nombres desde el byte 32 de `struct Trainer`. Antes confundía a Aaron y Byron al saltarse las primeras dos letras.

En copias en memoria, los controles rechazaron retirar Pueblo Hojaverde del mapa, cambiar la llegada de la Liga al norte, bloquear el mostrador con el informante y colocar un combatiente dentro de un Centro. El comparador de guardados detectó por separado ocho alteraciones en memoria del equipo, las cajas, la bolsa, el dinero, las medallas, la Pokédex, el progreso de Sinnoh y las MT. La accesibilidad estática deja 107 objetivos en mapas con cambios durante el juego. La prueba de los 700 días verifica el resultado y la ausencia de premios al no participar. Las victorias aceleradas de la Copa comprueban las transiciones y el pago, sin medir la dificultad.

## El juego termina en la 4.ª generación

El censo de la ROM acredita 550 IDs habilitados y 479 entradas nacionales, todas obtenibles, con 475 obligatorias. Desde la v2.3 están todas las familias de la 4.ª generación sin legendarios ni singulares. Los iniciales de Sinnoh, Gible y Rotom solo salen en la [Isla Privada](ISLA_PRIVADA.md#pokémon-salvajes). La Pokédex de Hoenn no cambia: 211 entradas. `AuditGenerationCap.py` no encuentra nada posterior a la 4.ª generación en Pokémon, rivales, tiendas, premios ni encuentros, salvo los objetos que se conservan a propósito. [Informe](CUARTA_GENERACION.md)

## Isla Privada — Auditoría de la isla

La auditoría encontró cinco fallos en la isla y la casa, ya corregidos. [Informe](ISLA_PRIVADA.md)

## 10.8 — Abierta

Corregida la desobediencia del equipo fuera de Hoenn, que afectaba a las dos ROM. Las pruebas automáticas no la detectaban porque sus Pokémon constan como obtenidos a nivel 5 o menos. Faltan las campañas jugadas por Franer. [Informe](PHASE10_8.md)

## 10.7 — Estabilización técnica

Se corrigen cuatro fallos que afectaban a las dos ROM y se revisan los 125 recorridos de mGBA pendientes desde 10.2. La validación en el ordenador pasa de 33 a 44 de 44. Faltan las campañas jugadas por Franer (10.8) y el cierre de RF-02, RF-03, RF-04 y RF-19 (10.9). [Informe](PHASE10_7.md)

## 10.6 — RF-18, revisión del idioma, y RF-02

La ROM española queda revisada entera, con 640 textos corregidos y un teclado que admite Ñ, Ü y tildes. Arceus sigue excluido en las dos ROM. Faltan la estabilización técnica (10.7) y las campañas jugadas por Franer (10.8). [Informe](PHASE10_6.md)

## 10.5 — RF-18 y RF-03.b, Johto

La historia de Johto, sus entrenadores y su Diario de Historia quedan resueltos en la ROM española. La campaña se ha recorrido entera en las dos ROM. Se corrige un bloqueo de la historia en Pueblo Primavera que venía de 1.4 y afectaba a las dos. Faltan la revisión del idioma (10.6) y las campañas jugadas por Franer (10.8). [Informe](PHASE10_5.md)

## 10.4 — RF-18, Kanto e Islas Sete

La historia de Kanto y de las Islas Sete, sus entrenadores y su Diario de Historia quedan resueltos en la ROM española. La campaña se ha recorrido entera en las dos ROM (83/83 en cada una). Faltan Johto (10.5), la revisión del idioma (10.6) y las campañas jugadas por Franer (10.8). [Informe](PHASE10_4.md)

## 10.3 — RF-18, Hoenn y textos comunes

Los diálogos y la historia de Hoenn, los textos comunes y las funciones propias quedan resueltos en la ROM española. La campaña de Hoenn se ha recorrido entera en las dos ROM con un jugador automático (87/87 en cada una). Faltan Kanto (10.4), Johto (10.5), la revisión del idioma (10.6) y las campañas jugadas por Franer (10.8). [Informe](PHASE10_3.md)

## 10.2 — RF-18, sistema y combate

RF-18.b y la parte de menús, combate, carta regional, caracteres y anchos de RF-18.a y RF-18.c quedan resueltas en la ROM española. Faltan los diálogos y las historias (10.3 a 10.5) y la revisión final (10.6). [Informe](PHASE10_2.md)

## 10.1 — RF-18 y P-09

El inventario delimita RF-18 en 310.218 palabras repartidas entre 10.2 y 10.5. P-09 queda resuelta como español de España. RF-18 sigue pendiente hasta completar la traducción. [Informe](PHASE10_1.md)

## 9.2 — RF-15 y RF-36

El inventario enlazado acredita 430 entradas obtenibles en solitario, incluidas las 426 obligatorias y cuatro singulares opcionales. Se conservan 214 entradas regionales de Hoenn y el umbral internacional de 107 capturas. RF-36 incorpora las tablas DexNav y presenta los métodos evolutivos jugables en las páginas existentes. [Rutas y pruebas](PHASE9_2.md)

## Fase 9 — Trazabilidad de RF-34

RF-34 queda retirado por decisión expresa y conserva su identificador histórico. El acceso a cajas y al banco sigue disponible en los PC existentes. [O-11, D-11 y alcance de la retirada](DECISIONS.md#fase-9--retirada-del-pc-remoto)

## 9.1 — RF-15, RF-36, V32-13, O-12 y P-01

El censo de ROM, fuentes y requisitos distingue 591 IDs habilitados, 430 entradas nacionales y 426 obligatorias. RF-15 queda auditado con 25 faltas obligatorias. RF-36 conserva la interfaz e identifica diferencias entre las tablas de DexNav, la página de área y las rutas de evolución disponibles. [Censo y evidencias](PHASE9_1.md)

## 8.5 — RF-16, RF-26, RF-31 y RF-32

La regresión confirma la independencia de los cuatro intentos diarios y premios, la entrega de 10/30 M ₽ íntegros al banco, el interés y el ahorro ordinario. La validación conserva la reanudación del Mundial anterior y el acceso al Domo convencional. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — RF-32, V32-12, O-06, V32-P04 y D-12

El Mundial diario se acredita con 32 participantes, cinco rondas y 37 personajes elegibles por edición. Los equipos completos se cargan al combatir. Se conserva el derecho al premio íntegro hasta el abono y la reanudación del Mundial anterior. [Informe](PHASE8_4.md)

## 8.3 — RF-31, V32-12, O-06, V32-P04 y D-12

La integración regional usa tres terminales existentes y 38 equipos completos acreditados. El cuadro de ocho plazas, los combates, el intento diario y el premio persistente llegan a las rutas jugables de cada región. RF-32 se acredita posteriormente en 8.4. [Informe](PHASE8_3.md)

## 8.2 — RF-31, RF-32, V32-12, O-06, V32-P04 y D-12

Quedan acreditadas las reglas del motor eliminatorio y el vínculo entre la victoria, el derecho persistente y el abono bancario. La validación utiliza los especiales desde la ROM de juego. Los entrenadores, equipos, reglas de combate e interfaces de los torneos jugables pertenecen a la integración posterior. [Informe](PHASE8_2.md)

## 8.1 — RF-16, V32-11 y O-01 acreditados

Las modalidades abiertas sortean equipos completos al tamaño y tipo que determinan sus reglas. Nivel 50 y Little Cup conservan sus listas. Las 22 plantillas nuevas cubren huecos documentados. Se conservan Simulación de líderes, recompensas y formatos originales. [Auditoría de equipos](PHASE8_1.md)

## 7.9 — auditoría integrada de RF-24, RF-25, RF-26, RF-27 y RF-37

Se acreditan los servicios domésticos en su alcance aprobado, el uso del equipo global y la recuperación conjunta de la generación anterior. El servicio bancario de premios tiene pruebas de abono completo o pendiente. La integración con campeonatos sigue pendiente. El resultado histórico de recuerdo regional permanece en 6/29. [Informe y trazabilidad](PHASE7_CLOSE.md)

## 7.8 — RF-37, V32-08 y ajuste del huevo inicial

Hoenn, Johto e Isla Prima comparten dos plazas de crianza. Ruta 5 mantiene su plaza de entrenamiento separada. Se validan identidad, herencia, costes, viajes y recuperación. Los 100 pasos corresponden al inicial de Latios o Latias y los huevos ordinarios conservan los ciclos. [Informe y evidencias](PHASE7_8.md#cierre-estable-y-regla-de-100-pasos)

## 7.7 — RF-26, V32-09, V32-P04 y V32-P05

Ahorro del 25 % global, capacidad de ambos saldos y contrato de premios acreditados. Se conservan los intereses de D-07. RF-26 mantiene pendiente la conexión del servicio con el resultado y el derecho de cobro de los campeonatos. [Cierre y evidencias](PHASE7_7.md)

## 7.6 — RF-26, V32-09 y D-07

Se acredita el interés diario compuesto, los periodos largos, los retrocesos, la saturación, las transferencias, los pagos y la persistencia. RF-26 y V32-09 siguen parciales por el ahorro y los premios. Se conservan las pruebas y decisiones anteriores sobre el banco. [Cierre y evidencias](PHASE7_6.md)

## 7.5 — cierre de RF-27

RF-27 y V32-07 quedan acreditados mediante el editor doméstico, con límites legales, identidad por ranura y persistencia. D-08 se aplica sin introducir entrenamiento temporal. El objeto portátil conserva su acceso original. [Cierre y evidencias](PHASE7_5.md)

## 7.4 — cierre de RF-25 y D-06

RF-25.a se acredita para las 28 ubicaciones mediante el ciclo de plantar, regar, cosechar y replantar. RF-25.b incluye viajes, dos slots y restauración conjunta con el inventario. RF-25.c conserva los tiempos de Gen 3 mediante el reloj de la Fase 2 y los efectos del clima compatibles. RF-25.d conserva la cosecha madura hasta recogerla. La aprobación del 2026-12-18 cierra el alcance de 7.4 sobre el candidato `d81fe785`. [Cierre y evidencias](PHASE7_4.md#cierre-estable)

## 7.3 — trazabilidad de la interacción individual

El cierre dirigido de RF-24 y V32-06 acredita la selección por casilla y ranura del equipo activo, los iconos y las animaciones del ejemplar seleccionado y la reanudación del paseo. Los casos de 7.3 confirman las tres franjas de amistad y la única oportunidad de regalo compartida entre la parcela y el acompañante. [Matriz de requisitos y evidencia](PHASE7_3.md#interacción-y-trazabilidad)

## 7.2 — trazabilidad de RF-24 y V32-06

Quedan acreditados la representación exclusiva del equipo activo, el vínculo de cada objeto temporal con su ranura, el movimiento con colisiones y la restauración del acompañante. Los casos con seis sprites grandes, cambios del equipo y recuperación del guardado forman parte de las 97/97 comprobaciones del candidato aprobado. [Matriz de requisitos y evidencia](PHASE7_2.md#cierre-estable)

## 7.1 — integración de parcela y aislamiento de recursos

`PrivateIsland_Garden` ocupa el mapa 0x6503 y el layout 1048, añadidos al final de sus registros. El único acceso procede del chalet adquirido. Las 28 posiciones admiten acercamiento con plantas sólidas y el paisaje cierra todos los bordes. Las comprobaciones de Rustboro preservan sus definiciones, índices y paletas existentes. La previsión de saturación de objetos y sprites para los servicios futuros figura en la [auditoría de 7.1](PHASE7_1.md).

## 6.9 — trazabilidad y regresión de la Fase 6

El [informe de cierre](PHASE6_CLOSE.md) inventaría la evidencia de 6.1–6.8 y distingue los resultados nuevos. La transición de PC convencional a las dos compras y a los servicios del chalet acredita la integración económica y residencial con la base secreta decorada. Los informes estáticos reproducen las excepciones heredadas. El cierre conserva los recursos, el código jugable y el maestro v3.3.

## 6.8 — diagnóstico de las suites de bases secretas

El 9/26 de SecretBaseTerrains de 5.4 combinaba una fila fija del viejo menú de equipo, la dependencia del menú de depuración y pruebas posteriores abortadas o mal preparadas. El repertorio actual obtiene Daño Secreto por compatibilidad y su acción se elige por identificador 40. Las dos suites parten ahora de Continue en una copia propia y llegan instrumentalmente a las aproximaciones originales. Los diálogos, animaciones, decisiones, muebles, puertas, traslados y guardados se prueban con el mando. El primer fallo del Pase del Hub correspondía a una partida con chalet pero sin la autorización internacional de Abedul ni la Pokédex exigida. Se preparan esos requisitos para probar el viaje.

`secretBases[0]` es la única base propia. Las rutinas de creación y traslado operan sobre esa entrada. La decoración escribe sus arrays propios o los de la habitación del jugador según el contexto. Compras y ferri usan las banderas residenciales y el banco. Los recorridos en ambas direcciones entre esas funcionalidades comprobaron la separación. La comprobación estática de Isla Privada confirma que la cueva decorativa conserva su colisión y carece de evento de base secreta. La validación dirigida no detectó un defecto funcional que requiriera modificar el motor.

## 6.7 — alcance de RF-13 y RF-26

RF-13 acredita cama matrimonial y PC global. La configuración GEN_LATEST del Centro Pokémon también permitiría curar las cajas y recargar la teracristalización. La cama llama únicamente al bucle compartido de curación del equipo activo, con la actualización original del acompañante. El PC se identifica con MB_PC, enlaza con EventScript_PC y hereda las condiciones de Hall de la Fama, cajas, objetos, correo y las operaciones bancarias de RF-26. La validación conserva la huella y paletas del mobiliario, la fachada, los warps y las 260 colisiones y elevaciones.

## 6.6 — auditoría de la revisión gráfica

Cierre dirigido de la vivienda amueblada y accesible de RF-11, conforme a V32-05 y O-07. El usuario aprobó el candidato `37475225`. D-04 conserva pendiente la parcela. RF-13 conserva pendientes las funciones de cama y PC.

Las dos habitaciones conservan 13 × 10, IDs 0x6501 y 0x6502, layouts 1046 y 1047, coordenadas, warps y colisiones y elevaciones de las 260 casillas. La puerta de un metatile de cada planta está en (10,1). Pisarla lleva a (10,2) de la otra planta mirando al sur. El umbral sur conserva el warp (6,9). La puerta trasera (6,1) sigue cerrada y el pasillo del PC es transitable con acompañante. El exterior, la compra bancaria, el ferri y los gráficos compartidos conservan sus fuentes.

Los interiores reutilizan el fondo primario de edificios, cuatro piezas de estantería de GenericBuilding y el mecanismo de las puertas de madera de Ciudad Calagua. Las piezas residenciales nuevas diferencian cocina, mesa y sillas, salón, PC sobre escritorio, dormitorio y consola. La revisión de ambas imágenes completas y las capturas nativas cubrió las paredes bajas, los umbrales, el mobiliario y la animación de las dos puertas. Las capturas de revisión se conservan localmente en /workspace/shared/Adventura-6.6-Revision/.

## 6.6 — accesos, mobiliario y recursos del candidato

| Puerta o posición | Mapa y coordenadas | Destino o uso |
|---|---|---|
| Entrada desde el camino (48,34) | Isla `0x6500`, puerta (48,33) | Planta baja (6,9), mirando norte |
| Puerta sur | Planta baja `0x6501`, (6,9), warp 0 | Puerta de la isla (48,33), con salida a (48,34) mirando sur |
| Puerta noreste | Planta baja (10,1), warp 1 | Planta alta (10,1), con salida a (10,2) mirando sur |
| Puerta noreste | Planta alta `0x6502`, (10,1), warp 0 | Planta baja (10,1), con salida a (10,2) mirando sur |
| Puerta trasera | Planta baja (6,1), aproximación (6,2) | Cerrada hasta Fase 7 |
| PC | Planta baja (2,7), aproximación (2,8) | Pasillo libre en x=1, y=6–8 |
| Cama, armario y consola | Planta alta | Aproximaciones (3,6), (1,2) y (10,5), respectivamente |

Layouts añadidos al final en 1046 y 1047. Mapas añadidos al grupo residencial tras el exterior. Se usa `MB_NON_ANIMATED_DOOR` en la puerta exterior y la conexión entre plantas. La salida sur conserva el comportamiento original de flecha. La carga del exterior abre únicamente (48,33) al comprobar las dos banderas de propiedad. Con la isla sin chalet, ese punto vuelve al terreno base incluso después de cargar la vista guardada. No se toca el blockdata del exterior, el binario de 54 casillas, los píxeles, las paletas, el banco ni el ferri.

Las dos estancias usan el primario original Building y un secundario propio compartido entre ambas. El secundario adapta piezas del original GenericBuilding para electrodomésticos y estanterías, y aporta suelo de tablones, carpintería, puertas, cama con dos almohadas, tapicería y otros detalles a escala GBA. Los mapas originales conservan sus gráficos. La comprobación de límites valida el secundario y los dos bordes. Los cuatro servicios conservan sus superficies sólidas y zonas de aproximación. La pareja de warps se probó en ambos sentidos, con seguimiento y sin duplicación del objeto acompañante.

## 6.5 — compra y construcción exterior del chalet

**Transacción.** Isla y chalet usan el mismo flujo de cotización, comprobación y débito. La compra adicional requiere la Liga de Hoenn, la bandera de Isla Privada y un banco abierto con fondos suficientes. El débito y `FLAG_ADVENTURA_PRIVATE_ISLAND_CHALET` se actualizan en una llamada síncrona. La fila 8 se añade solo al tablero regular de propietarios mientras el chalet siga pendiente. Los códigos de los destinos anteriores y la fila de Isla Privada conservan su significado. El máximo de nueve filas usa el tablero desplazable original.

**Guardado.** 0xDD9 corresponde al bit 1 del byte 443 de `SaveBlock1.flags` (0x174F de SaveBlock1). La revisión de referencias directas y desplazamientos del banco confirmó que estaba libre en 6.4, fuera del rango temporal y diario y de los bloques de equipos regionales. `PrivateIsland_HasChalet` exige también la bandera de Isla Privada. Un bit de chalet huérfano no permite construir y se limpia si se compra por primera vez la isla.

**Fachada.** La carga del mapa aplica 54 entradas al búfer existente en (44,28)–(52,33). El blockdata, el layout, el relieve y los scripts de retorno de la isla original se conservan. Se conserva la elevación 4, se añade colisión al edificio y se llega a (48,34) desde el camino y las escaleras. La puerta en (48,33) es sólida y de comportamiento normal hasta disponer del interior. El estado se aplica también tras restaurar la vista guardada en Continue.

**Gráficos compartidos.** Se reutilizan el suelo y el camino de GeneralNight, su paleta floral y las capas, carga y animaciones de GeneralNight/Rustboro. Para conservar la silueta y detalles del plano se añadieron piezas de piedra, teja, ventanas, madera, chimenea y jardineras, con 133 tiles únicos de 8 × 8 tras reutilizar reflejos y repeticiones. Se ocuparon posiciones libres de referencias previas y animaciones en Rustboro, una paleta secundaria vacante y 50 metatiles al final de las dos tablas. Las referencias de los nueve layouts que comparten Rustboro se mantienen. La prueba estática compara sus recursos originales y la prueba Lua compara las 7.360 casillas en juego entre ambos estados.

## 6.4 — RF-11, adquisición y acceso de Isla Privada

**Transacción.** `PrivateIsland_TryPurchase` revalida la Liga de Hoenn, la ausencia de propiedad, el estado de la cuenta y la capacidad de débito. `Bank_Debit` vuelve a comprobar la operación. Tras el débito, `FlagSet` actualiza la propiedad en la misma llamada síncrona. La confirmación previa es del jugador. La cotización usa `Bank_GetAccount` y `Bank_FormatBalance`. El efectivo y las reglas bancarias conservan sus rutas.

**Bandera existente.** `FLAG_ADVENTURA_PRIVATE_ISLAND_OWNED` ocupa el bit 0 del byte 443 de `SaveBlock1.flags` (0x174F de SaveBlock1). El valor 0xDD8 estaba identificado como libre. Se revisaron sus referencias directas y las asignaciones del banco regional, el borrado inicial de SaveBlock1 y los rangos de reinicio temporal y diario. El bit pertenece al banco persistente común fuera de esos rangos y del almacenamiento de equipos regionales. La partida propia de 6.2 y la nueva comienzan con el bit apagado. El débito y el bit se escriben conjuntamente al guardar por la vía ordinaria.

**Rutas.** El tablero regular conserva los códigos originales 0–6 y añade el servicio 7. El mismo listado alimenta la ventana corta y la desplazable de hasta ocho destinos. Las ramas de primera presentación mantienen sus códigos y filtros. Tras validar propiedad y Liga, la rama residencial reutiliza `PlayBoarding` y su warp exclusivo a (45,68). La escritura de `VAR_FERRY_DEPARTURE` se mantiene en las ramas originales. Calagua y la isla conservan el contexto Hoenn y el retorno existente. La sección de la isla sigue excluida de destinos de Vuelo y Teletransporte.

`VerifyPrivateIsland.py` verifica la única entrada por ferri con guardia, el retorno, la conectividad y la igualdad del mapa, el borde y el blockdata con el rediseño aprobado. Los tilesets y los registros de mapas permanecen intactos. `TEST_PLAN.md` identifica la cobertura real y la reutilizada. RF-11 acredita compra y acceso. El chalet y la parcela quedan pendientes.

## 6.3 — RF-11, V32-05, O-07 y D-04 en alcance dirigido

**Mapa e identificadores.** `MAP_PRIVATE_ISLAND_EXTERIOR` ocupa el grupo 101, índice 0 (`0x6500`). `LAYOUT_PRIVATE_ISLAND_EXTERIOR` es 1045. `MAPSEC_PRIVATE_ISLAND` es 267, detrás de `MAPSEC_NONE` (266), con ancho y alto cero en la carta. Se conservan los números anteriores de mapa, layout y sección. El generador declara el antiguo centinela en su posición explícita. `GetMapName` reconoce la sección nueva para el rótulo en el campo. Los límites de la carta y del selector conservan sus comprobaciones.

**Exterior.** El rediseño reutiliza `GeneralNight` y `Rustboro`, los tilesets de Isla del Sur, con camino de arena, césped común, vegetación, rocas, escaleras, muelle y agua animada. `MAP_TYPE_ROUTE` mantiene el reloj virtual, la iluminación y el clima exterior. No hay encuentros, entrenadores, premios propios, conexiones ni warps de salida automática. Los únicos actores del mapa son el marinero y el barco. No se añade código de ejecución por fotograma.

| Lugar | Referencia en metatiles (x, y), origen superior izquierdo |
|---|---|
| Llegada desde ferri | (45,68), en el centro del muelle |
| Marinero de retorno y ferri | (45,69) y (45,72) |
| Playa, camino bajo y terraza media | (45,63), (47,56) y (40,45) |
| Escaleras, esquina superior izquierda | (25,49), (47,53), (66,50) de 2 × 2 y (45,40), (62,37) de 2 × 3 |
| Cascada y estanque | x19–21 / y36–39 entre las dos pozas y (65,45) en el este |
| Solar del chalet y fachada futura | x42–54 / y26–33, con acceso por (48,34) |
| Atraque continental de regreso | `MAP_LILYCOVE_CITY_HARBOR` (8,11) |

**Revisión gráfica sobre `33939bc0`.** Cambian los índices de 872 de 7.360 casillas. Se ajustaron los encuentros de arena y césped, los pies de escalera, las sombras de las paredes, los solapes del relieve norte y el apoyo de las rocas. Se cerraron los contornos de las orillas, incluido el sur del estanque. El borde superior derecho de Cascada usa `0xBC`. Se mantienen los 113 árboles de 2 × 2, el solar y las cinco escaleras.

Rustboro conserva las 350 entradas anteriores y sus atributos. Se añaden al final 23 combinaciones de piezas originales de 8 × 8, índices `0x35E–0x374`. Ocho suavizan el límite de profundidad, doce resuelven orillas y tres cubren la roca en agua, un tramo de camino y una cresta. Se reutilizan las dos capas, las paletas, las animaciones y los reflejos de hardware. Los otros ocho layouts Rustboro quedan fuera de ese intervalo. La comprobación estática contrasta cada colisión y elevación contra el rediseño previo, además del comportamiento de todas las casillas transitables.

**Revisión gráfica sobre `d21c817f`.** Se retocaron los índices de 290 casillas. Cuarenta y tres árboles pequeños recuperan una copa y una base en metatiles contiguos. Otras 86 piezas muestran una copa compacta con tronco y sombra en su misma casilla. Las copas sueltas sobre roca dieron paso a remates de pared. Los 113 árboles de 2 × 2 conservan sus posiciones y usan variantes de luz o sombra según el terreno. Se corrigieron los remates de los bloques de roca, el pie de escaleras, la doble pared de Cascada y los empalmes de espuma en ambos extremos de la playa.

El ajuste usa seis composiciones adicionales de Rustboro, dos combinaciones de orilla ya exclusivas de la isla y recursos de 8 × 8 existentes. El límite oceánico mantiene la distinción de agua clara y oscura. El cambio de tonalidad bajo los extremos del muelle afecta solo a su sombra. La llegada sigue siendo instrumental y el regreso usa el ferri de la isla.

**Revisión del pie de monte sobre `60e5a2b3`.** Las 302 casillas retocadas están dentro de x18–76 / y17–26 y ya estaban bloqueadas. Al oeste, se alternan grupos de árboles con rocas y arbustos en el arranque de la ladera. El sector central muestra remates completos de roca entre los grupos altos. Al este, la pared desciende en tramos hacia grupos de distinta altura. Se tomó como referencia la transición de roca a vegetación de Ruta 119. El censo registra 72 árboles grandes completos, 50 copas pequeñas con su base en la fila inferior y 100 ejemplares compactos con tronco y sombra. Las casillas transitables y todas las tablas de metatiles coinciden byte a byte con la revisión anterior.

**Revisión visual v3 sobre `2e54c70d`.** La figura 4 del documento coincide píxel por píxel con el render del checkpoint de partida. Se corrigieron los nueve montículos de la figura 1 y las dos repeticiones de la misma composición. Se consultaron las uniones completas de roca de Ruta 110 y la cima del Monte Pírico. El remate frontal se reparte entre las dos mitades de 8 px de los metatiles, enlaza con el flanco correspondiente y termina sobre su propio pie. Se conservó la doble altura del montículo occidental y el remate de arena de la formación de playa.

Se revisaron las marcas de los tres sectores norte y los detalles de la figura 3. En A se ensanchó gráficamente el apoyo del lomo dentro de su huella. En B la superficie comparte continuidad con la cornisa adyacente y termina sobre un pie completo. En C se remató un saliente suelto como parte de la cara frontal. En D se comprobaron bases, sombras y arbustos. Ocho árboles grandes volvieron a las zonas ya bloqueadas del pie de monte después de corregir las formas rocosas. No se repintó la cascada ni el estanque. La vista de Surf al norte pertenece a la navegación prevista. El paquete visual contiene una relación por marca y recortes comparables de las figuras 1–3.

El cambio comprende 215 casillas. La casilla transitable (28,33) conserva su elevación, colisión y comportamiento. La definición de los metatiles anteriores coincide byte a byte. Se añaden ocho combinaciones que solo usa la isla y reutilizan al 100 % las piezas, paletas y capas gráficas de los metatiles originales.

**Franja norte sobre `17dd161f`.** La nueva indicación sustituye el entrelazado de copas y paredes. Se recompuso un solo cuerpo de roca bajo la cima, con tres plataformas ya apoyadas sobre roca, un frente continuo y pies escalonados siguiendo la ladera. Debajo quedó un suelo verde que separa el último remate de las copas. El bosque utiliza árboles completos de 2 × 2 y ejemplares compactos con tronco en los puntos estrechos. Se respetan las plantas fuera de la franja y se retira la pieza completa cuando una copa o un tronco coincide con el borde de la marca.

Los 380 cambios de blockdata están en casillas terrestres que ya eran sólidas. El límite se basó en la marca roja en tierra. Se incluyó el árbol alto del borde central y el remate de un tronco en el extremo oriental para evitar piezas partidas. Se mantienen los índices y atributos de Rustboro, sin nuevas composiciones. El mapa conserva 68 árboles grandes completos y 37 parejas de copa y tronco. Las comparativas de montículos v3 siguen disponibles en el checkpoint previo.

**Fila mixta sobre `4cfb023c`.** Se retocaron 35 casillas de la tercera propuesta según las marcas. El arco de la cueva ocupa (31, 20) y (31, 21). La boca usa el dibujo de la entrada original con atributo `MB_NORMAL` y la colisión sólida existente. El mapa carece de warp o entrada asociada. Se mantuvo la hilera de árboles grandes en la línea amarilla y se completó el extremo de dicha hilera. La línea azul abarca x34–49 en y25 y utiliza ejemplares compactos. En esas casillas se mantuvo el comportamiento del suelo, incluida la posibilidad de caminar en la pradera. El guardado, las elevaciones, los accesos y el trazado permanecen byte a byte en sus respectivos datos.

**Desniveles.** La playa y la terraza intermedia conservan elevación 3, necesaria para desembarcar. El primer desnivel lo marcan las paredes con colisión y tres escaleras. Las otras dos escaleras, de elevación 0, comunican con la pradera superior de elevación 4. La montaña es paisajística. Árboles fijos y roca sólida la aíslan por tierra y mar. No hay árboles cortables, paredes escalables ni aterrizajes en la cima.

**Navegación.** Agua de elevación 1 con metatile claro `0x170` y variantes costeras. El océano oscuro usa `0x1571` y variantes con colisión. El borde exterior mantiene exclusivamente `0x1571`. En los giros del límite de Surf se cambia como máximo un cuadrante de cuatro entre agua clara y oscura. El contorno sigue siendo escalonado a escala de 8 píxeles. Las rocas marinas aparecen en grupos aislados. El estanque oriental y el curso occidental están separados del mar. Las tres columnas contiguas de Cascada permiten subir desde el arroyo y bajar desde la poza superior, sin desembarco junto a la montaña. La comprobación de límites cubre los cuatro vecinos de cada casilla navegable. El banco, los movimientos, las medallas y las reglas del acompañante continúan intactos.

**Conexión para 6.4.** `LilycoveCity_Harbor_EventScript_FerryAttendant` ya exige `FLAG_HOENN_CHAMPION`. Después de ese control, la ruta regular pasa por `LilycoveCity_Harbor_EventScript_FerryRegularLocationSelect`, `ScriptMenu_CreateLilycoveSSTidalMultichoice` y `GetLilycoveSSTidalSelection`. Integrar allí una opción filtrada por propiedad adquirida o un acceso separado dentro del mismo guion. Preservar los casos 0–6, la rama de primera presentación de billetes y la condición original de Scott para el Frente Batalla. Para embarcar, reutilizar la animación común a partir de `LilycoveCity_Harbor_EventScript_BoardFerry`, evitando su escritura de `VAR_FERRY_DEPARTURE` para el viaje residencial. La llegada tendrá como destino (45,68). En 6.3 el puerto continental conserva todas sus rutas. El marinero insular confirma la vuelta y fija directamente el puerto de origen. El caso real conserva el marcador de un viaje de evento y el punto de reaparición de Hoenn, con el acceso internacional cerrado.

**Destinos residenciales futuros.** Referencia de aterrizaje (45,43) en suelo transitable, separada del marinero. La sección de la isla está reservada solo para identificación. Para incorporarla a la carta de Hoenn habrá que seleccionar una celda válida, revisar las comparaciones de `RegionMap_SetDestination` y de la inicialización de la carta que excluyen las secciones a partir del centinela 266, y conectar la propiedad y el descubrimiento tras el primer ferri con `FilterFlyDestination`. `SetWarpDestinationForTeleport` puede evaluar en su futura integración el acceso legítimo y el destino residencial, preservando la curación y el whiteout originales. El futuro chalet enlazará desde su puerta trasera con una parcela independiente. `ChooseFollowerAction`, el individuo real y la oportunidad compartida de regalo son los puntos de reutilización para sus residentes.

**Validación de alcance.** Se añadió una comprobación específica de numeración, colisión, conectividad y referencias. El fallo general de `ValidateMapEvents` sobre la excepción obsoleta de `VAR_DIFFICULTY` es idéntico en 6.2 y 6.3. `ValidateRegionMap` conserva los siete ajustes de cartas ya esperados. `ValidateLandings` conserva el único escape conocido en Ruta 26. Los resultados nuevos y la reutilización de evidencias están en `TEST_PLAN.md`.

## 6.2 — banco desde los PC y trazabilidad

| Ruta | Integración y alcance validado |
|---|---|
| PC convencional de Hoenn, Johto y Kanto | `EventScript_PC` conserva su menú, los índices originales, el visor del Hall de la Fama y su cierre. Banco está en el menú personal, entre Correo y Apagar. Se probó antes y después del indicador de Liga, y se completó el viaje con operaciones de las tres regiones. |
| PC domésticos | `BedroomPC` mantiene las tablas regionales. En Hoenn, Decoración sigue antes de Banco. Pueblo Primavera y Pueblo Paleta comparten el repertorio personal de cuatro filas y mantienen sus propios guiones de apagado. Se probaron los cuatro dormitorios y la variante femenina de Johto. |
| PC especiales | Las bases secretas conservan los menús especializados de decoración, traslado, registro y mezcla. No son PC personales. Los accesos directos al almacenamiento, las terminales de intercambio o competición y los guiones ajenos a `PlayerPC` y `BedroomPC` mantienen sus funciones. |
| RF-26 y O-08 | Apertura gratuita y explícita con Sí/No, consulta continua, ingreso y retirada desde la cartera. Cuenta global, sin requisitos previos y sin servicios físicos. RF-26 sigue parcial hasta los servicios de Fase 7. |
| V32-P05 | Se completa la acreditación dirigida de la interfaz. Capturas GBA de 240×160 muestran 999999999 con el símbolo monetario y el efectivo en la misma ventana, un importe de seis cifras y la confirmación. |

Se eligió el menú personal porque es la ruta común a los PC de centro, domésticos y alojamientos con servicios personales. La altura sale del número real de filas. La tabla de acciones mantiene los índices originales de almacenamiento, correo y decoración, y el apagado doméstico sigue identificado por la tabla y el mapa. El banco vuelve al menú personal usando la misma tarea, y el guion existente restaura el menú principal o apaga el PC. Los menús, fuentes, marcos, efectos y Sí/No son los del motor.

La ventana muestra efectivo y saldo con `Bank_FormatBalance`, el símbolo existente y sin separadores de miles. El selector usa ←/→ para elegir la posición y ↑/↓ para cambiar por su potencia de diez. SELECT lleva al máximo de la operación. El usuario ve la cantidad y el límite. A con cero vuelve al menú, B cancela la edición y B o No en la confirmación vuelve a la edición. Sí/No comienza en No. Los selectores de tienda e inventario usan cantidades de 16 bits y saltos de diez. Se reutilizó su patrón de dirección y repetición con estado `u32` para seis cifras. El coste persistente sigue siendo el de 6.1.

`Bank_GetTransferLimit` calcula `min(efectivo, máximo bancario − saldo)` al ingresar y `min(saldo, máximo de efectivo − efectivo)` al retirar. `Bank_Transfer` revalida ambos extremos y el importe en la confirmación. Usa `Bank_Credit` o `Bank_Debit` y `SetMoney` en la misma llamada síncrona. El resultado solo se anuncia después de los dos cambios. Un importe cero, un importe superior al límite actual o datos inválidos no alteran las cantidades. El guardado es el ordinario. La apertura y los movimientos que están solo en RAM se pierden al salir sin guardar.

Los próximos consumidores pueden usar el débito directo de 6.1 para cada compra residencial de 50.000.000. Al cierre de 6.1 quedaban pendientes D-07, el ahorro automático, V32-P04 y D-11. No se asignaron offsets, menús ni mapas a esos servicios en 6.1. La decisión posterior cierra D-11 por eliminación.

## 6.1 — contrato bancario y trazabilidad

| Requisito | Acreditación y dependencia |
|---|---|
| RF-26, cuenta | Cuenta global separada del efectivo. `bank.c` valida apertura, lectura, capacidad, fondos, abonos y débitos. La activación desde PC, las transferencias y los servicios posteriores siguen pendientes. |
| V32-P05 | `u32` capaz de conservar y operar con 999.999.999. Se verifican nueve cifras con el conversor del motor. El ancho final, teclado y ventanas quedan para 6.2. |
| RF-11 a RF-13 y torneos | El contrato permite débitos directos de 50.000.000 y créditos de 10.000.000 o 20.000.000 sin pasar por la cartera. Esta entrega no incorpora sus consumidores. |
| D-07, V32-P04 y D-11 | Pendientes en el corte histórico de 6.1. El estado vigente figura en [DECISIONS.md](DECISIONS.md). |

Se revisaron la cartera cifrada de SaveBlock1, las rutinas saturantes de `money.c`, las ventanas de tiendas, recompensas de combate, script y PC, el guardado regional, el almacenamiento Pokémon y las tablas de banderas. El efectivo conserva su límite y su código. Una bandera que pareciera libre tendría que garantizar ausencia de significado en partidas anteriores y coherencia con el saldo. Un único campo de SaveBlock2 resuelve ambas condiciones con una escritura, sin ocupar banderas. SaveBlock3 tenía más espacio, pero sus fragmentos quedan fuera del checksum sectorial. Su checksum regional existente cubre solo `RegionSave`. Usarlo habría requerido ampliar el esquema de integridad o incorporar un verificador adicional.

### Contrato para consumidores

- `Bank_GetAccount` devuelve cerrada, abierta o inválida. Cerrada informa 0; abierta puede informar 0. Si la palabra es inválida, deja intacta la salida. Los consumidores deben tratarla como un error explícito y conservar la palabra guardada.
- `Bank_OpenAccount` abre explícitamente a cero o confirma una cuenta existente sin tocar su saldo. Ante datos inválidos devuelve fallo. `Bank_CanCredit` y `Bank_CanDebit` permiten comprobar capacidad y fondos. `Bank_Credit` y `Bank_Debit` vuelven a validar antes de actualizar la palabra. No hay saturación ni operación parcial. El importe cero es un éxito sin efecto para una cuenta abierta válida. En los demás estados se rechaza.
- Las cantidades son `u32`. El crédito compara con `MAX_BANK_BALANCE - saldo` y el débito con el saldo disponible, antes de sumar o restar. En cerrado o inválido la comprobación corta antes de evaluar la aritmética. Las operaciones no cambian efectivo, clave, hora, región o ningún otro campo.
- `Bank_FormatBalance` escribe hasta nueve dígitos, más el terminador del motor, en un búfer local de al menos diez bytes. El consumidor podrá aplicar posición, símbolo o separadores en su propia ventana. Un valor fuera de rango deja intacto el búfer.
- Las operaciones solo garantizan atomicidad en RAM. La persistencia llega con el guardado ordinario. Las operaciones futuras de cartera, premios y propiedad deberán validar todos sus efectos antes de modificar el estado y conservar sus efectos relacionados en una misma generación de guardado. La prueba de recuperación descarga la generación anterior completa, sin reaplicar operaciones.

El reloj compartido sigue usando solo tiempo jugado, un día por 30 minutos y sin avance offline. Para el interés del 2 % se necesitará el último día acreditado y reglas aprobadas para redondeo, momento, reinicio, periodos largos y tope. El ahorro automático del 25 % de ganancias ordinarias requiere su ajuste y política de capacidad. La propiedad requiere estado propio y un débito junto al cambio de propiedad; la isla se habilita tras la Liga de Hoenn con independencia de la Pokédex internacional. Los premios requieren identidad de edición y estado de acreditación. Estos campos y políticas se decidirán en sus subtareas.

## 5.9 — trazabilidad y auditoría de la Fase 5

| Requisito y versión | Implementación y dependencias revisadas | Evidencia conservada, actualizada y límites |
|---|---|---|
| RF-06, 5.1 | Monturas y vuelo libre retirados. La bolsa conserva Sky Charm 891 inerte y Continue limpia sus atajos. Quedan los transportes y movimientos tradicionales. | Partida nueva, recepción retirada, carga de Sky Charm anterior y Select acreditados en 5.1. Los consumidores restantes de 891 solo conservan el objeto o limpian atajos. Regresión de juego nuevo en 5.2. La posible ampliación optativa sigue aplazada. |
| RF-06 y V32-P02, 5.2 | `bike.c` y los tres objetos originales comparten aceleración Mach y transiciones Acro. Los carriles conservan los guiones y restricciones. Los sprites, recursos de campo, colisiones y pasos se comparten con el seguimiento. | Se reutilizan las tres apariencias regionales, Bolsa, Select, montaje por guion y compatibilidad histórica. Se repitió la física de los tres objetos y se añadió la combinación con diálogo, Teletransporte y elección de acompañante. |
| RF-20, 5.3 | `FilterFlyDestination` y `SetFlyDestination` filtran la carta de origen, el descubrimiento, un aterrizaje válido y la confirmación final. Frente Batalla conserva su salida a Hoenn y las condiciones internacionales. | Se reutilizan 50 puntos auditados, Ciudad Colosalia, Frente Batalla, cartas insulares, restricciones argumentales y cancelaciones. Los resultados de la antigua comprobación local de medalla se sustituyen por 5.5 y el viaje integrado de 5.9. |
| RF-20 y V32-P02, 5.4 | `field_move.c` y el submenú comprueban las vías de aprendizaje por especie y forma, sin gastar PP o exigir que el movimiento, MT o MO se posean. Son 18 habilidades, con Esquema, excepciones aditivas y seis acciones ordinarias sin truncamiento. | Se reutilizan el máximo de Smeargle, las acciones efectivas y los 18 casos de la matriz de habilidades. Treparrocas conserva la evidencia con terreno temporal. Se repitió Daño Secreto y se amplió la prueba de Surf, Cascada, Buceo y Teletransporte. Decoración y mudanza de bases quedan fuera de esta evidencia. |
| RF-20 y P-06, 5.5 | `HasFieldMoveBadge` conserva la matriz por región, con Pluma, Tormenta o Trueno como única excepción global, en Vuelo. Los bloqueos de terreno, Gimnasios, Ligas, Abedul, ferri y hub conservan sus rutas. | Se reutilizan las nueve combinaciones controladas de medalla y carta, el rechazo para las demás habilidades regionales, las barreras originales y el umbral internacional exacto. 5.9 recorrió el ferri y las puertas, voló con Pluma en las cartas locales y guardó en Kanto. |
| RF-05, 5.6 | `SaveBlock2.followerSlot` (0x93), el intercambio y la compactación siguen al individuo. El seguimiento oculta o sustituye temporalmente al elegido; las salidas definitivas vuelven al modo automático. | Se reutilizan PC, evolución y forma, coincidencias PID/OT, equipo temporal, combate, curación y censo. Los cambios de mapa, la reordenación con Continue y el uso de habilidades por otro miembro se comprobaron en combinación. El tapiz giratorio ya tiene prueba sobre la ROM final. |
| RF-22, 5.7 | A llama al sistema de reacciones sobre el ejemplar visible. Caricias, regalos, inventario y amistad original operan dentro del guion existente y del intervalo de pasos independiente. | Se conservan las pruebas de identidad, amistad, alta en bolsa y rechazo con pila al máximo o bolsa llena. Los casos con dos terrenos simultáneos se acreditan con la corrección de 5.8. Se repitieron diálogo, sustituto consciente, regalo y Continue. |
| RF-23, 5.8 | Once categorías de emoción y dirección tomada del mensaje sorteado. Prioridad de regalos, reacciones de salud y ponderaciones de amistad originales. | Se reutilizan los sorteos C y el análisis de pesos, economía y límites de mensajes. Se repitió el caso direccional y se midieron interacciones después de bicicleta, Surf y Vuelo sobre la misma ROM de 5.8. |

La prueba de regresión utiliza la matriz de las 18 habilidades de 5.5 y el registro individual de efectos de 5.4. Las restricciones del terreno, las transferencias de PS de Amortiguador y Batido y los desbloqueos de Johto para Cabezazo y Torbellino se mantienen según dichos registros. La recarga del Buscapelea y la amistad por caminar se comprobaron junto al contador de regalos. La eclosión por pasos en bicicleta y los 191 puntos de amistad del huevo especial conservan su evidencia de `EggHatchBike` y de la Fase 3. La lógica de reloj, clima, encuentros visibles y salida de equipos temporales no cambió en 5.9.

### Puntos de integración futuros

- **Vuelo.** `region_map.c` dispone de `sFlyHealLocations`, `FilterFlyDestination` y `SetFlyDestination`. Un destino futuro puede reutilizar el registro de puntos de aterrizaje, un descubrimiento legítimo y la confirmación final. Cualquier viaje que toque el contexto regional debe conservar `RegionalTravel_PhysicalRegion`, `RegionalTravel_RecordDeparture` y las condiciones del hub. La carta de origen sigue vigente.
- **Teletransporte.** `SetUpFieldMove_Teleport`, `FldEff_TeleportWarpOut` y `SetWarpDestinationForTeleport` separan el contexto, el efecto y el punto seguro actual. Una vivienda futura puede integrarse en la resolución del destino tras comprobar compra y acceso. Hoy Teletransporte vuelve al último punto de cura.
- **Desplazamiento y parcela.** `MovePlayerOnBike`, las transiciones de avatar y `FieldMove_FindUser` son vías existentes. Para los objetos visuales, reutilizar `SpeciesToGraphicsInfo` y las rutinas de sprites y paletas. Se conservan 565 entradas gráficas directas y 26 sustitutos originales. Hay 15 entradas directas de 64×64 sujetas a la retirada original en interiores. Medir objetos, tiles OBJ, OAM y paletas con seis representaciones distintas antes de acreditar esa capacidad.
- **Interacción con el individuo.** `ChooseFollowerAction(ctx, mon, objEvent)` recibe el Pokémon y el objeto de campo. `data/scripts/follower.inc` contiene `applymovement` y `waitmovement` con `OBJ_EVENT_ID_FOLLOWER` en los guiones de corazones, salpicaduras, saltos, giros y otras emociones. Al reutilizarlos, resolver el objeto concreto del equipo activo en esas llamadas y mantener separados a los NPC argumentales. Una oportunidad por jugador después de 128 pasos seguirá siendo compartida aunque se muestren seis Pokémon. No se asignaron identificadores, datos persistentes o recursos a la futura parcela.

## 5.8 — auditoría dirigida de RF-23

| Emoción | Peso 0–80 | Peso 81–170 | Peso 171–255 | Textos básicos / entradas del grupo |
|---|---:|---:|---:|---:|
| Alegría | 10 | 20 | 30 | 31/33 |
| Neutral | 15 | 15 | 15 | 14/14 |
| Tristeza | 5 | 5 | 5 | 3/8 |
| Malestar | 15 | 5 | 5 | 3/4 |
| Enfado | 15 | 5 | 5 | 5/5 |
| Pensativa | 15 | 15 | 15 | 20/20 |
| Cariño | 0 | 20 | 30 | 10/10 |
| Sorpresa | 10 | 10 | 10 | 20/21 |
| Curiosidad | 10 | 10 | 10 | 7/7 |
| Musical | 15 | 20 | 20 | 14/15 |
| Envenenada | 0 | 0 | 0 | 1/1 |

Las sumas iniciales son 110, 125 y 145. Cada probabilidad inicial por categoría se aproxima al peso dividido por la suma. `AuditFollowerReactions.py` calcula la probabilidad exacta sobre las 65.536 salidas, incluido el sesgo pequeño del módulo. Alegría más cariño suman **9,0942 %** con 0 y 80, **32,0129 %** con 81 y 170 y **41,3818 %** con 171, 191 y 255. Si tristeza sube a 30, las mismas sumas son **7,4158 %**, **26,6724 %** y **35,2936 %**. Son probabilidades del sorteo de emoción antes del veneno y de las sustituciones de texto.

**Orden efectivo.** Primero se intenta el regalo si el intervalo está listo y el equipo es real. Después se sortean las emociones con las ponderaciones de amistad y salud. Tristeza pasa a 30 con menos del 50 % de PS o con parálisis. Por debajo del 20 % también entran las dos líneas de peligro de caída. El veneno fija inicialmente la categoría de envenenamiento salvo con Antídoto. Las líneas especiales de C, cuando se sortean, dependen de la emoción ya elegida. El sorteo de condiciones de guion tiene su propia puerta del 50 % y puede elegir otra emoción, incluso después de una reacción inicial de salud. La caricia tiene una probabilidad de 1 entre 5 cuando no gana el guion condicional y la emoción resultante es apta. Alegría y cariño producen la respuesta entusiasta. Las demás emociones aptas producen una respuesta reservada. Las conversaciones leen amistad, PS y estado. El incremento original al caminar, las evoluciones de amistad y los 191 puntos del huevo especial conservan sus rutas.

**Casos ambientales y seguridad.** Los predicados comprueban especie, tipos, estado, ubicación, terreno, clima, hora y música. La hora se dice con luz natural y cielo compatible, la lluvia diferencia a Pokémon de fuego y los gimnasios comparan tipos en la tabla de sedes original. La nieve conserva las reacciones generales y las condiciones específicas de hielo donde corresponden. Se verificaron los once grupos, sus cantidades positivas, los seis índices adicionales, las 32 entradas de guion y las 13 listas alternativas de dos a cuatro textos. El array de candidatos de C tiene 16 entradas para un máximo simultáneo de cinco. Todos los pesos condicionales efectivos son 1. Los scripts de reacción vuelven al epílogo original que espera el icono y el grito y libera al jugador. El efecto de icono retira su marca si el pool de sprites está lleno.

**Corrección demostrada.** Antes, al evaluar un segundo terreno coincidente, el predicado podía sobrescribir la dirección global del primer mensaje aun si el sorteo elegía conservarlo. En Littleroot, el texto del mar al este se mostró mirando al estanque al oeste. La evaluación conserva una dirección local por candidato y publica la del ganador. La corrección mantiene los textos, pesos y sorteos.

**Economía.** Las seis bayas se mantienen con igual peso, precio 20 y reventa 5 según `GetItemSellPrice` y la configuración del motor. Con espacio y conversación puntual, la espera nominal es 2.560, 1.280 y aproximadamente 853 pasos. La reventa esperada por 128 pasos es 0,25, 0,50 y 0,75 unidades monetarias. El valor esperado del regalo en el tramo alto es aproximadamente 5,86 por 1.000 pasos a precio de reventa. El techo por oportunidad individual es una baya de reventa 5. El sorteo nominal usa rangos de 16 bits, con cuantización inferior a una salida sobre 65.536 por frontera. El contador satura en 128, consume la oportunidad al intentar y se reinicia en Continue. Conserva el valor al cambiar de mapa, compañero, orden o menú. Los equipos temporales no acumulan ni entregan. Cada alta confirma una sola unidad tras los controles de capacidad y cantidad máxima. Los contadores originales de Buscapelea, amistad, eclosión y evolución por seguimiento siguen separados.

**Parcela futura.** `ChooseFollowerAction(ctx, mon, objEvent)` recibe el individuo y su objeto de campo. La entrada futura deberá resolver el miembro real del equipo activo y adaptar los comandos de `data/scripts/follower.inc` con `OBJ_EVENT_ID_FOLLOWER` fijo, entre ellos los de movimiento y espera. La oportunidad de regalo debe seguir siendo compartida por el jugador, también si hay seis objetos Pokémon visibles.

## 5.7 — interpretación vigente y auditoría de RF-22

| Ruta | Resultado |
|---|---|
| A y seguridad de campo | `EventScript_Follower` conserva el bloqueo, la ejecución de un único diálogo y la liberación. La entrada descarta al objeto oculto, fuera de pantalla o en un contexto incompatible. Se valida el sprite y se resuelve el integrante representado con el sistema de 5.6. El mismo ejemplar proporciona el mote, el grito y el contexto. Los acompañantes NPC conservan su ruta. |
| Variedad y amistad | Se conservan los grupos de mensajes, los casos de especie/tipo, PS, estado, ubicación, terreno, clima, música y hora, y las ponderaciones de emoción en los límites 80/81 y 170/171. Cuando la selección llega al mensaje básico y la emoción es apta, una tirada de 1 entre 5 puede convertirlo en caricia. El mismo sorteo de emoción decide si responde con alegría/cariño o con reserva, y se reutilizan iconos, salto y grito. La amistad y los datos del Pokémon se leen. |
| Regalos | La auditoría del diálogo original encontró reacciones y animaciones. Se incorpora una entrega en Bolsa para seis bayas existentes, con verificación de capacidad y confirmación de alta. Los equipos temporales conservan el diálogo y quedan fuera de la acumulación y entrega. |
| Pasos | `gFollowerSteps` se usa para la evolución por seguimiento de una criatura y se reinicia al cambiarla. El regalo usa el mismo punto de pasos válidos que Buscapelea con un byte temporal propio, saturado a 128, que conserva su valor al cambiar de mapa o acompañante. El sorteo lo consume y Continue parte de cero. Se conservan las reglas de evolución, amistad al caminar y eclosión. |
| Rutas heredadas | La oferta textual de Vuelo carecía de consumidores. Su retirada deja todas las habilidades en sus entradas deliberadas. La interacción mantiene las restricciones visuales, los tamaños y el sustituto gráfico que acreditó 5.6. |
| Reutilización | `ChooseFollowerAction` recibe explícitamente el Pokémon y el objeto de campo. La futura parcela puede aportar ambos desde su propia resolución. Los guiones que actualmente usan la constante del acompañante deberán emplear el objeto del residente al adaptarse. Esta separación permite a 5.8 revisar ponderaciones y frecuencia con las mismas rutinas. |

Las bayas elegibles son Zreza, Atania, Meloc, Safre, Perasi y Aranja. Cada entrega contiene una unidad. Son Cheri, Chesto, Pecha, Rawst, Aspear y Oran en los datos originales. El umbral es 128 pasos válidos. Las probabilidades nominales por oportunidad son 5 % con amistad 0–80, 10 % con 81–170 y 15 % con 171–255. El artículo se elige uniformemente entre las seis bayas una vez superado el sorteo.

## 5.6 — auditoría dirigida del acompañante (RF-05), 2026-12-07

| Ruta | Resultado |
|---|---|
| Submenú y seguimiento | Reutiliza `MENU_FOLLOW`, `CursorCb_Follow`, `GetFirstLiveMon`, `UpdateFollowingPokemon` y `GetFollowerObject`. El menú excluye huecos, huevos, huevos inválidos y especies deshabilitadas. La selección acepta debilitados y la representación usa temporalmente otro integrante consciente. Los consumidores originales de `GetFirstLiveMon` conservan la elección visual y sus usos en animaciones, acciones de campo, nombres y gritos. |
| Identidad y orden | `SwitchPartyMon` remapea la posición en el intercambio real. `CompactPartySlots` la sigue desde el índice anterior a la compactación. Evolución, forma, mote y objeto no cambian la identidad. El motor conserva personalidad e ID del entrenador original como respaldo. |
| Retirada | El PC retiene temporalmente la elección mientras su cursor sostiene al Pokémon y la devuelve al colocarlo en el equipo. El depósito final, la liberación, el intercambio, la sustitución por una captura y la fusión la retiran al salir. Guardería y entregas de guion quedan cubiertas por la compactación. Volver de la caja requiere seleccionar de nuevo. |
| Equipo temporal | Las selecciones de competición, los alquileres, el Concurso de Bichos, los combates con compañero NPC y el combate aéreo opcional del motor señalan la sustitución al cambiar el equipo. Sigue disponible la representación del primer integrante elegible del equipo temporal. La plantilla real mantiene su elección al restaurarse. Guardados de competición preservan su plantilla, incluida la pausa de la Sierpe. Los combates grabados y de enlace conservan las exclusiones originales de la animación del acompañante. |
| Viaje y contexto | Los itinerarios jugables mantienen equipo y PC globales. La ruta interna de recuerdos regionales aplica el índice al equipo después de copiarlo. El seguimiento y la retirada originales gobiernan bicicleta, habilidades, puertas, bloqueo de escenas y acompañantes NPC. La representación del usuario de una habilidad procede de su propia selección. `teams[3]` conserva su finalidad y su representación. |
| Validez de gráficos | `SpeciesToGraphicsInfo` comprueba el identificador antes de acceder a la tabla. El censo se realiza sobre los datos enlazados. Se conservan los límites originales para interiores y las paletas normal, variocolor y de género donde están disponibles. |

**Censo enlazado.** 591 entradas habilitadas, con formas internas de combate incluidas en el inventario. 565 tienen una entrada gráfica directa, con 550 de 32×32 y 15 de 64×64. Hay 70 entradas con gráficos femeninos y 561 tablas de imágenes principales distintas. Las cuatro reutilizaciones son Pikachu inicial y Pikachu, Eevee inicial y Eevee, Raticate de Alola dominante y Raticate de Alola, y Marowak de Alola dominante y Marowak de Alola. La herramienta conserva la enumeración por ID.

**Sustituto original.** Las 26 entradas sin recurso directo son Pikachu Coqueta, Estrella del Rock, Dama, Estrella del Pop, Doctora y Enmascarada (1009–1014), Pikachu con gorra Original, Hoenn, Sinnoh, Teselia, Kalos, Alola, Compañero y Mundo (1015–1022), Mega-Clefable, Mega-Victreebel, Mega-Starmie, Mega-Dragonite, Mega-Meganium, Mega-Feraligatr, Mega-Skarmory y Mega-Froslass (1524–1531), y Mega-Raichu X/Y, Mega-Chimecho y Mega-Absol Z (1553–1556). Son entradas del motor con la representación original de sustitución. El censo incluye formas internas con disponibilidad limitada al combate. El comportamiento original retira sprites de 64×64 en interiores y los devuelve al salir cuando se puede seguir al jugador. La prueba dinámica cubre Latias, Latios variocolor, Vulpix de Alola, Wailord y los Pokémon de las pruebas de combate y de obstáculos.

**Interacciones existentes.** El diálogo actual llama a `GetFollowerAction`, que obtiene el Pokémon representado con `GetFirstLiveMon`. `follower_helper.c` y `data/scripts/follower.inc` aportan mensajes, iconos de emoción, gritos y animaciones genéricas. Los mensajes condicionales ya consultan especie, tipos, estado, ubicación, terreno, clima, música y hora. La selección pondera la amistad y los PS existentes. Estas rutinas quedan disponibles para RF-22 y RF-23. Los personajes acompañantes de historia mantienen su circuito separado en `follower_npc.c`.

## 5.5 — equivalencias regionales de las 18 habilidades (RF-20 y P-06), 2026-12-06

La matriz usa el orden de las medallas de la campaña. Los números son ordinales. La tabla del motor usa índices desde cero. Los tres valores de Vuelo son fuentes independientes de un único permiso. «Libre» conserva las condiciones de mapa, equipo y guion. «N/A» indica que el censo de mapas carece de un uso de ese tipo.

| Habilidad | Hoenn | Johto | Kanto, incluidas las Islas Sete | Contexto y evidencia dirigida |
|---|---|---|---|---|
| Corte | 1 Piedra | 2 Colmena | 2 Cascada | Árboles y usos de hierba compatibles. Malva y sus medallas en Lua. Corte del Valle Ruinas consulta la misma función regional. |
| Vuelo | 6 Pluma → global | 5 Tormenta → global | 3 Trueno → global | Equipo compatible y carta de origen. Destino descubierto, disponible y con aterrizaje válido. C cubre nueve combinaciones y Lua ejecuta el selector y ambas animaciones. |
| Surf | 5 Equilibrio | 4 Niebla | 5 Alma | Desde orilla válida, agua apta y control de acompañante. Las corrientes conservan su restricción. Lua prueba el muelle de Ruta 32. |
| Fuerza | 4 Calor | 3 Planicie | 4 Arcoíris | Rocas originales. Lua prueba Cueva Unión con su medalla concreta. |
| Destello | 2 Puño | 1 Céfiro | 1 Roca | Oscuridad original y rompecabezas de Registeel. Cueva Oscura en Lua. |
| Golpe Roca | 3 Dinamo | 1 Céfiro | 6 Pantano | Rocas rompibles. Ciudad Orquídea en Lua. |
| Cascada | 8 Lluvia | 8 Dragón | 7 Volcán | Ascenso por una cascada en Surf y sentido válido. Ruta 119, Ruta 47 y Cabo Extremo en Lua. |
| Buceo | 7 Mente | N/A (regla latente 7 Glaciar) | N/A (regla latente 7 Volcán) | Las 14 conexiones de inmersión y emersión están en Hoenn. Lua prueba ida y vuelta en Ruta 124 y rechazo en agua profunda de Ruta 41. |
| Excavar | Libre si el mapa permite escapar | Igual | Igual | Conexión de escape válida. Se conserva la prueba de Túnel Fervergal de 5.4. |
| Teletransporte | Libre | Libre | Libre | Último punto de cura con las restricciones de viaje existentes. Evidencia de Abra debilitado en 5.4. |
| Dulce Aroma | Libre | Libre | Libre | Encuentro solo donde lo admiten el terreno y las reglas originales. Evidencia de Ruta 101 en 5.4. |
| Torbellino | N/A | 7 Glaciar | N/A | 30 objetos de Ruta 41 y 10 de Guarida Dragón. Requiere Surf junto a la barrera. Lua cruza con A y desde el submenú y conserva el acceso al santuario. |
| Treparrocas | N/A | N/A | N/A | Libre en terreno compatible. El censo vuelve a dar cero casillas `MB_ROCK_CLIMB`. Se reutiliza la prueba temporal aprobada de 5.4. |
| Daño Secreto | Libre en una entrada original | N/A | N/A | Los 13 mapas con entradas de bases están en Hoenn. Evidencia de creación en Ruta 118 en 5.4. |
| Golpe Cabeza | Libre desde el [23 de diciembre de 2026](GOLPE_CABEZA.md) | Libre desde el [23 de diciembre de 2026](SUBIDA_Y_SIMULACION.md#golpe-cabeza). Antes, 2 Colmena o `FLAG_GET_HEADBUTT` | Libre desde el [23 de diciembre de 2026](GOLPE_CABEZA.md) | 40 mapas con árboles en Johto, 40 en Hoenn y 40 en Kanto. Lua comprueba Azalea y cinco mapas de Hoenn y Kanto. |
| Despejar | Libre | Libre | Libre | Efecto solo ante niebla compatible. Lua de Lavacalda de 5.4 reutilizado. |
| Amortiguador | Libre | Libre | Libre | Transferencia original de PS y coste del donante. Revalidado en 5.5. |
| Batido | Libre | Libre | Libre | Transferencia original de PS y coste del donante. Revalidado en 5.5. |

### Medallas y autoridades de campaña

| Orden | Hoenn, `FLAG_BADGE01_GET` a `FLAG_BADGE08_GET` | Johto, `FLAG_JOHTO_BADGE_1` a `FLAG_JOHTO_BADGE_8` | Kanto, `FLAG_KANTO_BADGE_1` a `FLAG_KANTO_BADGE_8` |
|---:|---|---|---|
| 1 | Piedra · Roxanne · Férrica | Céfiro · Falkner · Malva | Roca · Brock · Plateada |
| 2 | Puño · Brawly · Azuliza | Colmena · Bugsy · Azalea | Cascada · Misty · Celeste |
| 3 | Dinamo · Wattson · Malvalona | Planicie · Whitney · Trigal | Trueno · Lt. Surge · Carmín |
| 4 | Calor · Flannery · Lavacalda | Niebla · Morty · Iris | Arcoíris · Erika · Azulona |
| 5 | Equilibrio · Norman · Petalia | Tormenta · Chuck · Orquídea | Alma · Koga · Fucsia |
| 6 | Pluma · Winona · Arborada | Mineral · Jasmine · Olivo | Pantano · Sabrina · Azafrán |
| 7 | Mente · Tate y Liza · Algaria | Glaciar · Pryce · Caoba | Volcán · Blaine · Isla Canela |
| 8 | Lluvia · Juan · Arrecípolis | Dragón · Clair · Endrino, entrega en el santuario | Tierra · Giovanni · Verde |

Las 24 banderas se contrastaron con `GetBadgeFlag`, los guiones de entrega de cada gimnasio y `DragonsDen_Shrine` para la octava de Johto. Sus rangos son `0x94F–0x956`, `0x63F8–0x63FF` y `0xA4B–0xA52`, respectivamente. Las equivalencias se contrastaron con las instrucciones de los líderes de Hoenn, la casa de medallas de Ciudad Celeste, el Maestro de Ilex, la esposa de Chuck y los guiones de Ciudad Iris, Pueblo Caoba y el santuario. La entrega de MO de Steven, el Camino Helado y los demás repartos de objetos conservan su función original. Las comprobaciones de admisión de las Ligas y de eventos como Scott en Colosalia mantienen sus propios requisitos de bandera.

### Contextos y rutas

- `IsFieldMoveUnlockedInRegion` unifica menú, comandos, obstáculos y salida segura de los centros. La confirmación de Vuelo vuelve a comprobar medalla y equipo compatible. Los atajos viejos de PokéNav y del mapa de campo permanecen inactivos en la configuración publicada y comparten la confirmación final.
- Los permisos locales del campo usan `GetCurrentRegion()` y la sección del mapa. Los centros comprueban la región de destino y su equipo propuesto. Los casos con contexto previo de Hoenn en Cataratas Tohjo e Islas Sete se verificaron en C. Las Islas Sete usan Kanto, y Tohjo, Johto. Frente Batalla conserva su mapa de Hoenn y su salida original condicionada. El hub es interior. `RegionalTravel_PhysicalRegion` conserva su clasificación de instalaciones compartidas para registrar viajes y no cambia la tabla de medallas.
- La bandera de Cabezazo ya no abre nada desde el [23 de diciembre de 2026](SUBIDA_Y_SIMULACION.md#golpe-cabeza). Tiene dos productores originales. Bugsy la concede con Colmena, con independencia del aprendizaje. El tutor de Ilex también la activa al completar su enseñanza opcional. Se conserva esa ruta heredada y ningún consumidor exige que el Pokémon seleccionado conserve el movimiento. La barrera de Ilex usa Corte. Los remolinos del museo de Ciudad Portual son un diálogo de exposición.
- La escena de visitante de Pueblo Primavera conserva sus propias banderas. El aterrizaje de Vuelo mantiene la condición de descubrimiento histórica. La prueba parte de una llegada real por el hub y usa el descubrimiento original de Ciudad Cerezo para un aterrizaje permitido. En Kanto, Pueblo Paleta se registra por su guion de entrada.

## 5.4 — auditoría dirigida RF-20 y V32-P02, 2026-12-06

El registro pasa de 16 a 18 entradas y conserva sus índices originales. `FieldMove_SpeciesCanUse` consulta las tablas de nivel de la forma actual, MT/MO/tutor y los movimientos temáticos, Esquema según las reglas del motor y movimientos huevo de la forma y de la etapa base usada por el recordador. Se reutiliza su caché evolutiva. La configuración actual del recordador mantiene desactivada la enseñanza de movimientos por nivel exclusivos de una preevolución. El huevo promocional de Pichu con Surf es la vía de regalo localizada en los scripts. Las cuatro excepciones aprobadas son adicionales. El ámbito de consulta son los datos de aprendizaje del motor y los regalos registrados, sin inferencias a partir de tipos, evoluciones futuras o transferencias externas.

La selección manual revalida la compatibilidad del Pokémon elegido. `checkfieldmove` y los accesos del campo usan la misma comprobación. Se mantienen la disponibilidad territorial y los filtros de guion, las comprobaciones de medalla por región y las condiciones intrínsecas de transferencia de PS. El cálculo de acceso de los centros usa el equipo propuesto y la medalla de destino. Las antiguas herramientas mantienen sus IDs y dejan de participar en el desbloqueo. Un acompañante puede representar al usuario en la animación existente. La acción parte de A o del propio submenú.

| Habilidad | Ruta reutilizada y comprobación dinámica |
|---|---|
| Corte | Árbol de Ciudad Malva, con rechazo inicial y corte tras la medalla Colmena. |
| Vuelo | Selección y aterrizaje originales en Hoenn, Johto y Kanto. Rechazo en Safari e interiores. |
| Surf | Entrada y salida desde el muelle de Ruta 32, con retorno del acompañante y sin movimiento aprendido ni herramienta. Al iniciar se usa la representación del usuario elegido si dispone de sprite. Tras cargar o cambiar de mapa se conserva el criterio de representación original. |
| Fuerza | Roca de Cueva Unión y activación con medalla Planicie. |
| Destello | Oscuridad de Cueva Oscura y encendido solo tras la medalla Céfiro. |
| Golpe Roca | Roca original de Ciudad Orquídea, rechazo previo y rotura tras la medalla Céfiro. |
| Cascada | Subida y regreso por la caída en Ruta 47, Cabo Extremo y Ruta 119. |
| Buceo | Inmersión y salida a la casilla de origen en Ruta 124, y rechazo en la Ruta 41 sin mapa submarino. |
| Excavar | Entrada a pie en Túnel Fervergal y retorno real a la Ruta 116. |
| Teletransporte | Abra debilitado y sin el movimiento aprendido viaja al último punto de cura. |
| Dulce Aroma | Encuentro salvaje real en hierba de la Ruta 101. |
| Torbellino | Las barreras originales de Ruta 41 y Guarida Dragón pasan por compatibilidad y medalla Glaciar. En Guarida Dragón se comprobó rechazo, cruce con A, cruce desde el submenú y acceso al santuario. |
| Treparrocas | Reutiliza el efecto de ascenso. En el censo de 1.044 layouts se encontraron cero casillas `MB_ROCK_CLIMB` y 1.317 casillas de árbol de Cabezazo. La única tabla sin secundaria resoluble corresponde a `LAYOUT_UNUSED_OUTDOOR_AREA`. La prueba temporal aprobada recorrió dos casillas de ascenso y devolvió el control. |
| Daño Secreto | Apertura y creación de una Base Secreta en la cueva original de la Ruta 118. |
| Cabezazo | Árbol de Pueblo Azalea, acceso original mediante marca de Cabezazo o medalla Colmena. Se probó rechazo con Magikarp y encuentro de la tabla local tras usarlo con Pidgey sin aprenderlo. |
| Despejar | Selección al final del submenú y retirada de la niebla original del gimnasio de Pueblo Lavacalda. |
| Amortiguador | Chansey transfiere un quinto de sus PS máximos al compañero mediante el efecto original. |
| Batido | Miltank transfiere un quinto de sus PS máximos y conserva su registro de combate. |

Se excluye la grabación de Cháchara. Las utilidades de combate que carecen de efecto de campo quedaron fuera del registro. RF-20 acredita independencia, repertorio y ejecución. Los resultados corresponden a los contextos indicados. La auditoría general de equivalencias regionales queda en 5.5.

## 5.3 — Vuelo tradicional y auditoría interregional, 2026-12-06

| Ruta | Resultado |
|---|---|
| Selector y confirmación | `GetMapsecType` conserva las banderas de descubrimiento. El selector y `SetFlyDestination` consultan la disponibilidad real. La tabla de puntos originales alimenta además los iconos y elimina el antiguo retorno al centro genérico de un mapa. Se comprueba que la carta y el punto de aterrizaje sean válidos antes de modificar el destino. La activación conserva las comprobaciones de habilidad y medalla. `SetUpFieldMove_Fly` valida el mapa y el acompañante, y protege la Zona Safari activa y las llegadas pendientes. |
| Destinos y variantes | Se auditaron 50 puntos en datos originales, con las variantes de género de Pueblo Villa Raíz y las dos llegadas de Ciudad Colosalia. Se conservaron Pueblo Primavera, Pueblo Paleta, las Mesetas Añil de Kanto y Johto, los centros de las rutas 4 y 10 y las ciudades de las siete islas en sus respectivas cartas. La casilla norte de Colosalia usa el Centro sur hasta descubrir la Liga. El Frente Batalla conserva su bandera de visita y su marca exclusiva de Hoenn. Isla del Sur y los demás sitios reservados a eventos mantienen su acceso original. |
| Transición y persistencia | Se conservan las tareas originales de despegue, cambio de mapa y aterrizaje. Se comprobó a pie al aterrizar desde la bicicleta, el retorno de un único acompañante, el clima cargado, la carga y caducidad de ofertas del Buscapelea, los datos regionales y los dos slots del guardado. Las funciones originales siguen cargando el clima del destino y procesando el reloj. Teletransporte conserva su salida al último punto de cura. |

**Vuelo interregional.** `InitRegionMap` carga la carta del mapa de origen y `CB_HandleFlyMapInput` usa dirección, A y B. El visor de objetivos puede inicializar una carta concreta con `InitRegionMapDataForType`, pero carece de navegación entre cartas y de selección para viajar. `RegionalTravel_RecordDeparture` conserva la salida y `RegionHub_ClaimRegionForFlyDestination` ajusta contexto y respawn. Esas dos funciones no sustituyen la comprobación de la apertura regional ni los guiones del primer acceso. Una extensión requeriría resolver cómo cambiar y recargar cartas, representar regiones abiertas y aplicar los mismos requisitos de llegada del hub. Las medallas de campo siguen en 5.5. Se conserva el Vuelo por carta de origen, los ferris y el hub. La salida preexistente del Frente Batalla hacia Hoenn desde el contexto de otra campaña se conserva después del desbloqueo de Abedul, Liga de Hoenn y al menos 50 % capturado. Las pruebas comprobaron su rechazo inicial y el restablecimiento de contexto en Hoenn tras autorizarla.

**Integración posterior de la isla privada.** El sistema admite asociar una sección visible y un punto original del mapa a una condición de compra y descubrimiento en `GetMapsecType` y la tabla de Vuelo cuando exista la propiedad. Para Teletransporte, el futuro selector podrá reutilizar la validación del punto y preparar su destino mediante la lógica de `SetWarpDestinationForTeleport`, que hoy utiliza el último punto de cura. La elección de vivienda puede conservar ese último punto para el comportamiento normal. El registro queda como diseño de integración de las fases correspondientes, sin reservar datos ni alterar la autorización de viaje internacional.

## 5.2 — cierre dirigido de RF-06 y comprobación parcial de V32-P02, 2026-12-06

| Ruta auditada | Resultado |
|---|---|
| `MovePlayerOnBike` | La ruta ordinaria usa la aceleración y el frenado Mach. La máquina Acro conserva el uso de B, el margen original para combinar B y dirección durante un giro y las transiciones de maniobras. Se limpia la velocidad al entrar en una maniobra. Se retiraron el modelo Standard y el avance normal duplicado de Acro. |
| Terreno y colisiones | Conserva los filtros de raíles y pendientes. El carril de Kanto conserva su descenso automático y permite frenar con B. Las pendientes Mach y Acro y el paso entre raíles se comprobaron en sus mapas originales con los tres objetos. |
| Objetos y guiones | Se conservaron IDs, iconos, inventario, obtención y guiones. Las banderas Mach y Acro siguen identificando el aspecto y los contratos de los guiones, incluido el cronometraje original de Hoenn. Kanto monta por guion y Hoenn conserva el acceso condicionado a llegar montado. |
| Sprites y acompañantes | Las poses Mach y Acro originales se conservan. La animación de una maniobra usa el gráfico Acro del mismo conjunto y al terminar se recupera el del objeto. Se verificaron los gráficos de Hoenn, Johto y Kanto en ambos géneros. Se comprobó la ocultación y recuperación del Pokémon acompañante y se revisaron las comprobaciones de velocidad y salto para acompañantes NPC. |
| Pasos, guardado y regresiones | Se observó un incremento del Buscapelea por casilla y cero al hacer maniobras en el sitio. Eclosión en bici y transición a Surf verificadas. Se comprobaron los encuentros visibles en campo y la conservación de la retirada de vuelo libre. Los módulos de tiempo y clima se revisaron por dependencia y conservan sus rutas. |

RF-06 queda cerrado en alcance dirigido con 5.1 y 5.2. En V32-P02 se acreditan las bicicletas y los sprites de Johto. Los submenús y las comprobaciones de otras habilidades de campo quedan pendientes.

## 5.1 — cobertura parcial de RF-06, 2026-12-06

| Ruta auditada en 4.6 | Resultado en 5.1 |
|---|---|
| Monturas terrestres y acuáticas independientes | La base carecía de menús, tablas de compatibilidad y activadores propios para estas monturas. Se conservaron los controles de bicicleta y los gráficos de Surf que elige el motor de campo. |
| Monturas aéreas y movimiento libre | Se retiraron `ItemUseOutOfBattle_SkyCharm`, los puntos de entrada y salida de vuelo libre, la ruta de movimiento sobre terreno, los recursos programáticos de vuelo y sus cinco bytes de estado temporal. El examen de código, scripts y símbolos enlazados confirmó su ausencia. La opción de compilación `OW_FLAG_POKE_RIDER` ya estaba desactivada y correspondía al atajo del mapa de Vuelo tradicional. |
| Recepción, bolsa y Select | El viajero opcional de RegionHub conserva su posición. Su acción ahora da indicaciones sin otorgar el objeto. `ITEM_SKY_CHARM` conserva ID 891, bolsillo e icono. En una partida anterior su menú ofrece solo Cancelar. Continue libera sus atajos y el manipulador genérico rechaza cualquier llamada restante. |
| Animaciones y recursos compartidos | Se eliminaron la lógica específica de sombra, superposición y viento de vuelo libre. El icono compartido, los gráficos de especies y efectos de campo permanecen para Surf, Vuelo, escenas y acompañantes. Se conservaron los archivos de recursos gráficos. |
| Reglas de mapa y argumentos | Se mantienen las comprobaciones normales de conexiones, límites, puertas, medallas y eventos, incluidos los ajustes de Mahogany, Reception Gate, Blackthorn, Saffron, Viridian, Cinnabar y Ever Grande. El ferri internacional sigue condicionado por la Liga y el registro de Hoenn. |
| Guardado y pasos | El estado de vuelo era temporal y la versión 4.6 impedía guardar mientras estaba activo. En 5.1 los pasos vuelven por la ruta normal en todos los contextos de exploración. Se verificaron carga del Buscapelea, eclosión e inicio de combate por contacto con un salvaje visible. Los módulos de fecha y clima conservan su código. |

La columna RF-06 de la auditoría histórica inferior describe la base. El cierre de 5.1 acredita la retirada de monturas independientes y vuelo libre. RF-06 conserva pendiente la unificación de bicicletas de 5.2.

## 4.6 — trazabilidad y regresión dirigida de la Fase 4, 2026-12-06

Las reglas de aceptación se contrastaron con los apartados 9–11 y 21.1 del maestro v3.3 y con `DECISIONS.md`. La trazabilidad histórica permanece en `v3.3/TRACEABILITY.md`. Esta matriz registra el resultado vigente sin editar la especificación histórica.

| RF | Comportamiento y dependencias revisadas | Evidencia aplicable al cierre |
|---|---|---|
| RF-07 | `battle_script_commands.c` da el 100 % al participante apto y el 75 % truncado al observador apto. Conserva exclusiones, ajuste individual, mínimo, aprendizaje y evolución. | C EXP 16/16 y revanchas con cantidades reales de 4.5. En 4.6 se repitió el combate con Continue en una partida propia anterior. |
| RF-08 | Opciones, rutina de EXP y partida nueva mantienen ×0,5, ×1, ×1,5 y ×2, con ×1 por defecto. El bit antiguo queda reservado. | Los cuatro multiplicadores se ejercitaron en C sobre el motor final de 4.5. La partida anterior en 4.6 verifica ×1 y ×2, guardado y Continue. |
| RF-09 | Opciones y transición regional mantienen dificultad única. `VAR_DIFFICULTY` sigue reservado. | Menú real y valores antiguos en 4.2/4.3. El selector y la lógica de transición regional permanecen iguales desde esas comprobaciones. |
| RF-10 | La generación de equipos toma el mayor nivel válido del equipo activo, incluye debilitados, sortea de forma independiente en el intervalo inclusivo 85–115 % y fija los niveles al formar el equipo rival. Se conservan rosters, IA, variantes y modalidades aprobadas de nivel fijo. | C 4/4 de 4.5 y revanchas reales con niveles estables. Los formatos fijos y abiertos de Battle Net y Frente Batalla se acreditaron en 4.2/4.3. El cambio posterior del Frente afecta al aviso de revancha al concluir, con el contador de combates y la generación de equipos conservados. |
| RF-17 | Carga inicial completa y persistente, 100 pasos, 50 % independiente, solicitudes volátiles, variantes existentes y recompensas normales. Match Call y PokéNav leen el estado temporal. | Se reutiliza 4.5 sobre la misma ROM. Incluye Continue sin solicitudes restauradas, progresión de variantes, ausencia de repetición de eventos, las tres regiones y las excepciones de Liga documentadas abajo. |
| RF-21 | Media válida redondeada al entero más próximo, límites evolutivos, 2 % para la referencia y 98 % redistribuido con pesos 3 hasta ±9 y 2 hasta ±20. Las tablas de especies, hábitats y pesos de aparición se conservan. | C de distribución y rutas de 4.3. 4.6 verifica la interacción de avance y combate en hierba, Repelente y encuentro visible, DexNav y nivel conservado al contacto, y el encuentro especial de Rayquaza. |
| RF-33 | Las MT enseñan indefinidamente con su compatibilidad original y conservan la propiedad única. El inventario compartido, compras, ventas, casinos, MO y consumibles conservan sus rutas. | Enseñanza, entregas, MO, consumibles, PC y Save/Continue en 4.6. Compras, cobros, ventas y casinos conservan la evidencia de 4.4 porque sus implementaciones y guiones permanecen iguales. |

Los cambios de 4.5 en `field_control_avatar.c` adelantan la actualización del contador del Buscapelea para pasos válidos. La actualización se limita a ese contador y a las solicitudes, y el recorrido sigue hasta las comprobaciones de amistad, eclosión y demás consumidores de pasos. Se reutilizaron los casos de carga de 4.5 y se comprobó la eclosión original de Latios sobre la ROM final. El caso regional de 4.6 cubre los accesos por el hub, conservación del equipo y PC globales y progreso regional después de Continue.

Se cotejaron los mapas y guiones de las tres Ligas con 4.4. Se conservan sus secuencias de entrada, combate, victoria, Salón de la Fama y créditos. La eliminación anterior del selector en 4.2 también retiró las escrituras del antiguo nivel de dificultad en el Salón de la Fama de Johto, manteniendo sus banderas y progresión. El caso Lua de 4.5 verificó el rechazo del Buscapelea sin gastar carga durante la competición.

El guardado mantiene v16/AMND, tamaños, offsets, dos slots, checksums y `teams[3]`. El contador utiliza los bytes ya previstos y las solicitudes nuevas permanecen fuera del guardado. Se confirmó la exclusión de Arceus y sus 17 formas en el binario. Campañas completas, suite general de combate y máximos dinámicos globales siguen pendientes.

## 4.5 — RF-17, Buscapelea universal y alcance de Liga, 2026-12-06

RF-17 reutiliza el objeto, las animaciones, el contador y los equipos originales. El motor identifica los combates directos desde el comando de eventos. Los scripts indirectos se vinculan a sus entrenadores originales con `tools/gen_vs_seeker_trainers.py`. Al hablar con un entrenador que aceptó se ejecuta un combate normal independiente del script de historia. Conserva composición, IA, variantes, dinero, escalado y EXP. La victoria solo registra las variantes que avanzan una familia de revanchas y retira su solicitud. Los efectos únicos siguen en los scripts originales.

Match Call y PokéNav conservan contactos y diálogos. Las solicitudes se originan en el Buscapelea y las interfaces consultan el estado temporal. Los desafíos de posliga ligados al simulador de Battle Net y sus desbloqueos originales conservan sus rutas propias. Las revanchas del Buscapelea prescinden de sus guiones de premios. Desde la v2.1 conservan los diálogos de antes del combate y de derrota ([informe](REVANCHAS.md)). Los formatos de competición y las 42 variantes preservadas en 4.2 conservan sus datos.

| Personaje o grupo | Disponibilidad fuera de la competición y evidencia |
|---|---|
| Lorelei | `FourIsland_LoreleisHouse_Frlg` conserva una aparición original accesible tras la Cueva Glaciada, hasta que el avance de las Islas la oculta. La revancha usa su variante de Liga desbloqueada. `FourIsland_IcefallCave_Back_Frlg` y `OneIsland_PokemonCenter_1F_Frlg` conservan las banderas originales de aparición. |
| Koga | Disponible en el gimnasio de Fucsia con el equipo original de ese lugar. Un registro de derrota en Johto o Kanto basta para reconocerlo. Una victoria con Buscapelea conserva el estado de la medalla y del premio del gimnasio. |
| Sidney, Phoebe, Glacia y Drake | Sus combates y objetos de entrenador pertenecen al circuito `EverGrandeCity_*Room`. Quedan como excepciones de Liga sin ubicación de campo original compatible. |
| Wallace | `SootopolisCity`, `CaveOfOrigin_B1F` y `SkyPillar_Outside` lo usan en la historia. `SootopolisCity_Gym_1F` lo oculta al avanzar por el gimnasio. Sus apariciones después de ese avance están en la competición y el Salón de la Fama. |
| Will, Bruno y Karen de Johto | Sus objetos de combate están en `JohtoPokemonLeague_*Room`. Sin ubicación de campo original compatible. |
| Lance | Las apariciones de `LakeOfRage`, `MahoganyTown_Shop`, `MahoganyHideout_B2F`, `MahoganyHideout_B3F` y `DragonsDen_Cavern` son de historia. El guion del escondite retira el objeto y Mahogany oculta la aparición de la Guarida Dragón al progresar. Las salas de Kanto y Johto conservan sus secuencias de competición. |
| Bruno y Agatha de Kanto | Sus apariciones de entrenador corresponden a `PokemonLeague_BrunosRoom_Frlg` y `PokemonLeague_AgathasRoom_Frlg`. Sin ubicación de campo original compatible. |
| Azul | `Route22_Frlg`, `SSAnne_2F_Corridor_Frlg`, `PokemonTower_2F_Frlg` y `SilphCo_7F_Frlg` lo retiran al terminar sus secuencias. `FourIsland_Frlg` y `SixIsland_PokemonCenter_1F_Frlg` lo retiran al finalizar sus escenas de visita. `IndigoPlateau_Exterior_Frlg` lo usa en créditos. |
| Wally y Steven | Wally conserva su posición original de Calle Victoria tras el duelo de entrada. Steven conserva su aparición en `MeteorFalls_StevensCave` tras perder. Las revanchas de campo de ambos se completaron en Lua. |
| Giovanni de Cataratas Tohjo | `TohjoFalls_GiovanniRoom` lo añade y retira dentro de la escena única con Celebi. La ubicación original conserva esa condición. |

Se comprobó la ausencia de diferencias desde 4.4 en los mapas, guiones de circuito y Salón de la Fama. Las tres Ligas rechazan el Buscapelea sin gastar carga. Continúa habilitado en las ubicaciones originales de exploración compatibles. La verificación cubre casos representativos y los accesos anteriores. Campañas completas, suite general de combate y máximos dinámicos globales pendientes.

## 4.4 — RF-33 máquinas técnicas reutilizables, 2026-12-06

| Criterio | Evidencia dirigida |
|---|---|
| RF-33.a Reutilización y persistencia | Ruta 104 entrega una MT de Semilladora. Treecko y Bulbasaur la aprenden con la misma copia. Treecko la aprende de nuevo tras olvidarla. El cartucho conserva la MT, la MO y los movimientos después de guardar y usar Continue sobre la partida propia anterior. |
| RF-33.b Compatibilidad y cancelación | El intento con Magikarp y la cancelación dejan intactos el inventario y los movimientos. Las comprobaciones de compatibilidad y las rutinas de enseñanza son las de 4.3. |
| RF-33.c Obtención, economía y almacenamiento | En 4.3, reclamar después la recompensa original de Bugsy elevaba la cantidad de Semilladora a dos. En 4.4, ambas entregas completan su flujo normal con una sola copia. La tienda de Lilycove cobra una vez y rechaza dos ventas. Los casinos de Malvalona, Ciudad Trigal y Ciudad Azulona respetan la posesión en la bolsa y el PC. El PC impide depositar una MT importante y permite retirar una copia antigua. |

Se amplió la comprobación de propiedad de objetos únicos a las MT marcadas como importantes. Se aplica a entregas por guion y a premios de la Colina Desafío. Los casinos comprueban la propiedad antes de cobrar y la bolsa limita las nuevas altas a una copia. Las partidas propias conservan su contenido previo y su formato. La Colina Desafío y el inventario temporal de la Pirámide se revisaron por código. Quedan fuera las campañas completas y la matriz exhaustiva de MT por especie.

## 4.3 — RF-21 escalado de Pokémon salvajes, 2026-12-06

| Criterio | Evidencia dirigida |
|---|---|
| RF-21.a Límites por etapa, rama y forma | Prueba C de las cinco categorías, ramas de Eevee y Nincada, bebé, línea de Alola, tótem, mega y Unown. Se reutilizan las evoluciones y la caché de preevoluciones de especies habilitadas. `EVO_NONE` identifica parentesco para cría. Una forma cosmética, temporal o marcada solo para cría sin etapa propia usa la etapa de su forma habitual. Las formas regionales con rama propia usan sus vínculos. |
| RF-21.b Media y referencia ajustada | C con tamaños de equipo distintos, inclusión del debilitado, redondeo de 25,5 a 26, huevos, huecos, especies inválidas y ausencia de equipo válido. Lua usa miembros de nivel 30 y 60, con el de 60 debilitado. El PC queda fuera de la lectura. |
| RF-21.c Distribución | C con 24.000 sorteos por escenario y semillas fijas. El 2 % se reserva a la referencia y el 98 % se reparte entre los niveles válidos con peso 3 hasta ±9 y 2 de ±10 a ±20. Se comprobaron los dos extremos, el intervalo completo, los límites parciales y el caso de un solo nivel. |
| RF-21.d Métodos y continuidad | Combates en hierba de Ruta 101, Cueva Granito, Surf y Supercaña de Ruta 104. El visible de Ruta 101, el Nuzleaf del enjambre de Ruta 114 y Zigzagoon del DexNav conservaron el nivel hasta el combate. Nuzleaf mantuvo sus cuatro movimientos. Se conservan tablas, elección de casilla, hábitats, pesos y filtros. |

Las rutas ordinarias eligen especie antes que nivel. Se mantienen los efectos de Señuelo sobre frecuencia y casilla, las habilidades que favorecen tipos, las ventajas de búsqueda de DexNav y la cadena de pesca. Presión, Entusiasmo y Espíritu Vital dejan de alterar el nivel ordinario. La cadena DexNav y su bonificación aleatoria de +10 dejan de elevarlo. Repelente y los filtros de habilidad compatibles se aplican después de generar el nivel en las rutas que ya los usaban. Esto puede alterar las frecuencias observadas y la composición de los encuentros que llegan al combate. Las probabilidades documentadas corresponden al generador.

El rescate de Abedul y Rayquaza se probaron en sus batallas originales a niveles 2 y 70. Regalos, huevos, iniciales entregados, legendarios guionizados, errantes y eventos con nivel explícito quedan en sus rutas originales. La Pirámide usa el índice de casilla para seleccionar el conjunto y la Sierpe aplica los niveles de su propia modalidad. Se conservaron ambas rutas del Frente, incluida su generación para objetos visibles. Safari, Parque Nacional, Golpe Roca y Feebas se revisaron por flujo de llamadas. Safari y Parque Nacional mantienen la generación ordinaria y sus reglas de captura y puntuación, respectivamente. La opción de Feebas visible permanece desactivada en la configuración existente.

## 4.2 — rosters, rutas y formatos de nivel, 2026-12-06

Las dos fuentes `trainers.party` y `trainers_frlg.party` contienen 27 y 15 variantes `Hard`, respectivamente. Las 42 difieren de sus filas Normal en composición, equipamiento u orden y contienen estrategias originales. No hay filas jugables Easy ni Expert. Las variantes se conservaron como rosters de posliga y simulación de líder, con los mismos IDs, datos, IA, recompensas y activadores regionales. El generador emite una tabla Normal y una tabla de punteros de revancha en juego. Las tablas de test siguen usando el formato original. Se retiraron las escrituras de `VAR_DIFFICULTY` de la nueva partida, Hall de Fama, cambios de región y Battle Net. El bytecode y el ID del campo se conservan por compatibilidad.

`CB2_InitBattleInternal` recibe tanto las parties estándar como las ya preparadas por instalaciones de combate y guiones. Escala una vez antes de la salida y del registro del combate. Las dos parties enemigas comparten la misma referencia de jugador sin compartir sorteos. Battle Net genera directamente sus niveles abiertos con la misma función. Quedan fuera las reproducciones y el enlace: cambiar equipos ya recibidos o sortearlos localmente haría divergir el registro o los participantes. Los circuitos fijos de Frente Batalla y Battle Net mantienen niveles por decisión explícita. El rescate original de Abedul usa `BATTLE_TYPE_FIRST_BATTLE` sin `BATTLE_TYPE_TRAINER` y quedó probado con Zigzagoon salvaje nivel 2. Los guiones estándar rechazan la ausencia de niveles válidos con el aviso existente.

La adaptación de movimientos utiliza learnsets de la especie y preevoluciones, MT/tutor, crianza y movimientos temáticos. Cuando se identifica una restricción de nivel que el nuevo nivel incumple, busca una alternativa ya aprendible y prioriza categoría y tipo. Los datos de los equipos originales no se reescriben.

## Cierre dirigido RF-01 y RF-02 — Fase 3, 2026-12-06

**RF-01 validado en alcance dirigido:** ROM de 3.1, nueve ejecuciones **149/149**; ambos sexos/especies, IV31/EV85, naturaleza Seria, primer combate e inicial Hoenn, eclosión original con amistad191, huevo ordinario, Save/Continue y partida propia anterior. No se repitieron pruebas en 3.3. La frecuencia variocolor no se midió estadísticamente; `GetMonPersonality`/`CreateBoxMon` conservan la ruta natural sin forzado.

**RF-02 acreditado en auditoría dirigida:** cinco PASS de `verify_arceus_exclusion.py`; 18/18 entradas de Arceus/formas deshabilitadas en ROM y sin acceso normal identificado en los datos revisados. Identificadores, Pokédex interna y objetos compartidos se conservan; `TESTING=1` pertenece a pruebas de host. Sin modificación funcional después de 3.1. La exclusión es transversal y exige revisión al añadir generadores, torneos, traducciones, código externo o regiones.

`phase3-3-integrity.log` verificó hashes ROM/ELF/mapa, diferencia funcional vacía y veredictos previos. **Fase 3 cerrada solo en este alcance**; campañas completas, suite general y picos dinámicos globales permanecen pendientes. Los apartados 3.1 y 3.2 siguientes contienen la evidencia detallada.

## RF-02 — auditoría dirigida de exclusión de Arceus, 2026-12-05

**Estado 3.2: completada en el alcance acreditado, sin modificación funcional.** La ROM de 3.1 se reutilizó; `tools/verify_arceus_exclusion.py` y el log local `phase3-2-exclusion-check.log` comprobaron configuración de juego, correspondencia ROM/símbolos, 18 entradas compiladas deshabilitadas y ausencia de referencias en datos jugables. SHA-256 ROM `058927d2e46fd5535b928fff705f880f504bdb41e97d3a9fbde5ec05fd96cc2e`. No se recompiló ni se inyectó Arceus en una partida.

| Subrequisito | Evidencia y conclusión |
|---|---|
| RF-02.a Especies y formas | `P_FAMILY_ARCEUS=FALSE` en `include/config/species_enabled.h`. En la ROM, Arceus base 493 y formas 1073–1089 tienen `baseHP=0` y `natDexNum=0`: 18/18; `IsSpeciesEnabled` exige HP positivo. Bulbasaur y Latios sirvieron como controles habilitados. Tablas de formas, gráficos y cry protegidos por `#if P_FAMILY_ARCEUS`; IDs conservados. |
| RF-02.b Pokédex | `NationalPokedexNumToSpecies` recorre `gSpeciesInfo` y devuelve `SPECIES_NONE` para 493. Las tablas de orden conservan el número interno, pero las listas alfabéticas/peso/talla requieren visto o capturado; no hay vía ordinaria que marque ese número. `gArceusPokedexText` existe como recurso interno sin especie habilitada que lo referencie. No se declara eliminado físicamente. |
| RF-02.c Encuentros, entrenadores, regalos, huevos, crianza | Búsqueda sin referencias a Arceus en `data/`, `src/data/trainers.party`, `trainers_frlg.party` y `wild_encounters.json`. No hay script normal que lo entregue o enfrente; la crianza no puede partir de un Arceus obtenible por estas rutas. |
| RF-02.d Generadores y competiciones actuales | Tablas de Frente Batalla sin referencias a Arceus; `battle_net.c` limita candidatos a IDs ≤ `SPECIES_DEOXYS` y exige `IsSpeciesEnabled`; los generadores del Frente revisados también filtran especies habilitadas. El generador genérico tiene opciones vacías y ningún uso en scripts actuales; su selección nacional resuelve el n.º 493 a `SPECIES_NONE`. **Obligación futura:** al introducir pools explícitos o torneos, filtrar `IsSpeciesEnabled` y repetir esta auditoría. |
| RF-02.e Objetos | Las placas se conservan: `HOLD_EFFECT_PLATE` aumenta movimientos del tipo correspondiente para cualquier especie que las lleve. No se halló evento de Flauta Azur ni objeto Arceus de acceso exclusivo en los scripts. |
| RF-02.f Narrativa | `git grep -i arceus -- data` sin coincidencias, tampoco frases de creador del mundo/universo en textos de mapas. El texto Pokédex interno de Arceus no tiene ruta de visualización normal. `include/config/test.h` activa la familia solo cuando `TESTING=1` para pruebas de host; `Makefile` usa `TEST ?= 0` en la ROM de juego. |

**Límites:** inspección estática de rutas y tablas compiladas, sin recorrido completo de campañas ni prueba dinámica de todos los menús. Ningún código funcional cambió, de modo que no se introdujo bloqueo nuevo de progresión; las pruebas dirigidas previas de Fase 1 conservan su evidencia, sin contarlas como repetidas en 3.2. Repetir la verificación tras código externo, traducciones, generadores, torneos o regiones autorizadas. RF-02 sigue siendo restricción transversal para 3.3 y fases posteriores.

## Estado diferencial RF-01 tras 3.1 — 2026-12-05

La decisión posterior aprobada sustituye la entrega en casa y regla de 100 pasos del maestro v3.3: huevo Latios/Latias **directo al primer puesto del equipo al crear partida nueva**, naturaleza Seria y eclosión original. `src/new_game.c` crea el huevo una sola vez; `src/daycare.c` reutiliza creación original con personalidad e IV determinados; `src/egg_hatch.c` conserva EV85 y aplica amistad191 tras eclosión sin cambiar los huevos comunes. Evidencia: ROM 3.1, nueve ejecuciones Lua **149/149**, Save/Continue y partida propia anterior sin añadido retroactivo; hashes en `BUILD.md`. RF-01 para alcance 3.1: **validado en pruebas dirigidas**, no regresión integral. Los subrequisitos y propuestas de auditoría v3.1 de las tablas históricas inferiores no son criterios activos cuando contradicen la decisión posterior. RF-02/Arceus corresponde a 3.2 pendiente de autorización.

## Actualización dirigida RF-30 — 2.4, 2026-12-05

`B_OVERWORLD_SNOW=GEN_8` activa la rama existente de `FIELD_EFFECT_OVERWORLD_WEATHER`: nieve exterior `WEATHER_SNOW` inicia granizo `B_WEATHER_HAIL` y mensaje correspondiente. `WEATHER_NONE` inicia sin clima especial; `WEATHER_DROUGHT` sol; lluvia y tormenta lluvia. El sorteo y protección de mapas de 2.3 siguen intactos. Seis casos Lua de combates reales **60/60** y ocho filtros C **28/28** prueban correspondencia, daño, inmunidad, neutralización, cambio de clima, habilidades y duraciones en el alcance dirigido. La nieve moderna de otros orígenes conserva sus dos pruebas. Reacciones originales del seguidor a lluvia reutilizadas; bayas sin dependencia directa de WEATHER_RAIN/SNOW ni cambio de ritmo. Evidencia, límites y artefactos en `BUILD.md`. Campañas completas, suite general y picos dinámicos globales pendientes.

## Actualización dirigida RF-30 — 2.3, 2026-12-05

Meteorología dinámica implementada para exteriores naturales sin clima fijo/especial, con selección por día lógico u64, región y periodo, intervalos enteros de 60/15/15/10 de día y 70/0/20/10 de noche. Se preservan climas de scripts, ciclos y cabeceras fijas; Mt. Pyre, Sky Pillar y Jagged Pass quedan excluidos por evidencia de scripts/eventos. Sol intenso usa `WEATHER_DROUGHT` (el `WEATHER_SUNNY` del motor es claridad), lluvia `WEATHER_RAIN`, nieve visual `WEATHER_SNOW`. 104/104 aserciones nuevas y regresión visual 22/22; mediciones y capturas en `BUILD.md`. La transferencia ambiental a combate ya existe para Drought/Rain/Snow en `src/battle_util.c`, pero la integración y semántica nieve/granizo no se declaran validadas hasta 2.4.

## Actualización dirigida RF-28 — 2.2, 2026-12-05

Ciclo visual validado en alcance dirigido sobre la ROM de 2.1, sin cambios funcionales: `AdventuraVisualCycle` 22/22 y `AdventuraVisualBattle` 11/11. Tinte día/noche y restauración en exploración, interiores/cuevas sin tinte, tres regiones, Continue y retorno tras combate. La prueba de escena temporal 4/4 de 2.1 sigue vigente. Capturas, hashes y límites en `BUILD.md`. RF-30 meteorología y regresiones generales pendientes.

## Actualización dirigida RF-28 — cierre de 2.1, 2026-12-05

Servicio temporal por tiempo jugado y día virtual de 30 min implementado; día lógico continuo, último día procesado u32 persistente en 0xA4, `VAR_DAYS` u16 como vista. El salto de 65.536 días sin eventos se procesa una vez y conserva ciclos heredados (27/27), con migración propia y slots verificados. Evidencia por ROM/fixture en `BUILD.md`; RF-28 visual de 2.2 y clima RF-30 permanecen fuera del alcance de 2.1. La nota WIP inferior es histórica y su límite está resuelto. No se modifica la especificación v3.3.
## 2.1 — límite de aceptación abierto

La evidencia dirigida de RF-28 se conserva, pero el caso 65.536 días sin procesar eventos puede omitir una transición con `VAR_DAYS` u16. 2.1 permanece WIP hasta corregir y validar ese límite. La descripción de pruebas abajo no equivale a cierre estable.

## Actualización dirigida RF-28 — 2.1, 2026-12-04

RF-28 dispone de servicio temporal único por tiempo de juego: día virtual de 30 min (20 día, 10 noche), reajuste visible 998→620 con día lógico u64, sin RTC ni avance offline. Evidencia: build final, ABI 53/53 y casos dirigidos de `BUILD.md`; se probaron límites, combate, escena inicial, tres regiones, guardar/Continue y eventos diarios sin duplicar en el reajuste y cruce u16. RF-29 sigue sin estaciones según v3.3 y decisión posterior; RF-30 (clima dinámico/combate) no está implementado por 2.1. Paletas nuevas de 2.2 y consumidores de banco/torneos/clima no se declaran probados. Las filas históricas inferiores RF-28/29 de la auditoría v3.1 no son estado operativo.

## Evidencia vigente de Fase 1 — 1.4 cerrada en alcance dirigido

**RF-03:** Johto y Kanto conectados a la aventura única de Hoenn; primeras entradas, laboratorios, iniciales, Mr. Pokémon/Silver y rival de Oak, retornos y Continue probados en siete casos **161/161** sobre la ROM de entrada de 1.4. Las campañas completas siguen pendientes de estabilización. **RF-04:** equipo/cajas y progreso regional preservados en esos recorridos, incluidos regalos con equipo y PC completos, cancelación y reintento; evidencia previa de centros/whiteout 57/57 de 1.2. **RF-19:** tres regiones y conexiones existentes; no se añadió infraestructura de expansión ni se liberaron `teams[3]`. El texto final del tour se compiló y pasó caso específico **13/13** en la ROM final; captura legible acredita recomendación Johto y Kanto opcional. Se mantiene la oportunidad posterior de inicial Johto por Abedul, gobernada por `VAR_DEX_UPGRADE_JOHTO_STARTER_STATE` tras mejora de Pokédex y separada del flujo inicial de Elm; interacción integral pendiente de estabilización. Estos son resultados dirigidos, no acreditación de campañas completas ni de toda la suite de combate. Logs y hashes en `BUILD.md`.

# Auditoría y matriz de trazabilidad — Fase 0

## Actualización dirigida RF-03/RF-04 — 1.3, 2026-12-03

Motor propio: nueva partida solo Hoenn, presentación de Abedul y familia original; masculino 17/17 hasta Norman, femenino 20/20 hasta Norman, masculino 44/44 hasta inicial Torchic, primer combate y Continue. Pokédex regional efectiva 214; 107 capturas requeridas; alcance estático conservador 105 encuentros de Hoenn + dos evoluciones. Abedul y ferri 33/33 con bloqueo por Liga ausente o 106 capturas, autorización real a Liga+107 y persistencia de equipo/flag; Frente Batalla bloqueado 5/5 antes de autorización. La selección de apariencias adicional, las campañas completas y las introducciones conectadas de Johto/Kanto no están probadas ni implementadas aquí (1.4 y fase de apariencia). Esto actualiza la evidencia de RF-03 y RF-04 sin alterar su texto v3.3 ni equiparar código con prueba integral. `BUILD.md` conserva logs, comandos y límites.

## RF-04 — subtarea 1.2 completada

La evidencia específica del equipo global es: C 4/4; Lua viajes 65/65; centros y whiteout 57/57; entradas originales hasta la llegada 12/12. En los casos probados, los cambios de región no depositan ni recuperan equipos, mantienen el equipo/cajas y conservan centros y retorno seguro. El whiteout real se provocó forzando derrota dentro de un combate de depuración sin sustituir el Pokémon original de la fixture. La selección de iniciales y los recorridos completos de las introducciones permanecen para 1.3/1.4; RF-04 completo sigue sujeto a las demás subtareas. No se infiere que todo el RF esté probado por la aceptación de 1.2.

## RF-04 — avance probado de 1.2 (checkpoint histórico)

Build propio 1.2 y pruebas dirigidas C 4/4 + Lua 65/65 aprobados: equipo global en cruces observados, orden, censo, PC lleno, guardado/Continue. La prueba C incluye debilitado, huevo, correo, acompañante y comparación byte a byte; las dinámicas no cubren todos esos estados simultáneamente. RF-04 no se cierra aún: faltan reaparición/centros, cortes y regresión de introducciones. Ver `PROJECT_STATUS.md`.


## RF-04 — avance 1.2 no validado

La ruta activa del hub ya no deposita equipo y los viajes completados seleccionan KEEP; la asignación de identidad individual se mantiene. Faltan build y pruebas dirigidas de las tres regiones, datos individuales, PC lleno y persistencia propia. No se acredita aún RF-04.


# Estado vigente de guardado — cierre 1.1, 2026-12-03

El usuario aprobó el cierre de 1.1 y excluyó compatibilidad/migración con partidas originales de Pokémon World. Los hallazgos de v14/v15 en la matriz inferior son evidencia histórica del motor, no tareas activas ni requisitos de Adventura Mundi. La fixture auténtica v14 no se probó y queda fuera de alcance. El contrato propio v16/`AMND` y sus pruebas figuran en `SAVE_COMPATIBILITY.md` y `BUILD.md`; mantener como riesgo activo solo la integridad y evolución segura de partidas propias. La auditoría general no se repitió.


**Vigencia:** la matriz y los subrequisitos originales de este informe describen la auditoría histórica de v3.1 y el motor base. La especificación operativa es [v3.3](v3.3/DESIGN_MASTER.md); su texto RF-01–37 y la comparación literal están en [TRACEABILITY](v3.3/TRACEABILITY.md). Las pruebas de la base conservan su resultado, sin demostrar los requisitos nuevos.

Fecha: 2026-12-02. Base `2c690f10db1f39f1ca325109abee2d01911f8c59`, rama local `phase0-audit`. Fuente de diseño: `DESIGN_MASTER.md` v3.1. Se inspeccionó código, se ejecutaron validadores de fuente y se compiló una ROM de referencia en Ubuntu. Aún no se ha probado manualmente ninguna campaña ni partida; ningún requisito se declara funcionalmente superado. La tabla siguiente conserva los 37 textos literales como índice; la evidencia, subidentificadores, riesgos y pruebas figuran a continuación.

| ID | Requisito original | Bloque principal | Validación dinámica |
|---|---|---|---|
| RF-01 | Huevo inicial de Latios o Latias según el protagonista, con IV perfectos y EV máximos repartidos equitativamente. | [STARTER_EGG.md](historico/v3.1/STARTER_EGG.md) | Sin auditar |
| RF-02 | Exclusión completa del contenido jugable y narrativo de Arceus. | [ARCEUS_EXCLUSION.md](historico/v3.1/ARCEUS_EXCLUSION.md) | Sin auditar |
| RF-03 | Kanto, Johto y Hoenn completas. | [REGIONS.md](historico/v3.1/REGIONS.md) | Parcial: inicios de las tres campañas |
| RF-04 | Conservar exactamente el mismo equipo al cambiar de región. | [GLOBAL_TEAM.md](historico/v3.1/GLOBAL_TEAM.md) | Base probada parcialmente; comportamiento divergente documentado |
| RF-05 | Elegir cualquier Pokémon del equipo como acompañante. | [FOLLOWERS.md](historico/v3.1/FOLLOWERS.md) | Sin auditar |
| RF-06 | Monturas terrestres, acuáticas y aéreas para todas las especies apropiadas. | [MOUNTS.md](historico/v3.1/MOUNTS.md) | Sin auditar |
| RF-07 | Experiencia para todo el equipo. | [DIFFICULTY.md](historico/v3.1/DIFFICULTY.md) | Sin auditar |
| RF-08 | Multiplicador de experiencia configurable. | [DIFFICULTY.md](historico/v3.1/DIFFICULTY.md) | Sin auditar |
| RF-09 | Dificultad modificable durante la partida. | [DIFFICULTY.md](historico/v3.1/DIFFICULTY.md) | Sin auditar |
| RF-10 | Escalado aleatorio de entrenadores. | [DIFFICULTY.md](historico/v3.1/DIFFICULTY.md) | Sin auditar |
| RF-11 | Vivienda comprable, limitada a una propiedad residencial. | [HOUSING.md](historico/v3.1/HOUSING.md) | Sin auditar |
| RF-12 | Bases secretas en cuevas y árboles. | [HOUSING.md](historico/v3.1/HOUSING.md) | Sin auditar |
| RF-13 | Cama y PC en la vivienda. | [HOUSING.md](historico/v3.1/HOUSING.md) | Sin auditar |
| RF-14 | Sprites personalizados del protagonista. | [CUSTOMIZATION.md](historico/v3.1/CUSTOMIZATION.md) | Sin auditar |
| RF-15 | Pokédex completamente obtenible sin ayuda externa. | [POKEDEX.md](historico/v3.1/POKEDEX.md) | Auditado en 9.1. Quedan 25 entradas obligatorias sin vía localizada. |
| RF-16 | Postgame con entrenadores generados proceduralmente. | [POSTGAME.md](historico/v3.1/POSTGAME.md) | Acreditado en 8.1 y 8.5. |
| RF-17 | Revanchas ilimitadas mediante Buscapelea. | [REMATCHES.md](historico/v3.1/REMATCHES.md) | Sin auditar |
| RF-18 | Traducción completa al español. | [TRANSLATION.md](historico/v3.1/TRANSLATION.md) | Sin auditar |
| RF-19 | Arquitectura preparada para futuras regiones. | [REGIONS.md](historico/v3.1/REGIONS.md) | Sin auditar |
| RF-20 | Habilidades de campo independientes de los movimientos de combate. | [FIELD_MOVES.md](historico/v3.1/FIELD_MOVES.md) | Sin auditar |
| RF-21 | Escalado salvaje según etapa evolutiva. | [WILD_ENCOUNTERS.md](historico/v3.1/WILD_ENCOUNTERS.md) | Sin auditar |
| RF-22 | Acariciar y alimentar a los Pokémon. | [FOLLOWERS.md](historico/v3.1/FOLLOWERS.md) | Sin auditar |
| RF-23 | Reacciones del acompañante según amistad y entorno. | [FOLLOWERS.md](historico/v3.1/FOLLOWERS.md) | Sin auditar |
| RF-24 | Hasta seis Pokémon viviendo libremente dentro de la propiedad. | [RESIDENT_POKEMON.md](historico/v3.1/RESIDENT_POKEMON.md) | Sin auditar |
| RF-25 | Jardín propio y cultivo de bayas. | [GARDENING.md](historico/v3.1/GARDENING.md) | Sin auditar |
| RF-26 | Banco y cuenta de ahorros con intereses diarios. | [BANKING.md](historico/v3.1/BANKING.md) | Acreditado en alcance dirigido. El cobro de competiciones se integra en 8.3–8.5. |
| RF-27 | Entrenamiento de EV en instalaciones propias mediante tiempo. | [EV_TRAINING.md](historico/v3.1/EV_TRAINING.md) | Sin auditar |
| RF-28 | Ciclo de día y noche. | [TIME_SYSTEM.md](historico/v3.1/TIME_SYSTEM.md) | Sin auditar |
| RF-29 | Estaciones del año de siete días reales. | [WEATHER_AND_SEASONS.md](historico/v3.1/WEATHER_AND_SEASONS.md) | Sin auditar |
| RF-30 | Clima dinámico con efectos ambientales, de combate, cultivo y comportamiento. | [WEATHER_AND_SEASONS.md](historico/v3.1/WEATHER_AND_SEASONS.md) | Sin auditar |
| RF-31 | Torneos regionales diarios. | [TOURNAMENTS.md](historico/v3.1/TOURNAMENTS.md) | Integración jugable acreditada en 8.3. |
| RF-32 | Campeonato mundial diario. | [TOURNAMENTS.md](historico/v3.1/TOURNAMENTS.md) | Motor validado en 8.2 e integración jugable acreditada en 8.4. |
| RF-33 | MT reutilizables. | [REUSABLE_TMS.md](historico/v3.1/REUSABLE_TMS.md) | Sin auditar |
| RF-34 | Acceso remoto al PC. | [Referencia histórica v3.3](v3.3/REMOTE_PC.md) | Retirado por decisión expresa |
| RF-35 | Personalización de ropa, pelo y accesorios. | [CUSTOMIZATION.md](historico/v3.1/CUSTOMIZATION.md) | Sin auditar |
| RF-36 | Pokédex con hábitats y métodos de evolución. | [POKEDEX.md](historico/v3.1/POKEDEX.md) | Auditado en 9.1 con diferencias documentadas. |
| RF-37 | Crianza Pokémon en la propiedad. | [BREEDING.md](historico/v3.1/BREEDING.md) | Sin auditar |

Todas las filas anteriores quedan «Sin auditar» **en ejecución de ROM**. La clasificación estática detallada sigue debajo. «Existente» solo significa que se localizó código o configuración; el cumplimiento completo exige pruebas en emulador y campañas.

## Clasificación estática y subrequisitos RF-01 a RF-19

Clases: **E** soporte existente sin validar; **P** soporte parcial o conflicto; **M** modificación/implementación necesaria; **D** decisión pendiente. Los subidentificadores son estables y remiten al detalle normativo íntegro del bloque principal y del maestro. En toda fila queda pendiente la prueba indicada.

| ID | Subidentificadores auditados | Clase | Evidencia concreta | Dependencia, riesgo y prueba pendiente |
|---|---|---|---|---|
| RF-01 | RF-01.a entrega única adicional según sexo e inicial regional; RF-01.b 31 IV/85 EV por atributo, neutra, amistad 191 si 255, habilidad y shiny natural; RF-01.c 100 pasos válidos, persistencia, Pokédex y excepción solo para este huevo; RF-01.d equipo/PC lleno | M+D | `src/starter_choose.c`, `src/egg_hatch.c:311`, `src/pokemon.c` | D-01/P-04; guardado y viajes. Probar ambos protagonistas, reinicios, equipo lleno y huevos ordinarios. |
| RF-02 | RF-02.a especie/formas/Pokédex; RF-02.b encuentros, regalos, crianza, entrenadores y generadores; RF-02.c objetos, eventos, diálogos y creación; RF-02.d símbolos internos necesarios | P | `include/config/species_enabled.h:304` desactiva familia; `src/data/items.h` conserva Placas; `ValidateGen13.py` pasó | La búsqueda de símbolos no demuestra inaccesibilidad. Probar todas las rutas de adquisición y auditar textos. |
| RF-03 | RF-03.a Kanto; RF-03.b Johto; RF-03.c Hoenn; RF-03.d ligas, historias y regresión | E | `Makefile` exige `ALL_REGIONS=1`; `src/regions.c`; `ValidateZoneStructure.py` pasó con UTF-8: 399/249/501 mapas, más 2 del hub | Mapa registrado no acredita campaña completa. Recorrer las tres con partidas desechables. |
| RF-04 | RF-04.a conservar todos los datos individuales; RF-04.b sin duplicación/pérdida; RF-04.c progreso regional independiente e iniciales originales | P | `src/regional_travel.c` guarda equipos por región y ofrece `REGIONAL_TEAM_RECALL`; `src/region_switch.c:291,441` deposita el equipo en primera entrada | Conflicto con «exactamente el mismo equipo». Probar PC lleno, correo, huevos, seguidor y viajes. |
| RF-05 | RF-05.a cualquier miembro no huevo; RF-05.b selección persistente en mapa/viaje/guardado; RF-05.c especies/formas, colisiones y eventos | E | `include/config/overworld.h:62`, `src/swsh_party_menu.c`, `src/event_object_movement.c`; `SaveBlock2.followerSlot` fijado por aserción | Probar formas, reordenación, cambio regional y límite de sprites. |
| RF-06 | RF-06.a terrestre/acuática/aérea y Latios/Latias; RF-06.b menú, velocidad y gráficos; RF-06.c Surf/Cascada/Buceo/Vuelo tradicional; RF-06.d prohibición vuelo libre y restricciones | P | `src/field_player_avatar.c`, `src/field_move.c`; `FEATURES.md:226-239` declara Sky Charm con vuelo libre | Conflicto expreso con §7. Auditar especies, terreno, escenas y VRAM. |
| RF-07 | RF-07.a EXP para todo el equipo; RF-07.b configuración y persistencia | E | `include/config/item.h:33`, `include/config/battle.h:26`; `FEATURES.md:261-268` indica Shared Exp desactivado por defecto | Probar combate, huevos, debilitados y cambio de opción. |
| RF-08 | RF-08.a multiplicador 0,5/1/1,5/2; RF-08.b efecto y persistencia | E | `FEATURES.md:270-289` enumera Exp Rate; opciones y `src/battle_script_commands.c` por verificar | Comparar EXP real con escenarios fijos y guardar/cargar. |
| RF-09 | RF-09.a dificultad mutable; RF-09.b escalado conmutable; RF-09.c media excluye huevos e incluye debilitados; RF-09.d Fácil/Experto y jefes pendientes | M+D | `FEATURES.md:261-268` declara ausencia de Hard Mode; `src/region_switch.c:62` solo sincroniza revanchas HARD | D-02; progresión y persistencia. |
| RF-10 | RF-10.a Normal 85–110 % y Difícil 95–120 %; RF-10.b redondeo, 1–100 y sorteo independiente uniforme; RF-10.c una vez por combate y nuevo en revancha; RF-10.d especies argumentales, movimientos legales y media vacía | M+D | `src/trainer.c`, `src/battle_setup.c`, `src/battle_net.c`; no se halló la distribución aprobada | D-02 para jefes; pruebas estadísticas con semillas y regresión narrativa. |
| RF-11 | RF-11.a vivienda piloto comprable; RF-11.b propiedad única, persistencia y mudanza segura; RF-11.c casa, decoración, jardín, residentes e instalaciones | M+D | `src/secret_base.c` es base secreta, no vivienda convencional; no se localizó controlador de propiedad | D-04; mapa, objetos y guardado. Probar compras repetidas y pertenencias. |
| RF-12 | RF-12.a bases en cuevas/árboles; RF-12.b coexistencia con vivienda; RF-12.c decoración, colisiones y persistencia regional | P | `src/secret_base.c`, `data/scripts/secret_base.inc`, `include/secret_base.h` | Sistema presente, recuperación/coexistencia sin probar. |
| RF-13 | RF-13.a cama cura equipo; RF-13.b PC global; RF-13.c acceso desde vivienda | M | `src/pokemon_storage_system.c` y scripts de centros son componentes existentes | Depende de RF-11/04; probar estado de equipo y cajas. |
| RF-14 | RF-14.a sprites completos y colores; RF-14.b persistencia; RF-14.c caminar, correr, bici, monturas, Surf, Vuelo, combate y campo | E | `src/player_outfit.c`, `src/data/player_outfits/`; `FEATURES.md:304-310` enumera cuatro estilos y seis colores | Recorrer animaciones, sexo, mapa, combate y coste gráfico. |
| RF-15 | RF-15.a distinguir especies implementadas/obtenibles/requeridas; RF-15.b evolución/ítems sin intercambio; RF-15.c legendarios fallidos recuperables; RF-15.d Arceus excluido | Auditado en 9.1 | `test/overworld/AuditPokedex.py`, tablas enlazadas, scripts y mGBA | [Censo y faltas](PHASE9_1.md) |
| RF-16 | RF-16.a Battle Net indefinida; RF-16.b equipos coherentes/legales/variados; RF-16.c dificultad y nivel 100; RF-16.d RNG reproducible y exclusiones | Acreditado en 8.1 y 8.5 | `src/battle_net.c`, `data/scripts/battle_net.inc` | [Regresión y evidencias](PHASE8_CLOSE.md) |
| RF-17 | RF-17.a recarga 100 pasos persistente; RF-17.b 50 % independiente/visible y consumo sin respuestas; RF-17.c interiores/cuevas/gimnasios y derrotados; RF-17.d sin premios únicos y niveles nuevos; RF-17.e obtención/solicitudes/jefes | P+D | `src/vs_seeker.c:233`, `FEATURES.md:162-173` describe solo Kanto y 85 grupos | D-03; cobertura y probabilidad no demostradas. Pruebas con semillas y todos los contextos. |
| RF-18 | RF-18.a diálogos/menús/mapas/combate; RF-18.b objetos, movimientos, habilidades y Pokédex; RF-18.c caracteres/anchos y exclusión narrativa | M | `data/text/`, `charmap.txt`; cadenas y `FEATURES.md` en inglés | Recursos traducidos requieren permisos; P-09. Validar todas las pantallas. |
| RF-19 | RF-19.a configuración regional separada; RF-19.b sistemas globales compartidos; RF-19.c límites reales sin ROM ampliada | P | `src/regions.c`, `src/region_switch.c`, `src/regional_travel.c`; `RegionalTravelSave.teams[3]` | No ampliar regiones antes de medir ROM/memoria; revisar arreglos fijados a tres. |

## Clasificación estática y subrequisitos RF-20 a RF-37

**V** indica validación dirigida posterior con alcance registrado en este documento.

| ID | Subidentificadores auditados | Clase | Evidencia concreta | Dependencia, riesgo y prueba pendiente |
|---|---|---|---|---|
| RF-20 | RF-20.a independencia de movimientos/PP; RF-20.b trece habilidades, tabla especie/forma y excepciones; RF-20.c desbloqueo, medalla, equipo, salud, mapa y selección; RF-20.d ficha y animaciones; RF-20.e Teletransporte seguro | P | `include/config/qol_field_moves.h:6-11`, `src/field_move.c`; Treparrocas desactivado en `include/config/overworld.h:14`, Torbellino por colisión en `data/scripts/field_move_scripts.inc:513` | Falta cobertura §8. Probar cada habilidad, región y restricción argumental. |
| RF-21 | Límites por etapa y forma, media ajustada, 2 % en la referencia y 98 % proporcional hasta ±20 | V | `src/wild_scaling.c`, `src/wild_encounter.c`, `src/wild_encounter_ow.c`, `src/dexnav.c` | Validación dirigida de 4.3. Ver tabla de evidencias y límites al comienzo de este documento. |
| RF-22 | RF-22.a acariciar/alimentar/consultar/reaccionar; RF-22.b bayas y amistad limitada; RF-22.c sin hambre/sed/deterioro no aprobado | M | `src/event_object_movement.c`, `src/berry.c`, `src/pokemon.c` son bases reutilizables | Evitar EXP de amistad ilimitada y estados persistentes innecesarios. |
| RF-23 | RF-23.a amistad/especie/lugar/clima/hora/salud/entorno/sucesos; RF-23.b textos/animaciones sin interrupción repetitiva; RF-23.c persistencia del acompañante | M | `src/event_object_movement.c`, `src/rtc.c`, `src/field_weather.c` | Depende RF-05/28/30; presupuesto de sprites y texto. |
| RF-24 | Hasta seis miembros no huevo del equipo activo, movimiento e interacción por ranura | Cerrado en 7.2–7.3, integrado en 7.9 | `src/private_garden.c`, `src/follower_helper.c` | Representación temporal, selección del acompañante conservada y oportunidad de regalo compartida. [Evidencias](PHASE7_CLOSE.md) |
| RF-25 | Ciclo de cultivo, persistencia regional, tiempo y clima compatibles, cosecha madura persistente | Cerrado en 7.4 | `src/berry.c`, `src/private_garden_crops.c`, `src/clock.c` | Alcance validado y aprobado. [D-06 y pruebas](PHASE7_4.md#cierre-estable) |
| RF-26 | Cuenta global por PC, interés de D-07, ahorro automático y acreditación íntegra o pendiente de premios | Acreditado en alcance dirigido | `src/bank.c`, `src/bank_menu.c`, `src/battle_script_commands.c` y `src/competition.c` | [Ahorro, interés y cobro integrado](PHASE8_CLOSE.md) |
| RF-27 | Consola de IV y EV gratuita, con selección por ranura, edición reversible hasta confirmar y reparto opcional | Cerrado en 7.5 | `src/swsh_party_menu.c`, `data/maps/PrivateIsland_Chalet2F` | [V32-07, D-08 y pruebas](PHASE7_5.md) |
| RF-28 | RF-28.a reloj y paletas/eventos; RF-28.b cultivos/acompañantes; RF-28.c historia y fallo RTC | P | `src/rtc.c`, `src/clock.c`, `include/config/overworld.h:93-98`; `FEATURES.md:241-252` declara día/noche | RTC falso desactivado; fallback no probado. |
| RF-29 | RF-29.a cuatro estaciones de 7 días reales y ciclo 28; RF-29.b coherencia regional/efectos; RF-29.c sin cambiar encuentros/evolución/accesos; RF-29.d fecha de referencia | M+D | `src/rtc.c`, `src/field_weather.c`; no controlador estacional localizado | D-09; persistencia, calendario, retrocesos y paletas. |
| RF-30 | RF-30.a región/mapa/estación/tiempo; RF-30.b apariencia, combate, cultivos y conducta; RF-30.c interiores, scripts/eventos; RF-30.d sin alterar especies ni probabilidades | P | `src/field_weather.c`, `src/coord_event_weather.c`, `src/battle_main.c` | Clima de base no demuestra ciclo dinámico ni integraciones. Probar transiciones y combates. |
| RF-31 | RF-31.a torneo diario en cada región; RF-31.b participantes/equipos/dificultad; RF-31.c recompensas y registro temporal | Acreditado en 8.3 | `src/competition.c`, `src/competition_desk.c` y terminales de Liga | [Informe y pruebas](PHASE8_3.md) |
| RF-32 | RF-32.a conservar/ampliar mundial; RF-32.b edición diaria y días posteriores; RF-32.c variantes/nivel 100/clasificación; RF-32.d recompensas seguras | Acreditado en 8.4 | `src/competition.c`, `src/competition_desk.c` y mostrador del Domo | [Informe y pruebas](PHASE8_4.md) |
| RF-33 | RF-33.a uso ilimitado y persistencia, RF-33.b compatibilidad, RF-33.c propiedad única y economía | V | `src/item.c`, `src/swsh_item_menu.c`, `src/shop.c` y guiones de obtención | Validación dirigida de 4.4. Ver tabla de evidencias y límites al comienzo de este documento. |
| RF-34 | Acceso remoto por menú u objeto | Retirado | El Box Link heredado se desactiva y se retira su entrega. | O-11 sustituida y D-11 cerrada. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto) |
| RF-35 | RF-35.a ampliar estilos/colores; RF-35.b ropa/pelo/accesorios y sprites de desarrollo; RF-35.c persistencia/animaciones; RF-35.d alternativa precompilada si capas no caben | P+D | `src/player_outfit.c`, `src/data/player_outfits/` cubren estilos/colores, no acreditan pelo/accesorios | D-10 condicional; medir VRAM/ROM antes de elegir diseño gráfico. |
| RF-36 | RF-36.a hábitats/regiones/rutas/métodos captura; RF-36.b evolución/objetos/condiciones; RF-36.c habilidades campo/monturas; RF-36.d generar desde datos reales | Auditado en 9.1 | `src/pokedex_plus_hgss.c`, `src/pokedex_area_screen.c` y tabla de especies | [Cobertura y diferencias](PHASE9_1.md) |
| RF-37 | Guarderías originales, compatibilidad e herencia, identidad, costes y persistencia | Cerrado en 7.8 | `src/daycare.c`, `src/egg_hatch.c`, `src/regional_travel.c` | Eclosión del inicial a los 100 pasos y ciclos originales del resto acreditados. [Evidencias](PHASE7_8.md) |

## Restricciones transversales, conflictos y evidencia

| ID | Hallazgo verificable | Riesgo / siguiente validación |
|---|---|---|
| T-01 campañas | Hay código y mapas de tres regiones; `ValidateZoneStructure.py` pasó y el build Ubuntu produjo ROM. `StoryProgress` ejercitó contextos regionales, guardado y Continue. `KantoPlay`, `JohtoPlay` y `HoennPlay` pasaron hasta sus primeros hitos (8/8, 11/11 y 10/10); `RegionalTravel` pasó 225/225. | Cobertura argumental y de viaje **parcial**. Ocho medallas, liga y retorno de cada campaña aún no recorridos. |
| T-02 guardado | `include/constants/global.h:8-9` fija versión 15 y mínimo de layout 14; `FEATURES.md:42` aún indica 14. `src/save.c` usa dos slots de 14 sectores y comprueba versión/checksum. `RefuseV13`, `TravelSaveContinue`, `RegionalTravelStorage` y `SaveResetStress` pasaron en fixtures desechables. | Inconsistencia documental heredada. Migración v14→v15 y partidas completas aún sin validar; véase `SAVE_COMPATIBILITY.md`. |
| T-03 memoria/gráficos | `ld_script_modern.ld:9-11` limita ROM a 32 MiB, EWRAM a 256 KiB e IWRAM a 32 KiB. ELF/mapa: ROM 23 333 768 B, EWRAM 239 468 B, IWRAM 28 212 B. Sonda dinámica de heap: 11 520 B en hub, 15 068 B con menú, 11 520 B al cerrar. | Máximo global de heap, pila, VRAM y sprites simultáneos sin medir. Véase `MEMORY_BUDGET.md`. |
| T-04 tiempo | `OW_USE_FAKE_RTC FALSE`; `src/rtc.c` detecta errores. | Falta política aprobada para ausencia/retroceso/avance prolongado; P-03. |
| T-05 regiones/equipo | Primera visita deposita equipo; visitas posteriores permiten memoria regional. | RF-04 requiere reconciliación técnica sin cambiar la regla v3.1. |
| T-06 vuelo | Sky Charm ofrece vuelo libre según `FEATURES.md` y código de campo. | Contradice §7; no modificar en esta fase. |
| T-07 Arceus | Familia desactivada, Placas conservadas internamente. `ValidateGen13.py` pasó. | No acredita ausencia narrativa ni todas las rutas de obtención. |
| T-08 fuentes/créditos | `CREDITS.md` enumera procedencia; no se encontró licencia general inequívoca en la raíz. | Verificar permisos de cada componente y gráfico antes de copiar o publicar. |
| T-09 instrucciones | La base no traía `AGENTS.md`; copia raíz y `game/AGENTS.md` iguales, sin otro AGENTS más específico. | `.gitignore` ignora `AGENTS.md` y `docs/*`: integración local invisible en `git status`. Respetar política privada existente. |

`python tools/verify_spec.py` pasó: 32 bloques, 35 535 bytes, SHA-256 `63318ebcd7f46c499f540f8e336e8fc1c929e6c89807f76316a69034ceeb4cee`. En Windows, `python test/validate-host.py` informó 26/44 con cp1252 y **35/44** con UTF-8; los nueve fallos restantes se contrastaron en Ubuntu sin alterar fuentes ni baselines. Allí `validate-host.py` pasó **44/44**, `SavePatch.py --probe` **43/43** expresiones ABI y paletas **4/4**. `make modern -j8` produjo ROM/ELF/mapa con código 0; SHA-256 de ROM `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`. El smoke Lua reanudado pasó **4/4 casos, 88 aserciones**; viajes, almacenamiento, guardado con reinicios y tres tramos iniciales de campaña pasaron los casos dirigidos detallados en `BUILD.md`. `make check` global sigue interrumpido (código 15, `Killed`); su caso de animación se estancó también al aislarlo, sin veredicto funcional. La auditoría técnica del motor original tiene evidencia reproducible para los escenarios probados; no acredita campañas completas ni todas las combinaciones de guardado.

**§28 en Fase 0:** funcionalidad implementada y cambios de motor: no aplicables, porque esta fase solo inicializa/audita. Se generó una ROM de referencia sin cambios funcionales, identificada en `BUILD.md`. Impacto incremental de código en ROM/RAM/guardado: cero; ocupaciones de referencia medidas estáticamente en `MEMORY_BUDGET.md`. Este registro no autoriza la Fase 1.

## Auditoría diferencial v3.1 → v3.3 (2026-12-02)

La columna «base» remite a la clasificación y evidencia de código de las tablas anteriores; las pruebas dinámicas únicamente cubren los escenarios enumerados arriba. «Reutilizar» designa un candidato técnico, no cumplimiento probado. Los subidentificadores `.a`–`.e` de las tablas anteriores son **históricos** cuando su regla fue sustituida; el detalle vigente está en cada bloque v3.3.

| RF | Base y evidencia reutilizable | Diferencia v3.3 y acción mínima propuesta | Dependencia, riesgo y prueba pendiente |
|---|---|---|---|
| RF-01 | `starter_choose`, `egg_hatch`; sin prueba del huevo especial | Sin cambio sustancial; adaptar entrega/pasos, añadir parámetros especiales | D-01/P-04; sexo, equipo lleno, reinicio y eclosión |
| RF-02 | Especie desactivada; validador 44/44 parcial | Excluir juego y narrativa; conservar símbolos internos útiles | Rutas de adquisición, textos y regresión de scripts |
| RF-03 | Tres campañas; solo tramos iniciales probados | Nuevo origen Hoenn y umbral Liga+50 %; adaptar viaje e introducciones | Denominador capturable, scripts, recorridos completos |
| RF-04 | Viaje/PC/guardado dirigidos pasaron; equipo regional divergente | Reutilizar equipo y PC globales; adaptar transición para continuidad íntegra | Persistencia y duplicación; PC lleno, huevos, Continue |
| RF-05 | Seguidor presente, sin cobertura completa | Mantener elección de equipo; adaptar persistencia/contextos | Sprites, formas, viaje y guardado |
| RF-06 | Bici/campo presentes; Sky Charm divergente | Retirar monturas/vuelo libre; adaptar bici universal y vuelo tradicional | Scripts, mapas, gráficos y habilidades |
| RF-07 | EXP compartida configurable existente, no probada | Reutilizar y activar conforme al requisito | Combates, huevos, debilitados y persistencia |
| RF-08 | Opciones EXP existentes, no probadas | Reutilizar multiplicador aprobado | Fórmulas y persistencia con combates fijos |
| RF-09 | Opciones originales, sin prueba específica | Retirar selector y apagado de escalado; dificultad única | Regresión de menús, guardado y scripts |
| RF-10 | `trainer`/`battle_setup`; fórmula no acreditada | Adaptar 85–115 % del máximo, excluyendo huevos e incluyendo debilitados; IA/equipos existentes | Semillas, límites, movimientos y suite de combate abierta |
| RF-11 | Base secreta, sin propiedad isleña | Isla y dos compras bancarias nuevas; chalet amueblado; eliminar catálogo | Banco/guardado/mapa; doble compra y saldo |
| RF-12 | Base secreta existente, sin prueba funcional | Conservar sistema; comprobar coexistencia con chalet | Regresión de decoración/guardado |
| RF-13 | Cama/PC de motor reutilizables | Adaptar al chalet; sin interfaz nueva si la existente sirve | Curación, cajas, retorno y guardado |
| RF-14 | Atuendos existentes; recursos completos no acreditados | Adaptar seis apariencias completas; sin capas modulares | ROM/VRAM, sexo, animaciones, licencia de sprites |
| RF-15 | Pokédex existente; obtención total no probada | Conservar interfaz; resolver solo rutas faltantes | Censo capturable, evolución y Arceus |
| RF-16 | Battle Net existente; equipos no validados | Reusar equipos completos, clases, nombres y sprites; retirar generación individual | Legalidad de equipos, variedad y combate |
| RF-17 | Buscapelea existente con cobertura parcial | Ampliar a todos los derrotados; reusar variantes o equipo original | D-03; persistencia, jefes/eventos únicos, niveles |
| RF-18 | Texto mayoritariamente inglés | Traducción nueva sobre interfaces actuales | Fuentes, anchura, licencia y regresión textual |
| RF-19 | Tres regiones y tablas de tres presentes | Retirar expansión futura; conservar configuración compartida | No añadir infraestructura, regresión regional |
| RF-20 | Motor de campo parcial | Adaptar habilidades por aprendizaje, sin movimiento equipado | Medallas, mapas, excepciones, PP y submenú |
| RF-21 | Distribución aprobada acreditada en 4.3 | Generador común con 2 % para la referencia y 98 % proporcional | Media, etapa, pesos, simulación y métodos dirigidos en `TEST_PLAN.md` |
| RF-22 | Bayas/amistad/seguidor reutilizables | Interacciones básicas; retirar estados adicionales | Límites de amistad, texto y animaciones |
| RF-23 | Seguidor/RTC/clima reutilizables | Reacciones genéricas; retirar lógica granular | RF-05, hora/clima y presupuesto gráfico |
| RF-24 | Equipo activo y sprites reutilizables | Mostrar hasta seis en parcela; eliminar almacén/identidad residente | RF-11; sprites simultáneos, sin duplicación |
| RF-25 | Sistema de bayas existente | Adaptar huerto isleño sin reglas estacionales | RTC, guardado, crecimiento y retroceso |
| RF-26 | Dinero/PC existentes; banco no acreditado | Banco solo en PC, ahorro 25 %, interés 2 %; saldo nuevo mínimo | D-07/P-03; 999.999.999 ₽, redondeo, duplicación |
| RF-27 | EV/IV Changer existente según auditoría | Reutilizar editor desde consola; retirar instalación temporal | Límites legales, acceso, persistencia |
| RF-28 | RTC/día-noche existentes | Conservar fuente de tiempo; adaptar política de fallo | P-03, RTC ausente y retrocesos |
| RF-29 | Sin estaciones acreditadas | Requisito estacional eliminado; paletas opcionales al final | No reservar estado ni recursos de estaciones |
| RF-30 | Clima y combate existentes | Clima día/noche simplificado en mapas libres; adaptar efecto de combate | Clima fijo, porcentajes y transición temporal |
| RF-31 | Battle Dome/Net reutilizables | Ocho participantes, cuadro ligero y 10 M ₽ | Mostradores, catálogos y combates acreditados en 8.3 |
| RF-32 | Cuadro fijo de 15 documentado | 32 participantes, cuadro ligero y 30 M ₽ en 8.2 | Acreditados en 8.4, con regresión integrada en 8.5 |
| RF-33 | MT reutilizables acreditadas en 4.4 | Unicidad en entregas y compras mediante la propiedad global | Enseñanza, economía y persistencia en `TEST_PLAN.md` |
| RF-34 | PC físicos y Box Link heredado | PC físicos conservados, Box Link retirado | Identificador histórico. La retirada elimina 9.3, incluidos sus criterios específicos. |
| RF-35 | Estilos/colores existentes | Limitar a RF-14; retirar ropa/pelo/accesorios modulares | Seis sprites completos, memoria gráfica |
| RF-36 | Pokédex Plus/área existentes | Conservar páginas; retirar ampliación de hábitats | Exactitud de localización/evolución, censo |
| RF-37 | Guardería y eclosión existentes | Crianza tradicional; retirar instalación doméstica | Huevo RF-01, viajes, guardado |

Las diferencias v3.2→v3.3 concretas (RF-09/10/11/16/17/26/31/32/34) y las simplificaciones ya aprobadas en v3.2 constan literalmente en `v3.3/TRACEABILITY.md`. La clasificación anterior no sustituye una prueba. `Front anims work` quedó en 1/97, `make check` terminó con código 15, y las campañas completas y picos globales de memoria siguen abiertos.
