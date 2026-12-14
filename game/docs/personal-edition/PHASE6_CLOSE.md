# Cierre de la Fase 6 — Isla Privada, chalet y banco básico

## Subtareas y evidencia reutilizada

| Subtarea | Estado y evidencia |
|---|---|
| 6.1 | Completada. Contrato bancario, representación de nueve cifras, conversión, límites y persistencia. Evidencia C y partidas v16/AMND anteriores, incluida la recuperación de slot y el escritor de competición. |
| 6.2 | Completada. Banco desde PC, apertura, depósitos, retiradas e importe máximo. Se reutilizan las pruebas de menú y las puertas reales entre regiones. |
| 6.3 | Completada con aprobación visual. Se reutiliza PrivateIsland 61/61 para exterior de 92 × 80, cinco escaleras, Surf, Cascada, límites acuáticos, acompañante y retorno. |
| 6.4 | Completada. Compra de la isla y ferri. Se reutilizan transacciones, cancelaciones, acceso sin autorización internacional y rutas marítimas originales. |
| 6.5 | Completada con aprobación visual. Construcción instantánea. Se reutilizan las pruebas de contrato de compra única, los casos de saldo justo y el solar vacío tras restaurar el slot anterior a la construcción. |
| 6.6 | Completada con aprobación visual. Se reutilizan el recorrido de ambas plantas y pruebas de puertas, pasillo del PC, mobiliario, acompañante y Continue en ambos interiores. |
| 6.7 | Completada. Se reutilizan 91/91 comprobaciones ejecutadas sobre la ROM final para cama, PC, cajas, banco, ferri y recuperación de slot. |
| 6.8 | Completada. Se reutilizan 178/178 comprobaciones sobre la misma ROM, incluidas SecretBaseTerrains 88/88 y SecretBaseMoveStress 25/25. Cubren las seis modalidades, decoración, traslado, desmantelamiento, compras, viajes regionales y recuperación. |
| 6.9 | Completada en alcance dirigido. Una prueba integrada residencial (16/16), otra de recuperación (5/5) y comprobaciones estáticas y del guardado de ambas generaciones. |

Las pruebas históricas acreditan las rutas y condiciones que conservan sus dependencias. Las suites ya incluidas en acumulados de 6.7 y 6.8 se cuentan en su grupo original. El total nuevo de 6.9 es 21 comprobaciones en mGBA, aparte del análisis de los slots y de los validadores estáticos.

## Integración y persistencia

La partida de entrada es la base roja decorada de 6.8. Se preparan una copia sin propiedades, sin permiso internacional y con un Pokémon herido. Se coloca al jugador ante el PC convencional de Oldale y después ante el personal de Ciudad Calagua. Las operaciones bancarias, las compras, el ferri y cada desplazamiento residencial se realizan mediante el mando. El depósito de 1 ₽ deja 5.000 ₽ de efectivo y 899.999.999 ₽ en el banco. Cada compra resta 50.000.000 ₽ y mantiene la cartera. La opción de construcción desaparece después de comprar el chalet y el billete residencial sigue siendo gratuito. Después de descansar se deposita un Pokémon en las cajas y se retira 1 ₽ desde el PC del chalet. Se regresa por el ferri a Calagua con ambas propiedades y la base decorada.

Los dos slots antes de la inyección tienen 14/14 sectores, checksum regional válido y v16/AMND. La generación 15 queda en Calagua (8,11), con seis Pokémon, el equipo herido, las cajas originales, 5.000 ₽ en cartera, 899.999.999 ₽ en el banco y ambas propiedades sin comprar. La 16 queda en la planta baja (2,8), con ambas propiedades, el Pokémon depositado y recuperado, 5.001 ₽ en cartera y 799.999.998 ₽ en el banco. Las dos conservan la base roja, sus decoraciones, el inventario original, la habitación del jugador y los equipos regionales. La prueba fuera del emulador compara los cuatro bloques recuperados con la generación 15. Al fallar el checksum del sector bancario de la 16, Continue restablece la 15 y confirma posición, reloj virtual, equipo, cajas, acompañante, equipos regionales, decoración y coherencia de las compras y saldos. Se conserva bankAccount en 0xF30 y las banderas 0xDD8 y 0xDD9. Para Continue en el dormitorio y la base, se reutilizan las ejecuciones de 6.6–6.8.

## Trazabilidad

| ID | Alcance del cierre |
|---|---|
| RF-11 | Una propiedad residencial. Adquisición, construcción y acceso acreditados. La parcela y los destinos residenciales de Vuelo y Teletransporte corresponden a trabajos posteriores. |
| RF-12 | Seis modalidades de base secreta, decoración, traslado y desmantelamiento acreditados junto con la propiedad residencial. |
| RF-13 | Cama matrimonial y almacenamiento global desde el PC doméstico acreditados. |
| RF-26 | Representación, persistencia, aperturas y operaciones desde PC acreditadas. Intereses, ahorro automático y política de premios pendientes. |
| V32-P05 | Capacidad de 999.999.999 ₽ y conversión y visualización de nueve cifras acreditadas. |
| O-07 | Chalet amueblado desde la construcción, con mobiliario fijo. Se conserva la decoración original de bases secretas. |
| O-08 | Acceso al mismo banco desde PC convencionales y el PC doméstico. |
| D-04 | Emplazamiento, muelle, solar y acceso residencial acreditados. La parcela y su conexión definitiva siguen pendientes. |

Las verificaciones de mapa, metatiles, scripts y puertas conservan las dimensiones, la huella, las colisiones y los gráficos aprobados. Se conservan las puertas animadas y el pasillo del PC. La cueva decorativa sigue siendo sólida y carece de evento de base secreta. Los validadores reproducen las excepciones heredadas de metatiles y los ocho warps fuera de límites. Hay 415 puertas animadas con correspondencia y sus metatiles respetan la ventana de VRAM. Pasan ABI 63/63, constantes 26/26 y exclusión de Arceus 18/18. Los 32 extractos reproducen exactamente el maestro v3.3 y coinciden las 38 entradas documentales de las dos copias.

La regresión no detectó un defecto jugable. La ROM, el ELF y el mapa conservan la identidad de 6.7 y 6.8. No se recompiló. El [presupuesto](MEMORY_BUDGET.md) registra el balance frente a 5.9 y la auditoría histórica y las muestras dinámicas. [Hashes y reproducción](BUILD.md)

## Trabajos posteriores

La referencia de la parcela es un exterior independiente de aproximadamente 20 × 15 metatiles. Se conectará desde la puerta trasera norte de la planta baja en (6,1), cerrada en Fase 6. La fachada posterior se situará al norte con una puerta de un metatile. Se prevén 28 posiciones de cultivo, dos zonas de 3 × 2 y dos de 4 × 2. La pradera central permitirá hasta seis Pokémon no huevo del equipo activo. El pozo europeo de piedra, aproximadamente de 2 × 2, está previsto en un lateral cercano a los cultivos. Su posible uso para el riego sigue pendiente de decisión funcional. Se mantienen los árboles completos, la separación gráfica de bosque y montaña y un límite montañoso inaccesible.

Quedan pendientes la parcela y sus servicios, cultivos, convivencia Pokémon, consola IV/EV, intereses, ahorro, guardería, armario y destinos residenciales de Vuelo y Teletransporte. SecretBaseTerrains y SecretBaseMoveStress ya están acreditadas. Siguen pendientes las campañas completas, la suite general de combate, los máximos dinámicos globales y la clasificación restante de suites heredadas. La Fase 7 requiere autorización expresa.
