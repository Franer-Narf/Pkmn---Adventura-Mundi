# 9.2 — Colección en solitario

La base de implementación es `76003633`, que retiró el acceso remoto al PC. La referencia de auditoría es `adventura-9.1-stable` (`c007d02a`). El alcance es RF-15, RF-36, V32-13, O-12 y P-01.

## Encuentros

| Especie o forma | Localización | Vía | Evolución en solitario |
|---|---|---|---|
| Meditite | Cueva Granito, planta de entrada | DexNav, tercer puesto | Medicham al nivel 37 |
| Linoone de Galar | Ruta 118, Hoenn | Hierba, puesto del 1 % | Obstagoon al nivel 35 o más de noche |
| Meowth de Galar | Interior de Malvalanova | DexNav, tercer puesto | Perrserker al nivel 28 |
| Corsola de Galar | Islas Espuma, sótano 3 | DexNav, tercer puesto | Cursola al nivel 38 |
| Farfetch’d de Galar | Ruta 43, Johto | Hierba, puesto del 1 % | Sirfetch’d al terminar un combate en el que haya asestado tres críticos |
| Mr. Mime de Galar | Islas Espuma, sótano 1 | DexNav, tercer puesto | Mr. Rime al nivel 42 |
| Sneasel de Hisui | Ruta Helada, sótano 2 | DexNav, tercer puesto | Subir de nivel durante el día con Garra Afilada equipada |
| Qwilfish de Hisui | Ruta 41, Johto | Surf, puesto del 5 % | Subir de nivel con Mil Púas aprendido |
| Wooper de Paldea | Ruta 32, Johto | Hierba, puesto del 1 % | Clodsire al nivel 20 |

Los puestos ordinarios reemplazan repeticiones de Wingull, Skarmory, Horsea y Bellsprout en sus propias tablas. Se conserva Aron en el encuentro ordinario de Cueva Granito y su DexNav en otras salas de la cueva. Magneton, Dewgong, Golduck y Sneasel conservan otro puesto en sus mismas tablas DexNav. Las tablas de tiempo conservan sus reglas de fallback.

## Objetos evolutivos

| Comercio existente | Stock añadido | Evolución |
|---|---|---|
| Centro comercial de Calagua, planta 2 | Piedra Día, Piedra Noche, Piedra Alba, Piedra Hielo | Roselia, Togetic y Eevee; Misdreavus y Murkrow; Kirlia macho y Snorunt hembra; Eevee |
| Centro comercial de Azulona, planta 4 | Protector, Electrizador, Magmatizador, Disco Extraño, Tela Terrible | Rhydon, Electabuzz, Magmar, Porygon2 y Dusclops, respectivamente |
| Tienda de Pueblo Caoba | Mineral Negro y Bloque de Turba | Scyther y Ursaring |

Se conservan los precios definidos para cada objeto y las condiciones argumentales de las tiendas. Los cinco objetos de Azulona usan el mismo manejador de bolsa que los objetos evolutivos anteriores. Mantienen su disponibilidad como objetos equipables. Ursaring conserva la condición nocturna del Bloque de Turba y prescinde únicamente de la condición Hisui.

La Pokédex consulta las tablas DexNav con el fallback de cada horario. La ficha nacional incluye hábitats de sus formas, mientras que la forma elegida en su ficha consulta sus localizaciones concretas. La página de evolución muestra los métodos disponibles con los datos del juego. Oculta las filas de intercambio externo, los usos desde la bolsa sin un manejador de evolución y los dos objetos de la rama de Slowpoke de Galar que carecen de fuente. Las preevoluciones y la navegación mantienen la interfaz actual. La Isla Privada carece de posición cartográfica en esa interfaz, por lo que la ubicación de Jirachi queda indicada en su inventario de obtención.

## Eventos y recuperación

Mew, Celebi, Deoxys, Lugia, Ho-Oh y los Lati conservan sus eventos, tickets y condiciones existentes. El paso por el Hall de la Fama correspondiente sigue restaurando los encuentros derrotados que ya usaban ese mecanismo. La huida mantiene la oportunidad de regresar conforme al evento. Los guiones de las islas solo registran una captura ante el resultado de captura. Johto mantiene las marcas compartidas de Ho-Oh y Lugia al inicializar Ciudad Iris. Si el mismo Pokémon ya fue capturado en Roca Ombligo, se mantiene la conclusión argumental del encuentro de Johto sin otro combate.

El errante de Hoenn derrotado se repone después de la Liga de Hoenn. Su registro de derrota `0xDE2` usa una bandera libre y el sistema existente de espera si las dos ranuras están ocupadas. Un errante capturado o que todavía esté activo conserva su estado. Las partidas anteriores pueden restaurar una derrota antigua si aún contienen el registro inactivo del errante con cero PS. Si esa ranura ya se reutilizó, aquel guardado no distingue un errante derrotado de uno capturado a través del registro.

## Jirachi y persistencia

Jirachi aparece en el claro de Isla Privada en `(63,33)`, a nivel 50. El encuentro requiere ser propietario de la isla y superar las tres Ligas. El chalet es independiente. Aparece durante el tramo nocturno de diez minutos del ciclo virtual de treinta minutos. Un combate iniciado consume esa noche. Si termina sin captura, puede repetirse en la siguiente noche. La captura lo retira permanentemente del mapa.

| Identificador | Uso |
|---|---|
| `0xDE0` | Captura única de Jirachi |
| `0xDE2` | Derrota del errante de Hoenn pendiente de regenerar |
| `0x40DB`, `0x40DC` | Dos mitades de 16 bits del día virtual del último intento de Jirachi, más uno. Cero representa una partida sin intento |
| `FLAG_TEMP_5` | Visibilidad del objeto 3 de la isla. Se reconstruye al cargar el mapa |

Las banderas ocupan posiciones libres de la ventana persistente del mapa mundial y quedan fuera de los límites diario y temporal. Las dos variables estaban declaradas sin uso en el banco común de SaveBlock1. Las declaraciones numéricas de FRLG carecen de lectores y escritores. El objeto fijo se incorpora a la plantilla al abrir una partida anterior guardada en la isla. Se conserva v16/AMND, el esquema de slots, los checksums y los offsets. La revisión añade 0 B al guardado. Una ROM anterior al encuentro conserva los datos en sus ubicaciones reservadas y omite la aparición de Jirachi.

## Reproducción

Desde `game/` y con el compilador ARM activo:

```sh
make modern -j8
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
python3 test/overworld/AuditPokedex.py --out .cache/phase9-2/census-final --require-complete
python3 test/overworld/VerifyPrivateIsland.py
python3 test/overworld/AuditLegends.py --check
python3 test/overworld/ValidateDeadEvoItems.py
python3 test/overworld/ValidateEvoRoutes.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
```

El mapa de Isla Privada conserva sus 7.360 casillas. La prueba estática verifica la aproximación al encuentro y que ocupar su casilla mantiene conectado todo el recorrido terrestre.

## Resultado del censo

| Indicador | 9.1 | 9.2 |
|---|---:|---:|
| Entradas nacionales habilitadas | 430 | 430 |
| Entradas nacionales obtenibles en solitario | 404 | 430 |
| Entradas obligatorias obtenibles en solitario | 401 de 426 | 426 de 426 |
| Singulares opcionales obtenibles | 3 de 4 | 4 de 4 |
| Identificadores obtenibles, incluidas formas | 412 | 447 |
| Identificadores con encuentro salvaje | 249 | 258 |
| Pares de especie y mapa exclusivos de DexNav | 183 | 187 |
| Megaevoluciones con vía acreditada | 40 de 54 | 41 de 54 |

Las 430 entradas corresponden a 591 identificadores habilitados, de 593 implementados con datos poblados. El cierre transitivo de las fuentes y evoluciones no deja dependencias circulares ni carencias nacionales. Los cuatro singulares opcionales son Mew, Celebi, Jirachi y Deoxys. La Pokédex regional de Hoenn conserva sus 214 entradas y el acceso internacional sigue exigiendo 107 capturas, la Liga de Hoenn y la autorización de Abedul. Hay 105 identificadores ordinarios de Hoenn obtenibles directamente antes del desbloqueo. Los restantes necesarios para el corte se obtienen mediante las vías adicionales detalladas en el censo, entre ellas la evolución.

El inventario generado separa las formas del plantel necesario. Acredita nueve de las 46 formas regionales habilitadas, incluida la cría de Zigzagoon de Galar. Las 37 formas regionales restantes y 13 megaevoluciones sin ruta acreditada quedan fuera del cierre de las entradas nacionales. El apartado `form_routes_for_review` del resumen recoge también las transformaciones temporales cuya vía no se acreditó en este alcance.

## Validación sobre la ROM final

| Caso en mGBA | Comprobaciones | Cobertura |
|---|---:|---|
| Jirachi en Isla Privada | 23/23 | Condiciones de las tres Ligas, propiedad, noche, chalet opcional, huida, derrota, captura, reintento, Continuar y retorno tras cargar mapas de Johto y Kanto |
| Jirachi tras invalidar el slot reciente | 3/3 | Continuar restaura la noche consumida, conserva Jirachi sin capturar y permite encontrarlo la siguiente noche |
| Compras en los comercios originales | 30/30 | Stock, compra efectiva y precio en las tres tiendas |
| Evoluciones por objeto | 76/76 | Las 15 rutas desde la bolsa, sexo cuando procede y Ursaluna nocturno con rechazo diurno |
| Evoluciones por nivel | 40/40 | Ocho rutas, incluidas Garra Afilada de Hisui e incrementar nivel con Mil Púas |
| Sirfetch’d | 4/4 | Combate real con un equipo instrumental, tres críticos y evolución en su ranura |
| Encuentro regional de campo | 4/4 | Búsqueda DexNav, captura real de Wooper de Paldea y registro visto y capturado |
| Pokédex | 3/3 y 14/14 | Marca de Meditite exclusivo de DexNav, hábitats convencionales y distinción entre visto y capturado |
| Deoxys, Roca Ombligo y control de Moltres | 65/65 | Puzzle, huida y reintento, restauración del encuentro y protección de la captura entre regiones |
| Mew en Isla Suprema | 8/8 | Escena original, interacción en la hierba, huida por movimiento, reintento y desaparición permanente tras la captura |
| Latios de Isla del Sur | 9/9 | Secuencia original de la señal, huida por movimiento, reintento, captura y visita sin duplicado |
| GS Ball y Hall de la Fama de Johto | 6/6 y 10/10 | Santuario, captura única de Celebi y reinicio que conserva las capturas |
| Errante de Hoenn | 6/6 | KO en combate y restauración bajo el reinicio real del Hall de la Fama |
| Acceso internacional y ferri original | 33/33 y 16/16 | Corte 107/214, permiso, travesías y presentación original de destinos y tickets |
| Banco y chalet | 14/14 y 35/35 | PC físico, banco, almacenamiento, cama y persistencia del chalet |

La preparación instrumental configuró el equipo, las condiciones argumentales, el reloj y los puntos de partida. La prueba de Jirachi visitó mapas de Johto y Kanto mediante una transición de mapa instrumental. El transporte se ejecutó por sus rutas de juego en las suites de acceso internacional y ferri. Las tablas enlazadas acreditan las nueve incorporaciones de campo. La captura de Wooper se ejecutó de principio a fin mediante DexNav y Meditite se verificó en el visor. No se repitió la captura manual de cada forma en cada hábitat.

La prueba amplia heredada `TohjoCelebi` conserva 9/11 tanto en `76003633` como en la ROM final. Sus dos pasos de seguimiento por Tohjo presentan el mismo bloqueo previo al santuario. El encuentro de Celebi, su requisito de GS Ball y su captura única se verificaron por separado en el santuario. La suite exploratoria heredada `EggOnlyIslandLegends` conserva el 26/35 de 9.1, con el tramo de Isla del Sur condicionado por el estado instrumental del combate anterior. El recorrido dirigido de Latios parte de la señal de Isla del Sur en una sesión independiente.

ABI 85/85, constantes 26/26, Arceus y sus 17 formas excluidos (18/18). La verificación del guardado de Jirachi leyó las generaciones 27 y 28, cada una con 14/14 sectores, formato AMND y checksum regional válido. Al invalidar la 28, los cuatro bloques de la 27 se recuperaron íntegros. La auditoría de encuentros deja cero incidencias sin clasificar. Las comprobaciones de Isla Privada conservan su blockdata, rutas, colisiones y elevaciones, la fachada, el chalet y el recorrido hasta la nueva casilla del encuentro.

## Recursos y hashes

| Medida | Base `76003633` | 9.2 | Cambio |
|---|---:|---:|---:|
| ROM enlazada | 23.192.400 B | 23.193.728 B | +1.328 B |
| EWRAM | 239.552 B | 239.552 B | 0 B |
| IWRAM | 28.228 B | 28.228 B | 0 B |
| SaveBlock2 | 3.924 B | 3.924 B | 0 B |
| Margen de SaveBlock2 | 44 B | 44 B | 0 B |

La ROM aumenta 976 B respecto a la compilación etiquetada en 9.1, anterior al retiro del PC remoto. El encuentro reutiliza el sprite de Jirachi y añade una plantilla de objeto. La tarea añade 0 B de guardado y utiliza dos banderas y dos variables previamente libres.

| Artefacto | SHA-256 |
|---|---|
| ROM | `4c94715c1ee766773ceb003ba7319785d7b15f4854ebbc565e0731ec619faf5f` |
| ELF | `6a67e63928f598b3804ad4a0ba8de1d1677b1dc1a0e987bfa96f5de1b02f6e8b` |
| Mapa de enlace | `d787bdc6c6357c9cd862a11268d503f657d8d69d165b63cf1b6463763111f8e7` |

Para repetir los casos mGBA, utilizar una copia local de una partida propia v16/AMND. La ejecución usó la partida de competición instrumentada de 8.2 para Jirachi, evoluciones y encuentros y la partida de viaje de 7.9 para el ferri y los servicios. `NativeRunner` copia los insumos a un directorio de prueba. Ejemplo desde `game/` con `MGBA_HEADLESS` y la cadena ARM configurados:

```sh
out=.cache/phase9-2
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out "$out/bundle-repro"
python3 test/overworld/NativeRunner.py run test/overworld/lua/PrivateIslandJirachi.lua pokemonworld.gba "$own_save" --bundle "$out/bundle-repro" --out "$out/jirachi-repro" --case-name PrivateIslandJirachi --timeout 400
python3 test/overworld/NativeRunner.py run test/overworld/lua/HeldItemTradeEvolution.lua pokemonworld.gba "$own_save" --bundle "$out/bundle-repro" --out "$out/evo-repro" --case-name HeldItemTradeEvolution --timeout 400 --env PW_EVO_SET=phase92
```

Pasar `PW_EVO_SET=regional` a la misma suite para las rutas por nivel. `LegendWorldGuards` admite `PW_LEGEND_ONLY=celebi`, `PW_LEGEND_ONLY=sirfetchd`, `PW_LEGEND_ONLY=faraway` y `PW_LEGEND_ONLY=southern`. `RoamerContinue` admite `PW_ROAM_ONLY=retry`. Usar `PW_AREA_COLLECTION=1` con `PokedexAreaAfterBattle` para el hábitat de Meditite. Las capturas, las partidas instrumentales, los logs y las compilaciones se mantienen fuera del historial de Git.
