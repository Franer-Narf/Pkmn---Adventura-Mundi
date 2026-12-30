# Adventura Mundi 2.5: Sinnoh. Encargo para Codex

Fecha: 30 de diciembre de 2026. Todas las olas están terminadas y la 2.5 está publicada en `main`. Lo que sigue se conserva como registro del trabajo. Rama de Codex: `sinnoh-2.5-codex`.

Franer ha pedido empezar la versión 2.5 y repartir el trabajo. Codex hace los bloques **CX** y Claude, los bloques **CL**, que son los más delicados. La parte 1 dice cómo trabajar y qué hacer. La parte 2 es la guía técnica completa.

## Texto para empezar

Franer puede pegar esto en Codex junto con este archivo:

> Trabaja en Pokémon Adventura Mundi, versión 2.5. Lee `AGENTS.md` y después este archivo entero. Primero actualiza tu rama: `git fetch origin` y `git merge origin/sinnoh-2.5` desde `sinnoh-2.5-codex`, sin rebase. Haz los bloques de las olas 3A y 3B, en este orden: CX-13, CX-14, CX-25, CX-26, CX-17A, CX-28, CX-27, CX-15, CX-16 y CX-17B. Si alguno ya está terminado en el apartado 6, pasa al siguiente. Antes de CX-15 une otra vez `origin/sinnoh-2.5` a tu rama. No ejecutes `import_zone.py`. Un bloque cada vez: compila, prueba, anota el resultado y súbelo a `sinnoh-2.5-codex` antes de seguir. No subas nada a `main` ni a `sinnoh-2.5`: Claude repasa tu rama y la une. No toques los archivos reservados del apartado 2. Si una tarea depende de una decisión pendiente, no la decidas: anótala y pasa a la siguiente.

---

# Parte 1. Cómo trabajar

## 1. Normas

1. Manda `AGENTS.md`. Las decisiones S-01 a S-24 de la parte 2 son posteriores y sustituyen a lo que las contradiga, también a la norma de «tres regiones».
2. Franer autoriza dos ramas para la versión 2.5, en lugar de la norma de usar solo `main`:
   - `sinnoh-2.5-codex` es la de Codex. Se crea desde `sinnoh-2.5`.
   - `sinnoh-2.5` es la de Claude. Ahí une cada bloque de Codex después de repasarlo.
   - `main` no se toca hasta que la 2.5 esté terminada y Franer lo apruebe.

   Sin force push. Antes de cada bloque, `git fetch` y `git merge` de la rama `sinnoh-2.5` del remoto, para recibir lo ya repasado. Commits pequeños que empiecen por el código del bloque, por ejemplo `CX-3: compara los Pokémon salvajes con Platino`.
3. El repositorio es público. Sin datos personales, correos, enlaces privados, ROM ni partidas. En su lugar, «censurado».
4. No se cambia el número de nada que ya exista: marcas, variables, entrenadores, especies, mapas, objetos ni canciones. Lo nuevo va al final de cada lista.
5. Los repositorios de referencia solo se leen. Se citan el autor y el commit de todo lo que se traiga.
6. No se publica ninguna versión. La 2.5 sale entera y con el visto bueno de Franer.
7. Un dato que no se haya comprobado se escribe como «sin comprobar».

## 2. Archivos reservados a Claude

Codex no los modifica. Si un bloque lo necesita, lo anota en `SINNOH.md`, en «Peticiones a Claude».

- **Guardado:** `include/global.h`, `src/load_save.c`, `src/save.c`, `include/constants/global.h`.
- **Marcas y variables:** `src/event_data.c`, `include/constants/flags.h`, `vars.h`, `region_flags.h` y `region_vars.h`.
- **Regiones y viajes:** `include/regions.h`, `src/region_switch.c`, `src/regional_travel.c`, `src/regional_centers.c`.
- **Combates:** `src/battle_setup.c`, `src/battle_tower.c`, `include/constants/battle_partner.h`.
- **Pokéathlon:** `src/pokeathlon.c` y sus guiones.
- **Programa de Sinnoh:** `tools/sinnoh/`, `include/constants/sinnoh_ids.h` y `sinnoh_pending.h`, y los bloques marcados con `tools/sinnoh` en otros archivos, también el de `src/data/trainers.party`. Los escribe el programa.

**Otros trabajos en marcha para la 2.5.** Cada uno va en su rama. Codex tampoco toca estos archivos, para no chocar:

- **Ari y Franer** (regalos y equipos): `data/text/rival_variant.inc`, `src/rival_variant.c`, `src/data/trainers.party` y los guiones de los rivales de Hoenn.
- **Regio y el chalet:** los mapas `PrivateIsland_*`, los tilesets `private_*`, `src/private_island.c` y `LilycoveCity_Harbor`.
- **Romance y ayudantes:** los guiones y textos `Companion*` y `src/companions.c`.
- **Pantalla de combate y Pokéathlon:** `src/battle_interface.c`, `graphics/battle_interface/` y el exterior del Pokéathlon.

En `localization/es/*.tsv` solo se añaden las filas propias de cada bloque.

**Durante las olas 2 y 3A los mapas de Sinnoh son de Codex:** sus `map.json`, `scripts.inc`, `map.bin` y `border.bin`. Claude no los toca hasta que la ola esté unida. En `data/maps/map_groups.json` y `data/layouts/layouts.json` Codex solo añade lo que pide CX-28, al final de su lista. No se quita ningún mapa.

Mientras tanto, Claude hace CL-5 y CL-6: los archivos de regiones y viajes de arriba, la Torre Batalla y los barcos. Los dos están terminados. En la ola 3B siguen reservados los mismos archivos.

## 3. Reparto

### Claude

| Bloque | Qué hace | Depende de |
| --- | --- | --- |
| CL-0 | Guion. Franer entregó el suyo el 29 de diciembre de 2026 y Claude lo ha desarrollado escena por escena. Franer aprobó el desarrollo ese mismo día, con sus correcciones | Hecho |
| CL-1 | Hecho. Bancos propios de marcas, variables y entrenadores (5.3) | Nada |
| CL-2 | Hecho. `SinnohSave` y paso del guardado de la versión 16 a la 17 (5.4) | CL-1 |
| CL-3 | Hecho. Programa que trae una zona de la base y cambia sus identificadores por los propios, con una prueba que detecta los compartidos con Hoenn ([cómo se usa](sinnoh/importador.md)) | CL-1 |
| CL-4 | Hecho. Las siete zonas de Sinnoh, 367 mapas, con sus árboles de bayas, los obstáculos que se quitan y los textos en los dos idiomas. Se recorren en el emulador con `SinnohWalk.lua`. Faltan los Pokémon salvajes, que llegan con CX-11 | CL-2 y CL-3 |
| CL-5 | Hecho. Cuarta región en el código: viajes, 18 centros, medallas, tarjeta de entrenador, Tránsito Mundial y PokéNav (5.5). El mapa de la región y Vuelo son de CX-15, la copa es de CX-16 y el Diario llega con CL-7 | CL-4 |
| CL-6 | Hecho, con diálogos provisionales hasta que llegue el guion. Entrada: Torre Batalla, Israel, barcos y misión de la isla de 30 especies (6.3) | CL-5 |
| CL-7 | Hecho. Escenas que mueven la historia, sin perder lo que abre cada una (3.2 y 3.4), y las frases del jefe (3.5). Hechos el primer acto, de la Torre Batalla a la salida de Ciudad Jubileo, el segundo, de la Ruta 203 a Ciudad Canal, el tercero, de la biblioteca a la sede de Ciudad Rocavelo, y el cuarto, de la Liga a la Montaña Dura. El Diario de Historia ya incluye Sinnoh | Guion aprobado y mapas |
| CL-8 | Hecho. Batallas por las instalaciones (4), llamadas de Aqua y Magma, ayuda del cónyuge (3.6) y revancha semanal con Israel en Puerto Gresca | CL-7 |
| CL-9 | Hecho. Pokéathlon de la Zona de Combate, con Rompelosas y Descenso Nevado (7.9) | Franer eligió las pruebas el 29 de diciembre de 2026 |
| CL-10 | Campaña hecha: `SinnohCampaign.lua` juega la historia entera de una vez, de la invitación a la Montaña Dura. Queda la revisión final | Todo lo anterior |
| CL-11 | Pedido por Franer el 28 de diciembre de 2026. Revisión de los sprites de todo el juego con la 2.5 completa, antes de publicarla: personajes, Pokémon, árboles de bayas, objetos y menús, en las cuatro regiones y en Regio. **Diseños de personajes (Franer, 29 de diciembre de 2026):** rehechos con estilo Pokémon, Juan y Celia incluidos, aprobados por él y unidos en `cd8949a6`. **Rótulos del PokéNav:** los del mapa de Sinnoh faltaban en español («Mapa de Sinnoh», «Vista completa» y «Vista parcial») y ya están; los de las otras regiones ya lo estaban. **Edificios (Franer, 29 de diciembre de 2026):** cambiar todo el rosa de los edificios por colores más naturales, en todo el juego: Hoenn, Kanto, Johto y Sinnoh. Vio las muestras y eligió la mezcla: los rosas en teja y los morados en pizarra. Aplicado en las paletas de 16 juegos de casillas, 35 mapas, también en sus copias de noche. Cerezos y flores no cambian. Se compara con la v2.4, porque el fallo de las bayas venía de una paleta elegida por posición (`6584d05d`). **Repasado el 29 de diciembre de 2026:** 45 árboles de bayas, 752 iconos de objetos, 519 Pokémon (frente, espalda, variocolor, icono y mapa), 148 puertas animadas, las animaciones de los juegos de casillas de Sinnoh y las descripciones de objetos, movimientos y habilidades. Un fallo: la animación de Hoenn cambiaba las flores rojas de Sinnoh por las suyas en 21 mapas; ahora tienen la suya. **Retratos de combate (Franer, 29 de diciembre de 2026):** el Alto Mando, los ocho líderes, Cintia, Israel, Maya, León, Bulgur, Quinoa, Malta, Sémola y Maiza llevan los suyos, de Pokémon Platino, reducidos a 64 × 64. Antes peleaban con dibujos prestados. Franer aprobó los 21. **Miniaturas y combates (Franer, 30 de diciembre de 2026):** cotejados todos los entrenadores de Sinnoh. 25 clases más llevan su figura de Platino y se han corregido las miniaturas que no casaban. **Parpadeo en Puerto Gresca (Franer, 30 de diciembre de 2026):** corregido. Los barcos agotaban las plazas de dibujo y dejaban fuera a los personajes | Todo lo anterior, también lo de Codex |

### Codex, ola 1. Se puede empezar ya

| Bloque | Qué hace | Termina cuando |
| --- | --- | --- |
| CX-1 | Este archivo ya está en `docs/personal-edition/SINNOH.md`, y esa copia es la que se actualiza. Cambia la norma de tres regiones en `AGENTS.md` y en `game/AGENTS.md`, que son iguales, y añade ahí las dos ramas de la 2.5. Anota S-01 a S-22 en `docs/personal-edition/DECISIONS.md` y la versión 2.5 en `ROADMAP.md`, sin tocar los documentos aprobados de `v3.3/` | Los dos `AGENTS.md` siguen iguales y O-12 consta como sustituida para la 2.5 |
| CX-2 | Amplía `game/tools/verify_arceus_exclusion.py` a Dialga, Palkia, Giratina, Azelf, Uxie y Mesprit | Pasa en las dos ROM actuales y falla si se activa a propósito cualquiera de las siete familias |
| CX-3 | Compara las tablas principales de Pokémon salvajes de la base con las de Platino, zona a zona (7.1). El resultado va a `docs/personal-edition/sinnoh/encuentros.tsv` | Están los 130 mapas, cada diferencia tiene una propuesta y no hay especies posteriores a la cuarta generación. No se cambia `wild_encounters.json` |
| CX-4 | Prepara la lista de la Pokédex de Sinnoh a partir de la de Platino, sin los excluidos (7.2). Va a `docs/personal-edition/sinnoh/pokedex.tsv` | Cada entrada existe en el juego y sigue el orden de Platino. Se indica cuáles son legendarios opcionales |
| CX-5 | Propone qué especie ocupa cada hueco que dejarán las 27 especies prestadas en Hoenn, Kanto y Johto (7.1). Va a `docs/personal-edition/sinnoh/huecos.tsv` | Cada hueco tiene una especie propia de su ruta. No se aplica todavía |
| CX-6 | Hace la rotación de Regio y los encuentros al bucear (7.3) | Pasan las pruebas de la isla y los casos de abajo |
| CX-7 | Añade a `game/tools/localization/glossary.tsv` los nombres oficiales en español de las ciudades, rutas, personajes y objetos de Sinnoh | Cada nombre lleva su fuente y no se repite ninguno |
| CX-8 | Hace el inventario de autores de la música, los gráficos y el código de la base. Redacta los mensajes para pedir permiso a LiderMorti y a los autores del minijuego de minas | Los mensajes quedan como borrador. Los envía Franer, no Codex |

**Detalles de CX-6**

- De la pradera se quitan ya los nueve iniciales de Kanto, Johto y Hoenn, porque salen en sus regiones.
- Turtwig, Chimchar y Piplup se quedan en la pradera hasta CX-13. Sin ellos la Pokédex no se puede completar mientras no haya lagos.
- Las familias son Beldum, Bagon, Gible, Vibrava y Altaria, con sus evoluciones de la tabla actual. De lunes a sábado hay dos en la pradera y tres en las cavernas. El domingo están las cinco en las cavernas.
- La pareja se calcula contando los días del juego que no son domingo. Cada uno de esos días entra una familia y sale otra. No se guarda nada nuevo.
- Casos que probar: los siete días de la semana, el paso del sábado al lunes, que cada familia salga en algún momento en la pradera y un solo Pokémon a la vista, también bajo el agua.

### Codex, ola 1B. Se puede empezar ya

Preparan la ola 2 sin tocar mapas ni guiones del juego. Los resultados de CX-20 a CX-23 son tablas en `docs/personal-edition/sinnoh/`, y el programa de CL-3 las leerá al traer cada zona. Por eso las claves son siempre los nombres de la base, sin traducir ni cambiar.

| Bloque | Qué hace | Termina cuando |
| --- | --- | --- |
| CX-18 | La ROM en inglés ya pasa `AdventuraExperience.lua`, 20 de 20. Falta la ROM en español. Además, repite la tabla de niveles al ganar cada Liga de `EXPERIENCIA.md`, con y sin amuleto | `AdventuraExperience.lua` pasa en las dos ROM y la tabla está recalculada con las fórmulas del juego. No se cambia ningún porcentaje |
| CX-19 | Crea en el código la Pokédex de Sinnoh a partir de `pokedex.tsv`: orden, conversión con la nacional y recuento de vistos y atrapados. No se enseña al jugador hasta CL-5 | Una prueba en C recorre las 204 entradas en los dos sentidos y comprueba que Manaphy no cuenta como obligatoria. La Pokédex de las otras regiones no cambia |
| CX-20 | Ficha de cada una de las 14 casetas que se quitan (6.2). Va a `casetas.tsv` | Cada ficha tiene los dos mapas, las casillas que se abren, si coinciden desnivel y gráficos, quién hay dentro, qué pide para pasar y dónde se recoloca cada persona |
| CX-21 | Lista de los 526 entrenadores de la base. Va a `entrenadores.tsv` | Cada fila tiene el nombre interno, el mapa, la clase, el dibujo, la música y el equipo, y propone la clase del Team Rocket para los del Equipo Galaxia. Se señalan las especies posteriores a la cuarta generación o excluidas, con sustituto, y los dibujos que faltan |
| CX-22 | Lista de lo que se entrega en la base: objetos del suelo y ocultos, regalos, tiendas, bayas y Pokémon regalados o cambiados. Va a `objetos.tsv` | Cada fila dice si el objeto existe en el juego y propone un sustituto para tablas, orbes, megapiedras y todo lo posterior a la cuarta generación o ligado a los siete excluidos. Incluye una propuesta de obtención para Riolu, Spiritomb, Cranidos y Shieldon |
| CX-23 | Prepara los textos de Sinnoh en los dos idiomas, una zona por commit. Van a `textos/<zona>.tsv` | Cada zona cumple las normas de abajo |

**Detalles de CX-19**

- Cambia `include/constants/pokedex.h`, `src/pokedex.c`, las conversiones de `src/pokemon.c` y los archivos de datos de la Pokédex. No hacen falta marcas ni espacio en la partida, porque vistos y atrapados son los de la nacional.
- Si algo pide un archivo reservado, se anota en «Peticiones a Claude».

**Detalles de CX-21 y CX-22**

- Son inventarios con propuestas. No se añade ningún entrenador, dibujo ni objeto al juego.
- Cada dibujo que falte lleva la autoría que ya consta en `autoria_graficos.tsv`, o «sin comprobar».

**Detalles de CX-23**

- Orden de las zonas: de Pueblo Hojaverde a Ciudad Jubileo, oeste, centro, este, norte, Liga y Zona de Batalla. La primera es la que antes hace falta, porque la usa CL-4.
- Columnas: `mapa`, `etiqueta`, `ingles_base`, `ingles`, `espanol`, `estado` y `nota`. En `estado`, `listo`, `guion` o `quitar`.
- `guion` es para las escenas del Equipo Galaxia, los lagos, Cintia, Helio, Israel, Serbal, León y Maya y todo lo que lea o cambie `VAR_SINNOH_STORY`. No se traducen: su guion lo escribe Claude y lo aprueba Franer.
- `quitar` es para mitos, la creación, los siete excluidos y la bomba. Si la persona o el libro sigue haciendo falta, se propone otro texto en `ingles` y `espanol` y se deja `listo`.
- Se conservan los códigos de control, los saltos y las variables. Valen las normas de `tools/localization/check.py`, el glosario y el tono de los textos en castellano que ya tiene el juego. El ancho se mide con las funciones de `widths.py`.

### Codex, ola 2. Se puede empezar ya

Los mapas ya están traídos y compilan. Esta ola los repasa y los llena. Se trabaja sobre los archivos de cada mapa, y no se vuelve a pasar el importador, porque no hace falta.

| Bloque | Qué hace | Termina cuando |
| --- | --- | --- |
| CX-9 | Repasa las cinco zonas nuevas, una por commit: centro, este, norte, Liga y Zona de Batalla. Corrige lo que la base tiene mal colocado y explica cada sitio al que no se llega andando | `ValidateReachability.py` pasa, y cada «SALTO» y cada «SIN SALIDA» de `recorrido.py` tiene su fila en `repaso.tsv` |
| CX-10 | Quita las 14 casetas con las fichas de CX-20 y recoloca a la gente que había dentro (6.2) | Se cruza cada paso en los dos sentidos y se conserva lo que pedía cada uno |
| CX-11 | Pone en `wild_encounters.json` las tablas de Pokémon salvajes aprobadas de CX-3 | Los 130 mapas tienen tabla, no hay nada posterior a la cuarta generación ni excluido, y las tablas de las otras regiones no cambian |
| CX-24 | Trae las funciones pequeñas de la base que los guiones marcan con `@ PENDIENTE special` | No queda ninguna sin hacer o explicada |
| CX-12 | Lee en el juego los textos ya puestos y corrige lo que no suene bien o no case con quien habla | Todas las líneas en estado `listo` están leídas en su mapa |

**Detalles de CX-9**

- Se empieza por `python3 test/overworld/ValidateReachability.py`. Señala 44 sitios de Sinnoh: 15 a los que no se llega de ninguna forma y 29 a los que solo se llega volando. En la base también están así. Son objetos, objetos ocultos y entrenadores metidos en una pared o rodeados de casillas de otra altura.
- Cada uno se arregla con el cambio más pequeño: mover el objeto a la casilla libre más cercana o corregir la altura de la casilla que corta el paso. Un caso ya resuelto sirve de ejemplo: a la entrada del Monte Corona, en la Ruta 207, el suelo pasaba de altura 3 a 4 sin escalera. La altura 0 une las dos.
- En `map.bin` cada casilla son dos bytes: diez bits de dibujo, dos de choque y cuatro de altura. No se cambia el dibujo sin mirarlo antes en el emulador.
- Después, `python3 tools/sinnoh/recorrido.py`. Tarda unos cuatro minutos y da tres listas:
  - `SALTO a X`: hasta ahí no se llega andando desde lo anterior. Hay que decir por qué: Surf, Cascada, bici, barco, una escena o un error de la base. Si es un error, se arregla.
  - `SIN CAMINO X`: al mapa no se entra ni saltando. Son seis, casi todos de agua.
  - `SIN SALIDA X`: se entra y no se puede volver andando. Casi todo es la Zona de Batalla, porque su barco llega con CL-6, y la Liga. Comprobar que no haya nada más.
- El resultado va a `docs/personal-edition/sinnoh/repaso.tsv`, con las columnas `zona`, `mapa`, `aviso`, `motivo`, `arreglo` y `nota`.
- A las Ruinas Iceberg y a las Ruinas Pico Roca no se puede entrar desde ningún sitio de la base, y de las primeras se sale al Monte Corona. Se propone dónde ponerla según Platino, sin hacerla. En el mismo apunte, qué pasa con los Regis que ya salen en Hoenn.
- Los guiones que nombran a alguien que ya no está (`@ PENDIENTE CL-7`) no se tocan.
- En Pueblo Aromaflor y Lago Veraz, el último personaje de `map.json` es el de los encuentros de romance. No se quita ni se mueve.

**Detalles de CX-10**

- La carpeta de la caseta y su sitio en `map_groups.json` se quedan. Solo se le quitan las puertas. Claude la retira al unir, porque eso cambia los números de los mapas.
- El paso entre los dos mapas ya tiene que ser continuo: suelo de altura 3, sin puertas ni choque.
- El Camino de Bicis sigue pidiendo la bici hacia el sur.

**Detalles de CX-11**

- La clave de cada tabla lleva el nombre del mapa de Sinnoh. Los niveles se ajustan con `src/wild_scaling.c`, como en las otras regiones.
- Las tablas que dependen de la hora, del enjambre o del Jardín Trofeo se dejan preparadas para CX-24.
- Turtwig, Chimchar, Piplup y los legendarios no entran. Son de CX-13 y CX-14.
- La música sigue siendo la del juego. La de la base espera permiso.

**Detalles de CX-24**

- `importado.json`, en `specials`, dice qué mapa pide cada función. Son 18: enjambre diario, Jardín Trofeo, prismáticos y puerta del Gran Pantano, periódico de Pueblo Sosiego, Plaza Amistad, túnel de los Unown, cintas, masajes y villa de la Zona de Recreo, restaurante, zona de entrenadores y Mansión Pokémon.
- Van juntas en un archivo nuevo, `src/sinnoh_specials.c`, con el autor y el commit de la base en la cabecera, y se registran al final de `data/specials.inc`. Al añadir cada una se quita el `@ PENDIENTE` de su guion.
- `SinnohAddRoamer`, de Cresselia, no entra. Es de CX-14.
- No se guarda nada nuevo. Si una función necesita recordar algo, usa la marca o la variable de Sinnoh que ya le dio número `sinnoh_ids.h`. Si no la tiene, se anota en «Peticiones a Claude».

**Detalles de CX-12**

- El programa ya ha puesto los textos `listo` en inglés y en español. Los 180 `quitar` se ven como «…», para que no aparezca en el juego nada de los mitos. Los `guion` siguen en inglés hasta CL-7. Ninguno de los dos se toca.
- Las correcciones se hacen en `scripts.inc` y en `localization/es/sinnoh.tsv`, y también en `textos/<zona>.tsv`.

### Codex, ola 3A. Se puede empezar ya

No depende de CL-5. Son bloques sueltos: si uno se para por una duda, se anota y se sigue con el siguiente.

| Bloque | Qué hace | Termina cuando |
| --- | --- | --- |
| CX-13 | En un mismo commit: pone los iniciales en los lagos, los quita de la isla y aplica los huecos de CX-5 (7.1 y 7.3) | `AuditPokedex.py`, contando Sinnoh, sigue completando la Pokédex. `VerifyPrivateIsland.py` y `AuditGenerationCap.py` pasan |
| CX-14 | Pone los legendarios opcionales (7.4) | Los seis encuentros funcionan una sola vez en mGBA, y la exclusión de los siete sigue pasando en las dos ROM |
| CX-25 | Comprueba en el juego todo lo que se entrega: objetos, tiendas, bayas, regalos, intercambios y fósiles | Las 1.537 filas de `objetos.tsv` tienen su resultado y no queda nada posterior a la cuarta generación ni ligado a los excluidos |
| CX-26 | Combate en mGBA contra todos los entrenadores de Sinnoh | Todos empiezan y terminan sin fallos, con dibujo, clase, nombre y equipo correctos |
| CX-17A | Amplía las pruebas del apartado 9 que ya se pueden hacer | Cada una falla si se rompe a propósito lo que vigila |
| CX-28 | **Hecho por Claude con CL-7, Codex no lo toma.** Da mapa propio al laboratorio de Pueblo Arena | Se entra y se sale por su puerta, y no comparte nada con el laboratorio de Hoenn |
| CX-27 | Primera pasada de la revisión de dibujos que pidió Franer (CL-11), solo en Sinnoh | Hay una lista de fallos con captura, y los que son solo de datos están corregidos |

**Detalles de CX-13**

- Turtwig sale en el Lago Veraz, Chimchar en el Valor y Piplup en el Agudeza, al 10 %. Es la propuesta en vigor. Franer puede cambiarla, así que el reparto queda en un solo sitio fácil de editar.
- El Lago Agudeza no tenía tabla de hierba. Si CX-11 ya la puso, se usa esa.
- La Orilla Agudeza tiene hierba y no figura en las fichas. Lleva la misma tabla que la Ruta 217, sin inicial.
- Los huecos de Hoenn, Kanto y Johto se llenan con `huecos.tsv`. Los Pokémon que el jugador ya tenga no cambian.
- En la isla se quitan solo Turtwig, Chimchar y Piplup de la pradera. Su sitio lo ocupa la rotación. Surf y pesca, igual.
- Quedan aceptadas las decisiones de CX-11 y CX-24: las tablas de los mapas que no existen se omiten, y el enjambre y el Jardín Trofeo se calculan con el día.

**Detalles de CX-14**

- Se activan en `include/config/species_enabled.h` solo las familias de Regigigas, Heatran, Cresselia, Darkrai, Shaymin y Manaphy, que incluye a Phione. Los siete excluidos siguen apagados.
- Regigigas, Heatran y Darkrai recuperan la escena que está comentada con `@ PENDIENTE CX-14`. Todos se encuentran tras la Liga de Sinnoh, con `FLAG_SINNOH_CHAMPION`.
- Cresselia no vaga por la región, porque eso pide sitio en la partida. Se combate en el bosque de Isla Plenilunio, como Darkrai en el suyo. `SinnohAddRoamer` no se trae y su marcador se quita.
- Shaymin espera en la Ruta 224 sin Oak, sin losa y sin mitos. Un texto corto habla de las flores. Se usan `FLAG_SINNOH_HIDE_SHAYMIN` y `FLAG_SINNOH_DONE_SHAYMIN`.
- Manaphy está en el mar de la Ruta 223, a la vista y a nivel 50. Phione se consigue criando a Manaphy, como en los juegos originales. Sus marcas ya existen: `FLAG_SINNOH_HIDE_MANAPHY` y `FLAG_SINNOH_DONE_MANAPHY`.
- Si el jugador huye o lo debilita, el Pokémon vuelve al entrar otra vez en el mapa, hasta capturarlo. Es la regla de los legendarios de las otras regiones. Si allí es distinta, vale la de allí.
- Son opcionales: no cuentan para completar la Pokédex. No se toca `src/roamer.c`.

**Detalles de CX-25**

- Se compara cada fila con lo que hay ahora en los mapas, no con la base. Donde falte aplicar la propuesta, se aplica.
- Riolu, Spiritomb, Cranidos y Shieldon se prueban de principio a fin con la vía propuesta.
- El Pokéradar se comprueba en la Ruta 202 y nadie lo entrega. No se añade: se anota.
- Los objetos clave usan `sn_givekey`, `sn_checkkey` y `sn_takekey`. No se cambian a `giveitem`.

**Detalles de CX-26**

- Son los entrenadores que ya tienen número en `sinnoh_ids.h`. Los que no lo tienen eran de escenas quitadas.
- La prueba empieza cada combate por guion, guarda una captura y lee de la memoria el nombre, la clase, el dibujo y el equipo. Se hace entera en inglés y, en español, los nombres y las clases.
- Ningún equipo lleva especies apagadas, excluidas o posteriores a la cuarta generación. Se prueba con el jugador a niveles 10, 50 y 100 para ver que `trainer_scaling.c` no da equipos absurdos.
- Lo que haya que cambiar en `src/data/trainers.party` se pide en «Peticiones a Claude», porque ese bloque lo escribe el programa.
- El resultado va a `docs/personal-edition/sinnoh/combates.tsv`.

**Detalles de CX-17A**

- `AuditPokedex.py` y `AuditLegends.py` tienen en cuenta Sinnoh y los opcionales. Una prueba nueva compara `wild_encounters.json` con `encuentros.tsv`.
- Una prueba nueva recorre en mGBA lo que el paseo a pie no puede: las rutas de agua 220, 223, 226 y 230, el Camino de Bicis y las cuevas con Cascada.
- Otra prueba guarda, apaga y carga después de cortar un árbol, romper una roca, coger una baya y vencer a un entrenador de Sinnoh. Comprueba que se conserva y que nada de Hoenn cambia.
- Lo que dependa del mapa de la región, de los centros o de la campaña completa espera a CL-5.

**Detalles de CX-28**

- La base usa para Pueblo Arena el laboratorio de Abedul. Se hace un mapa y un diseño nuevos, `SandgemTown_Lab`, con tilesets que ya estén en el juego. Van al final de su grupo y de la lista de diseños.
- La puerta de Pueblo Arena se conecta con él. Dentro hay una mesa con sitio para tres Poké Balls, una máquina, estanterías y dos ayudantes con una frase cada uno. No se ponen todavía Serbal ni la elección del inicial: eso es de CL-7.

**Detalles de CX-27**

- Se comparan con la base los dibujos de personajes, árboles de bayas, objetos y puertas de los mapas de Sinnoh. Como control, una muestra de Hoenn, Kanto y Johto se compara con la v2.4.
- Se busca lo que ya ha fallado alguna vez: paletas elegidas por posición, colores cambiados al haber muchos personajes en pantalla, casillas en negro y personajes tapados por el suelo.
- Capturas de día y de noche. Las capturas no se suben al repositorio. La lista va a `docs/personal-edition/sinnoh/dibujos.tsv`.
- Los fallos del código se anotan en «Peticiones a Claude». La revisión final de todo el juego sigue siendo CL-11.

### Codex, ola 3B. Al terminar la 3A

CL-5 ya está hecho, así que se puede empezar en cuanto se cierre la 3A. Antes de CX-15, unir otra vez `origin/sinnoh-2.5` a `sinnoh-2.5-codex`.

| Bloque | Qué hace | Termina cuando |
| --- | --- | --- |
| CX-15 | Mapa de la región, destinos de Vuelo y revanchas | El mapa se abre desde el PokéNav y los carteles en las dos ROM, Vuelo aterriza en cada ciudad visitada y `ValidateRegionMap.py` incluye Sinnoh |
| CX-16 | Copa de Sinnoh | Se juega entera en mGBA, el premio se cobra una vez y las otras copas no cambian |
| CX-17B | El resto de las pruebas del apartado 9 y los documentos vivos | Cada fila del apartado 9 dice si existe, y lo que falta tiene motivo |

**Detalles de CX-15**

- La base trae el dibujo y la tabla del mapa: `graphics/pokenav/region_map/map.*` y `src/data/region_map/region_map_layout.h`. Se añaden con nombre propio, `map_sinnoh.*` y `region_map_layout_sinnoh.h`. Los de Hoenn no se pisan.
- En `src/region_map.c` hace falta un tipo `REGION_MAP_SINNOH`, su dibujo, `GetRegionMapType` y la búsqueda de secciones. La Zona de Batalla entra en el mismo mapa.
- Las casillas de cada lugar van en `region_map_sections.json`. Ahora todas las de Sinnoh miden cero. Los títulos usan los nombres que ya están puestos.
- **Diario:** `RegionMap_SetDestination` ya admite las secciones de Sinnoh. En cuanto exista `region_map_layout_sinnoh.h`, con la tabla `sRegionMapSections_Sinnoh`, `test/overworld/story-progress/run.py` exige que cada destino del Diario esté una vez en el mapa. En `src/story_destination_map.c` falta el título de `REGION_MAP_SINNOH`.
- **Vuelo:** las marcas de visitado ya están hechas. `src/sinnoh_fly.c` tiene los 18 destinos con su sección, su marca y la casilla donde se aterriza, y marca cada uno al llegar al aire libre. En `src/region_map.c` se usan `SinnohFly_IsDestination`, `SinnohFly_IsVisited` y `SinnohFly_GetHealLocation`, sin tabla propia. En la Liga se aterriza en la entrada sur, ante el primer Centro Pokémon. «Toggle Fly Flags», en el menú de depuración, las pone todas. `test/sinnoh_fly.c` y `SinnohFly.lua` lo vigilan. Solo se vuela dentro de la región donde está el jugador, como en las otras tres, y hace falta la medalla que ya pide `src/field_move.c`.
- **Revanchas:** se siguen las reglas de `src/vs_seeker.c` para Kanto, con las medallas de Sinnoh. Si una revancha necesita guardar algo nuevo, se anota y no se inventa sitio.

**Detalles de CX-16**

- Se parte de la copa de Kanto en `src/competition.c` y `src/competition_desk.c`. Para inscribirse hay que ser Campeón de Sinnoh. Los participantes, solo de la primera a la cuarta generación y sin los siete excluidos.
- `COMPETITION_SINNOH` va al final de la lista, después de `COMPETITION_WORLD`, porque el número se guarda en la partida. Hay que revisar cada sitio que use la copa mundial como si fuera la última.
- `struct CompetitionSave` no crece ni cambia. Las dos máscaras son de ocho bits y tienen sitio.
- La Copa Mundial sigue pidiendo las mismas tres Ligas. Si conviene pedir la cuarta, se anota para Franer.
- La mesa de inscripción se pone donde estén las otras. Los textos nuevos van en los dos idiomas, sin historia: solo reglas, premio y resultado.

**Detalles de CX-17B**

- Entran el mapa de la región, los centros, los viajes, el paso del guardado y todo lo que en CX-17A quedó esperando a CL-5.
- La campaña completa y el Pokéathlon quedan fuera: esperan al guion y a Franer.

## 4. Al cerrar cada bloque

1. `make modern -j8` desde `game/`. Si cambian textos o datos del juego, también la ROM en español.
2. Las pruebas del apartado 9 que toquen lo cambiado y la exclusión de los siete Pokémon.
3. Una línea en la tabla «Estado» de `SINNOH.md`: bloque, commit, pruebas pasadas, pruebas no hechas y espacio de ROM y de memoria.
4. Unir lo último de `sinnoh-2.5` y subir a `sinnoh-2.5-codex`. En «Estado», el bloque queda «por repasar». Solo Claude lo marca como «repasado». Codex puede seguir con el siguiente bloque de la ola mientras tanto. Si hay conflicto con un archivo reservado, vale la versión de Claude.

Un bloque de solo documentos no necesita compilar.

Las pruebas en C se pasan con `make check TESTS=test/archivo.c`. Si el emulador da «Permission denied», hay que ejecutar antes `chmod +x tools/mgba/mgba-rom-test`, sin subir ese cambio.

## 5. Cuándo parar y preguntar

- Lo pide una decisión pendiente del apartado 10.1.
- Haría falta cambiar un archivo reservado o el tamaño de la partida guardada.
- Falta el permiso de un autor.
- Falla una prueba de Hoenn, Kanto o Johto que antes pasaba.
- El guion de una escena no está aprobado por Franer.

## 6. Estado

| Bloque | Commit | Pruebas | Sin probar | Repaso de Claude | Notas |
| --- | --- | --- | --- | --- | --- |
| CL-1 y CL-2 | El primero de `sinnoh-2.5` que empieza por «CL-1» | Las de guardado, viajes, centros, revanchas y entrenadores | La partida real de Franer | No hace falta | Ya fallaba antes: `Extra Pokemon of a Leader grow…`, en `trainer_scaling.c`. ROM 22.927.604 B y EWRAM 239.952 B |
| CX-1 | `56bc1a0d` | Guías idénticas, adjunto cotejado antes del registro, 22 decisiones iguales, O-12 sustituida y S-19 pendiente, git diff --check | Compilación y ROM exentas por ser documentación (§4) | repasado | Sin cambios en ROM, RAM ni guardado |
| CX-2 | `0a68ae90` | make modern -j8, build_es.py --play, exclusión EN/ES, 7 activaciones en memoria, 27 registros, textos, check.py, widths.py y AuditGenerationCap EN | Sin partida manual ni recompilar familias activadas | repasado | ROM EN/ES 22.929.952/23.023.496 B, EWRAM 239.948 B, IWRAM 28.228 B. GCC 14.2.1, compresSmol local de RHH 3796c722. Sin cambio de guardado |
| CX-3 | `91d6d45f` | 130 mapas únicos con propuesta, 143 especies base, 152 en Platino, límite IV y S-02, JSON intacto | Equivalencia física de salas y pruebas en juego pendientes · solo documentación (§4) | repasado | Sin cambios en ROM, RAM ni guardado |
| CX-4 | `482c2758` | 204 entradas únicas cotejadas con pret 25e2ded8, constantes y ROM EN. 203 activas y Manaphy opcional | Activación en CX-14 · solo documentación (§4) | repasado | Sin cambios en ROM, RAM ni guardado |
| CX-5 | `b2d78f95` | 98 posiciones en 85 mapas, 27 especies contando las dos formas de Shellos juntas. Cada sustituto activo en la misma tabla y método. JSON intacto | Aplicación y completitud tras traslado en CX-13 · solo documentación (§4) | repasado | Sin cambios en ROM, RAM ni guardado |
| CX-6 | `1c7e884d` | make modern -j8 y ES --play, exclusión EN/ES, AuditGenerationCap, AuditPokedex 475/475, VerifyPrivateIsland, 7/7 pruebas C en mGBA (36 días y límite visible), Surf y pesca idénticos | Sin recorrido manual ni partida real | repasado | [Rotación](sinnoh/isla.md). ROM EN/ES 22.930.600/23.024.144 B, EWRAM 240.024 B (+76), IWRAM 28.228 B. Sin cambios de guardado |
| CX-7 | `ff50a568` | 175 entradas con fuente y sin duplicados nuevos en ambos idiomas, rutas 201–230, check.py, make modern -j8 y exclusión EN/ES | Sin diálogos ni cambios en la ROM española. Se reutilizó la de CX-6 | repasado | ROM EN/ES 22.930.600/23.024.144 B, EWRAM 240.024 B, IWRAM 28.228 B. Diferencias de topónimos en Peticiones |
| CX-8 | `e8f87d4a` | 47 pistas por metadatos, 43 conjuntos de 403 mapas, 580 gráficos, 151 archivos de código y datos. Enlaces locales y dos borradores verificados | Permisos y atribuciones individuales indicados como sin comprobar · solo documentación (§4) | repasado | Sin cambios en ROM, RAM ni guardado |
| A01, A03, A05, A10 y A12 | `7c7dc5a6` a `bcaa6714` | [Informe](AJUSTES_2_5.md). Al unir: ROM EN y ES, 61 pruebas C con las del ejecutor, textos, anchos, exclusión, guiones, eventos e isla | `AdventuraExperience.lua` con los porcentajes nuevos (CX-18) | repasado | A10 queda en el 10, 20 y 30 % que fijó Franer, sin multiplicador final. ROM EN/ES 23.053.360/23.146.800 B y EWRAM 240.032 B, con la Bici Negra |
| B01 a B04 | `f6ded074` y siguientes | [Informe](REGALOS_Y_EQUIPOS.md). ROM EN y ES, `RivalGifts.lua` 156/156 y `RivalGiftsPlayed.lua` 29/29 en las dos, pruebas C, textos, anchos y exclusión | Partida seguida de la Pokédex al museo y partida real | Trabajo de Claude | Sin cambio de guardado. `RivalVariant_AddSignatureMons()` sirve para Sinnoh |
| CX-18 | `85586319` | Compilación y exclusión EN/ES. mGBA 20/20 y 21/21 con v16 por ROM. [24 escenarios × 32 simulaciones](EXPERIENCIA.md) | Sin campañas completas ni partida personal | repasado | ROM EN/ES 23.055.880/23.149.432 B, EWRAM 240.028 B, IWRAM 28.228 B con GCC 14.2.1. Solo pruebas y documentación, sin cambio de guardado |
| CX-19 | `78d1edc8`, integrado con `536c7526` | mGBA C 3/3, 204 entradas cotejadas con TSV en ambas ROM, órdenes anteriores idénticos, exclusión EN/ES, límite IV, 475/475 y guardado 92/92 | Sin interfaz hasta CL-5. Comprobación antigua de Hoenn fallida también en la base (§7) | repasado | CX-19 +1.024 B por ROM. Tras A11/A02, EN/ES 23.057.072/23.150.640 B. EWRAM 240.028 B, IWRAM 28.228 B y guardado sin cambios |
| CX-20 | `d6cab80c` | 14 fichas, 28 conexiones recíprocas, 113 colisiones y 29 reubicaciones cotejadas con la base (§6.2) | Recorrido y guiones tras importar | repasado | Solo documentación (§4). Sin variación de ROM, RAM ni guardado |
| CX-21 | `207d6551` | 526 identificadores en 403 mapas, 1.206 Pokémon reconstruidos, 26 sustituciones verificadas en la ROM, 59 propuestas Rocket y exclusión EN/ES | Combates en Sinnoh, autoría individual de los 56 retratos ausentes y 88 enlaces de campo indirectos o sin combate | repasado | Solo documentación (§4). Sin variación de ROM, RAM ni guardado. Dos identificadores solo consultan derrotas. Revisar 517 nombres ya ocupados al importar |
| CL-3 | `4a23a879` | `check_ids.py` y su prueba negativa, `make modern`, 24 pruebas C de guardado y las del ejecutor, eventos, guiones, textos y centros. Con la zona de prueba: ROM EN y ES, 37 mapas y 858 pasos a pie y un combate en el emulador, 41 de 41 en cada idioma | Las demás zonas. En ellas hay 13 guiones que revisar a mano | No hace falta | ROM EN sin mapas 23.056.840 B y con la zona 23.282.452 B. EWRAM 240.288 B, IWRAM 28.220 B. Sin cambio de guardado. Las dos pruebas de `trainer_scaling` que fallaban ya pasan. El fallo era de las pruebas: suponían siempre un Pokémon añadido, que falta en uno de cada diez combates, y Petra no figuraba en la tabla de entrenadores de prueba |
| CX-22 | `7699013a` | 1.537 filas de 403 mapas, 348 objetos de suelo, 233 ocultos, 112 árboles, 713 posiciones de tienda por surtido, 3 intercambios, 16 tablas y 4 orbes con alternativa, ninguna megapiedra. Exclusión EN/ES previa a CL-3 y check_ids tras incorporarlo | Acceso real, funcionamiento de fichas de MT provisionales y entregas en Sinnoh | repasado | Solo documentación (§4). Sin variación de ROM, RAM ni guardado. Existencia según ficha, no disponibilidad. 72 árboles con alias de Hoenn en la base. Riolu, Spiritomb y los dos fósiles tienen propuesta sin minijuego |
| CX-23 | `e68d4818`, `96898f1b`, `04059703`, `9c18d158`, `d21b1b1a`, `e2001783`, `dbfa4a34` | 4.130 etiquetas cotejadas, 3.125 bilingües, 825 de guion y 180 para retirar. check.py y widths.py por zona, 10.412 páginas. Cierre con CL-3, compilación y exclusión EN/ES, órdenes regionales, límite IV, 475/475 y check_ids | Ventanas reales y menús tras importar. S-19 pendiente | repasado | Solo documentación. Sin coste de ROM, RAM ni guardado. Cifras y SHA-256 de cierre en §7.6 |
| A04, A13, A14 y A15 | Rama `regio-2.5` | [Informe](ISLA_PRIVADA.md#versión-25-desniveles-casa-de-siete-estancias-y-barco). Con los mapas de Sinnoh de `014bc463`: ROM EN y ES, `PrivateIslandBoat.lua` 67/67 y `PrivateIslandHome.lua` 148/148 en las dos, 17 partidas de la versión anterior, `SinnohWalk.lua` 41/41 y `validate-host.py` 45/45 | Partida real de Franer. Puerto de Sinnoh en el barco, cuando exista su mapa | Trabajo de Claude. Unida | ROM EN/ES 23.341.604/23.453.260 B, EWRAM 240.288 B, IWRAM 28.220 B. Cinco mapas y cinco diseños al final de sus listas y marca `0xDEC`. Sin cambio de guardado |
| CL-4 | De `507cba0c` en adelante | ROM EN y ES, `check_ids.py` con 367 mapas, `validate-host.py`, y `SinnohWalk.lua` con el oeste entero. El paseo por las cinco zonas nuevas está en marcha | Surf, bici, barcos y escenas. Los Pokémon salvajes, que son de CX-11 | No hace falta | ROM EN 25.064.952 B, EWRAM 241.216 B, IWRAM 28.220 B. Queda en rojo `ValidateReachability.py`, con los 44 sitios de CX-9 |
| CX-9 centro | `8b4998f6` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. Paletas, guiones, marcas, generación IV. Accesibilidad 44 → 29 avisos, 0 del centro. Recorrido 35 → 34 saltos. mGBA 10/10 y 220 pasos por la Ruta 210, casa incluida, 4/4. | Paseo completo detenido en el hielo del Templo Puntaneva B1F en el paso 2854. Quedan las otras cuatro zonas. | repasado | ROM EN/ES 25054404/25105628 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-9 este | `5d828734` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. Accesibilidad 29 → 18, 0 del este. Recorrido 34 → 31 saltos y cuatro encierros menos. mGBA 11/11 de campo y 44/44 de puertas y escaleras con llaves. | Trama y cambios de estado de los lagos. Quedan norte, Liga y Zona de Batalla. | repasado | ROM EN/ES 25054404/25105628 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-9 norte | `6bd1a04e` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. Accesibilidad 18 → 9, 0 del norte. Recorrido sin nuevos avisos. mGBA 11/11 con rodeo del árbol y 8/8 en el hielo hasta B2F. | Ruta automática sobre hielo y entrada a Ruinas Iceberg pendientes. | repasado | ROM EN/ES 25054404/25105628 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-9 Liga | `e1e1f198` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. 15 avisos explicados. Sin errores de accesibilidad en la Liga, quedan 9 en Zona de Batalla. mGBA 13/13 de campo, 12/12 de puertas y 6/6 de conexiones del sendero en ambos sentidos. | Final de Liga y vuelta del Hall (CL-5 y CL-7), enlace con Ruta 224 (CX-14). | repasado | ROM EN/ES 25054404/25105628 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-9 Zona de Batalla | `df4239b7` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. Accesibilidad 3.374 casos, 44 → 0 avisos. Recorrido 361/367, 29 saltos, 6 sin camino, 16 sin salida. Repaso cotejado con todos los avisos. Al retirar de la simulación a la vigilante tras admitir al jugador se puede volver desde los 3.997 estados del sector oriental. mGBA 19/19. | Paseo automático completo pendiente del hielo. Barco CL-6, controles CX-24 y guion de Liga pendientes. | repasado | ROM EN/ES 25054404/25105628 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-10 | `25d6e887` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. mGBA EN 31/31, los 28 sentidos, científico, bici al sur, rechazo a pie y controles de Plaza Amistad con admisión simulada. 328 retornos comprobados. Accesibilidad 3.374 sin avisos, bordes y guiones correctos. Recorrido 346/367, 28 saltos y 15 sin salida. A los seis sin camino se suman los 14 interiores vacíos y Plaza Amistad, cuyo control el recorrido considera pared. | Probar admisión con el equipo real en CX-24. Regalos y mochila llena sin comprobar en mGBA. | repasado | ROM EN/ES 25053844/25105068 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-11 | `920d2aed` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. 130 fichas cotejadas, 124 mapas, 204 tablas, 2.034 posiciones verificadas en ambas ROM y 150 especies incluidos los relevos. 370 tablas previas idénticas. AuditGenerationCap correcto. mGBA EN 10/10 en cinco mapas. | Seis mapas ausentes. Relevos y visitantes en CX-24. | repasado | ROM EN/ES 25076012/25127236 B, EWRAM 241212 B, IWRAM 28228 B. Guardado sin cambios |
| CX-24 | `a0733688` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. 17 funciones de LiderMorti00 762efac5, 55 llamadas, ningún marcador de special pendiente. El nombre 18 es SinnohAddRoamer, reservado a CX-14. mGBA EN 22/22 comprobaciones directas, 29/29 con Pikachu y 31/31 con Bidoof, 10/10 encuentros y 5/5 horarios, enjambre, jardín y pantano. AuditGenerationCap, guiones y accesibilidad sin errores. | Sin partida completa de la Mansión, el restaurante ni el Campo de Batalla. EWRAM +56 B para la tabla temporal. | repasado | ROM EN/ES 25079548/25130764 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CX-12 | `7fa74d34` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. mGBA EN y ES, 3.133 mensajes listo por idioma en 264 mapas de destino. 2.859 desde la ROM y 274 en vista previa temporal. Repetidos los 27 corregidos en ambos idiomas. Fichas y traducciones cotejadas, check.py y anchos correctos. Sin cambios en guion ni quitar. | Prueba automatizada con revisión visual de una muestra. Sin comprobar todas las conversaciones naturales ni tres plantas ausentes. | repasado | ROM EN/ES 25079468/25131532 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CL-5 y CL-6 | «CL-5 y CL-6» en `sinnoh-2.5` | ROM EN y ES, `validate-host.py`, 71 pruebas C de regiones, centros, viajes, movimientos de campo y guardado. `SinnohEntry.lua` 25 de 25 en las dos ROM. `SinnohWalk.lua` completo, con la Liga y todas las puertas, en cuatro partes (`PW_WALK_PART=1/4`) | Mapa de la región y Vuelo (CX-15), Diario (CL-7) y sitio definitivo de los diálogos | No hace falta | Se pasa por debajo de los puentes estrechos para bici de las rutas 212, 227 y 228, que en la base cortaban el paso a pie. `make check` se divide en dos partes con `TEST_PART` |
| CL-7, primer acto | «Primer acto de Sinnoh» en `sinnoh-2.5` | ROM y exclusión EN/ES, `validate-host.py`, check_ids, anchos y traducción. `SinnohEntry.lua` 27 de 27 y `SinnohStory.lua` 26 de 26 en las dos ROM, ganando y perdiendo, con León y con Maya. `SinnohWalk.lua` 393 de 393 | Los combates de la prueba se dan por acabados al empezar. Partida completa sin comprobar | No hace falta | Los búferes de `sn_walkto` ya se pueden reutilizar dentro de una escena: los recorridos terminados se apartan antes de escribir |
| CL-7, segundo acto | «Segundo acto de Sinnoh» en `sinnoh-2.5` | ROM y exclusión EN/ES, `validate-host.py`, check_ids, anchos y traducción. `SinnohStory2.lua` completo en las dos ROM, con los tres iniciales, ganando y perdiendo, y con León y con Maya. `SinnohEntry.lua`, `SinnohStory.lua` y `SinnohWalk.lua` siguen pasando | Los combates de la prueba se dan por acabados al empezar. Partida completa sin comprobar. Israel, León, Maya, Aquiles y Magno usan un retrato provisional en combate (CL-11) | No hace falta | Johto y Sinnoh dan cada una su Poción Secreta: ya no se estorban. `MSGBOX` y combates dobles comparten `Sinnoh_EventScript_ChooseTeam` |
| CL-7, tercer acto | «Tercer acto de Sinnoh» en `sinnoh-2.5` | ROM y exclusión EN/ES, `validate-host.py`, check_ids, anchos y traducción. `SinnohStory3.lua` completo en las dos ROM: los lagos en dos órdenes, las cuatro versiones del discurso, las dos respuestas a Óscar, ganando y perdiendo. Las pruebas de los actos anteriores y `SinnohWalk.lua` siguen pasando | Los combates de la prueba se dan por acabados al empezar. Partida completa sin comprobar | No hace falta | Corregidas tres baldosas que tapaban a los personajes en la sede, el Monte Corona nevado y las Rutas 214 y 229. Quien cambie `LakeVerity` tiene que contar con el Team Rocket mientras el valor sea 31 y falte `FLAG_SINNOH_LAKE_VERITY_DONE` |
| CL-7, cuarto acto y Diario | «Cuarto acto de Sinnoh y Diario» en `sinnoh-2.5` | ROM y exclusión EN/ES, `validate-host.py`, check_ids, anchos y traducción. `SinnohStory4.lua` completo en las dos ROM: los tres equipos de Israel, Sémola, Cintia ganando, perdiendo y en la revancha, la fiesta, y la Montaña Dura sin cónyuge, con cónyuge y con Maya. `SinnohJournal.lua` abre el Diario en cinco momentos y `story-progress/run.py` comprueba sus 45 pasos. Las pruebas de los actos anteriores y `SinnohWalk.lua` siguen pasando | Los combates de la prueba se dan por acabados al empezar. Partida completa sin comprobar. Cintia y Bulgur usan un retrato provisional en combate (CL-11). El Diario marcará el destino en el mapa cuando llegue el de CX-15 | No hace falta | El Pokémon que sigue al jugador ya no corta el camino a los personajes de una escena. No queda ningún texto de Sinnoh sin traducir |
| CL-8 | «Batallas por las instalaciones de Sinnoh» en `sinnoh-2.5` | ROM y exclusión EN/ES, `validate-host.py`, check_ids, anchos y traducción. `SinnohSites.lua` completo en las dos ROM: los cuatro lugares en solitario, con aliado y con cónyuge, ganando y perdiendo, las tres curas, las ocho llamadas, el paso de los días y tres semanas con Israel. `SinnohFriends.lua`: Maiza y Quinoa, también al perder y con el equipo completo. `test/sinnoh_sites.c`: 700 días seguidos con los porcentajes pedidos, 150 Huevos y los 1.000 pasos exactos | Los combates de la prueba se dan por acabados. Dificultad sin comprobar en partida | No hace falta | El paso de los días se resuelve al cargar cualquier mapa: las pruebas que avancen el tiempo con el valor de la historia en 40 verán cambiar `VAR_SINNOH_SITE_*` |
| CX-13 | `91e97c74` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. 98 cambios y 3.542 posiciones cotejadas por ROM. AuditPokedex 475/475 y límite IV EN/ES. VerifyPrivateIsland, mGBA 8/8 en C (36 días) y 14/14 en campo EN, incluidos iniciales, Stunky, Glameow y Cherubi. Recompilado con 004fcf0b. | Campaña sin comprobar. El enlace de todos los tests supera 32 MiB. Para la prueba dirigida se enlazaron test/private_island.c y los tres test_runner*.c. | repasado | ROM EN/ES 25079680/25131744 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CX-14 | `a0acec5b` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. mGBA EN y ES 105/105 cada una (antes y después de la Liga, nivel, huida, derrota, captura y reentrada). Cría Manaphy + Ditto → Phione 2/2 EN. Ala Lunar una vez tras el primer encuentro. Pokédex 475/475 obligatorios y 11 opcionales, tope de generación y descripción en ambas ROM. Guiones, accesibilidad, visibilidad y anchos sin fallos nuevos | Partidas de prueba con acceso preparado. Campaña completa sin comprobar. Heatran conserva la despedida de Montaña Dura | repasado | ROM EN/ES 25245980/25298044 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CX-25 | `210afd05` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. 1.537 filas en objetos.tsv, 1.482 cotejadas con vía presente. 26 sustituciones ya en los mapas, 713 posiciones de tienda por ROM y 112 fichas de árboles. mGBA 28/28 EN y 58/58 ES con avance simulado de la marca diaria hasta obtener ambos fósiles y restaurarlos, huevo de Quinoa con equipo lleno y con hueco, Piedra de Ruta 208 y captura de Spiritomb tras la Liga | 23 MT sin movimiento, 5 filas de mapas omitidos, 21 entregas ausentes y 6 de CL-7. Cotejo de datos salvo las cuatro vías jugadas con requisitos preparados | repasado | ROM EN/ES 25245980/25298044 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CX-26 | `0bb639ca` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. [combates.tsv](sinnoh/combates.tsv). 1.416 combates por guion EN, 472 a cada nivel (10, 50, 100). Nombre, clase, dibujo y equipo en memoria, crecimiento y límites sin discrepancias. 1.043 miembros de partida válidos, 472 capturas locales con 59 retratos. ES 472 nombres y clases, 58 combates representativos | Prueba de integración acelerada. A nivel 50 se redujeron PS rivales y se reforzó al jugador para terminar con ataques. A 10 y 100 y en ES se indicó victoria al llegar al menú y se comprobó el retorno al mapa. No mide la dificultad de un combate normal | repasado | ROM EN/ES 25245980/25298044 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CX-17A | `3ff696bb` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. 125 tablas, 61 rotaciones, Pokédex 475/475 por ROM y seis opcionales en AuditLegends. mGBA EN y ES 20/20 por idioma (467 pasos de Surf, 90 de bici y dos subidas por Cascada) y 23/23 por idioma (corte, roca, baya, entrenador, guardar, reiniciar y continuar). Bancos de obstáculos, bayas y entrenadores de Hoenn idénticos. Fallaron las cinco pruebas al alterar por separado Manaphy en las dos auditorías, un nivel, el destino de Cascada y el bit del entrenador | Los niveles de las fichas se comparan por especie y método, no por probabilidad individual. Mapa regional, centros y campaña completa fuera de este bloque | repasado | ROM EN/ES 25245980/25298044 B, EWRAM 241268 B, IWRAM 28228 B. Guardado sin cambios |
| CX-28 | `a1b8eb8d` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. Verificación de la implementación de Claude en 43f6d604 (CL-7). mGBA EN y ES 20/20 por idioma a partir de SinnohStory, entrada, escena, elección de Chimchar, diálogo de los dos ayudantes y ambas salidas a Pueblo Arena (9,9). En ES se repitió la interacción con el ayudante que camina. Se conservan los índices previos. Guiones, puertas, paletas, accesibilidad y anchos correctos | Mapa y guiones propios. Reutiliza los tilesets de interior y laboratorio disponibles. No se modificó el laboratorio de Hoenn | repasado | ROM EN/ES 25325296/25374280 B, EWRAM 242060 B, IWRAM 28228 B. Guardado sin cambios |
| CX-27 | `e36eacf1` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. [dibujos.tsv](sinnoh/dibujos.tsv) recoge 368 mapas de Sinnoh y 9 controles de 2.4. Cotejo de 178 recursos de personajes y paletas y 10 imágenes de puertas con 762efac5. En mGBA EN, 1.183 tomas por horario, 4.670 etiquetas de paleta de Sinnoh coincidentes con la ROM, incluidos los 112 árboles de bayas. En la revisión final de los cambios, 26/26 de día, 26/26 de noche y 12/12 de recogida y regreso por idioma. Accesibilidad 3.391/3.391, puertas, paletas, guiones y aterrizajes sin hallazgos nuevos | Primera pasada con entradas preparadas. Las referencias pNNNN son sufijos de capturas locales. Se conservan colisiones, alturas y marcas. Nueve casillas ocupadas de las rutas 210 y 214 pasan de hierba larga a hierba normal. Queda la revisión general de CL-11 | repasado | ROM EN/ES 25325296/25374280 B, EWRAM 242060 B, IWRAM 28228 B. Guardado sin cambios |
| CX-15 | `535f714a` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. Mapa propio con coordenadas de la base, 0 discrepancias en Sinnoh. Diario 2033/2033. mGBA por idioma, carteles y PokéNav 17/17, Vuelo 95/95 en los 18 destinos, revanchas Ruta 202 17/17 y Kanto 18/18. Umbrales de medallas con familias simuladas 433/433. | Los equipos de revancha los añadió Claude al unir el bloque. Véase Peticiones a Claude. | repasado | ROM EN/ES 25452384/25500664 B, EWRAM 242076 B, IWRAM 28228 B. Guardado sin cambios |
| CX-16 | `944b8b74` | ROM y exclusión EN/ES, check_ids, eventos, metatiles, zonas. C en mGBA 8/8. Copa de Sinnoh 14/14 por idioma con partida propia v16, tres rondas, recarga y cobro único de 10 millones tras liberar espacio en el banco. 13 rivales y 52 Pokémon comprobados. EN Hoenn 18/18, Johto 16/16, Kanto 14/14, Mundial 17/17 sin el título de Sinnoh. | Victorias aceleradas tras verificar los equipos. En la partida temprana se preparan el Pase y los requisitos de viaje para la regresión de Hoenn. | repasado | ROM EN/ES 25452396/25500700 B, EWRAM 242076 B, IWRAM 28228 B. Guardado sin cambios |
| CX-17B | `38a5ca26` | Accesos a los 18 Centros con las instalaciones ocupadas, destinos de Vuelo, cinco catálogos de copas, censo de zonas y 700 días de batallas sin premios. Repasado con la unión: ROM y exclusión EN/ES, `validate-host.py` 46/46, anchos, mapa 17/17, Vuelo 95/95, Copa 14/14 y revanchas 17/17 y 18/18 por idioma, batallas 7/7 | Claude añadió `SinnohRegionMap.lua` a `cases.tsv`, donde faltaba | repasado | Guardado sin cambios |
| CX-17B, guardado y documentos | `36df4a87` | Sobre `d35d8167`, ROM y exclusión EN/ES, 46/46 controles generales, 99/99 valores de SavePatch, 70/70 pruebas C en nueve suites durante el bloque. En cada idioma, migración v16 a v17 en ambas ranuras y rechazo desde v16 sin borrar, mapa 17/17, Vuelo 95/95, Copa 14/14 y revanchas 17/17 y 18/18 en Sinnoh y 18/18 en Kanto. [Detalle](#9-pruebas) | Partida propia desechable y ROM v16 de `ecb5a409`. Campaña continua y repaso visual en CL-10 y CL-11. Pokéathlon fuera de CX-17B | repasado | ROM EN/ES 25480548/25528860 B, EWRAM 242076 B, IWRAM 28228 B. Guardado v17 sin cambios |
| CL-10, campaña | «Campaña de Sinnoh» en `sinnoh-2.5` | Campaña completa seguida en inglés y en español, 103 de 103 en cada una; compilación EN y ES, anchos, exclusión EN y ES, cupo de generaciones, pruebas de Sinnoh y comprobaciones sin emulador | Los combates se dan por ganados al empezar. El jugador llega de Hoenn ya preparado: Campeón, equipo, seis victorias en la Torre y las especies que pide Jericor. Todo lo demás se anda, se habla y se gana | sin repasar | Siete sitios corregidos, véase el apartado 7. Guardado sin cambios |

## 7. Peticiones a Claude

**CL-10, campaña de Sinnoh.** `SinnohCampaign.lua` juega 16 capítulos seguidos, y entre uno y otro guarda, apaga y continúa. `sinnoh_viaje.lua` anda por el mapa con los botones y atiende a quien se cruce, y `tools/sinnoh/camino.py` le busca el camino con las marcas, el suelo y la gente que hay en la partida en ese momento. `PW_FROM`, `PW_TO` y `PW_STATE` permiten repetir solo unos capítulos. Encontró sitios donde la historia no podía seguir, que las pruebas por escenas no veían porque aparecen ya en su sitio:

- **Liga Pokémon:** los escalones de la entrada estaban a otra altura que la plaza (también en la base) y no se podía llegar a la puerta.
- **Lago Valor:** Aquiles y un recluta de Aqua cerraban el paso, y los reclutas que se acercaban a combatir dejaban encerrado al jugador.
- **Gimnasio de Ciudad Pradera:** Erick ocupaba la única pasarela hasta Mananti, y sin Surf no había otra.
- **Isla Hierro, sótano 2:** Kendal ocupaba el pie de la escalera a una sala con tres objetos.
- **Torre Perdida, plantas 3 y 4:** la MT27, un Revivir y tres entrenadores estaban en un rincón al que solo se cae desde una sexta planta que en Sinnoh no existe.

Todo lo que hay en los mapas de Sinnoh se ha cotejado con lo que se puede andar. Siguen pidiendo la Bici de Carreras de Hoenn, por las cuestas de barro: Más Calcio en la Ruta 209, las MT29 y MT77 en la Ruta 211 este, el Protector en la Ruta 228 y la Casa 4 de Ciudad Marina.

**CX-15, revanchas.** Resuelta por Claude. [revanchas.tsv](sinnoh/revanchas.tsv) relaciona a 78 entrenadores de ruta con sus equipos de la base a partir de 3, 5 y 7 medallas de Sinnoh. `tools/sinnoh/revanchas.py` copia los 149 equipos a `src/data/sinnoh_rematches.party` y `src/sinnoh_rematch.c` elige el que toca según las medallas. El entrenador conserva su número y su marca, así que no se gasta ninguna de las 640 plazas ni cambia el guardado. El dinero del premio también sale del equipo nuevo. El nombre truncado de las gemelas de la base no se usa. Prueba C en `test/rematch_badges.c` y, en juego, `PW_SEEKER_CASE=sinnohTeam` en `VsSeekerRematch.lua`.

**CX-27 para CL-11.** Al andar por la hierba larga (0x015) apenas asoma la gorra del jugador. Se reproduce en las rutas 210 sur, 214 y 229 y en la Ruta 119 de Hoenn. En mGBA, capturas locales Walk27 de cada ruta antes y después de un paso, 14/14 comprobaciones de entrada y marcha. Revisar la superposición de la hierba y las prioridades de los sprites en `SetObjectEventSpriteOamTableForLongGrass`. Las correcciones locales dejan visibles los objetos y entrenadores fijos. Resuelto por Claude: `sOamTable_16x32_3`, `_4` y sus equivalentes de 32x32 tapan solo los 8 píxeles de abajo, para el jugador, los personajes y los Pokémon acompañantes, en todas las regiones.

**CX-17A.** Resuelta. El control general de estado cruzado ya trata a Sinnoh como región propia. Doce de las trece referencias son compartidas a propósito y figuran con su motivo en `SHARED_STATE_OK` (pañuelos, lotería, Bayólogo, PC y contador de hielo). La del PokéNav era un fallo: Jubileo ponía `FLAG_RECEIVED_POKENAV`, que en Hoenn da por hecha la escena de Devon. Ahora hace lo mismo que Pueblo Primavera.

**CX-26.** Resuelta. Los nombres quedan como LIV & LIZ, MIKE & NAT y BETH & BOB, y en español LIV Y LIZ, MIKE Y NAT y BETH Y BOB. Las demás parejas de Sinnoh también llevan «Y» en español.

**CX-25.** Revisar [objetos.tsv](sinnoh/objetos.tsv) por resultado. Las MT de la 4.ª generación ya tienen su movimiento, de la 52 a la 92. Conservan el número de Diamante y Perla con dos salvedades: Pulso Umbrío es aquí la MT51, así que Respiro ocupa la 79, y no hay MT70 porque Destello es la MO05. El bolsillo pasa de 64 a 99 huecos y vive al final de `SinnohSave`, con una copia de los 64 primeros en su sitio de siempre para la 2.4. Las que nadie daba están en las rutas, en la esquina de MT del Centro Rocavelo (52, 54 y 83) y en el canje de fichas de Rocavelo (58, 64, 68, 74 y 75). Los entrenadores escalados no las usan, para no cambiar la dificultad. Para CL-7 quedan los guiones ausentes, incluidas las dos referencias de Jubileo a sustituir por `ITEM_GREAT_BALL`, la entrega de la llave Galaxia y las marcas de la llave de la central y del diario. La base comprueba el Pokéradar en Ruta 202. La escena falta en el mapa actual y nadie lo entrega. No se ha añadido. No hay sala para la sustitución del orbe de Cueva Retorno. Los seis objetos con marca y entrega usan `sn_givekey`.

**CX-13.** Reparto provisional de los lagos en la quinta posición de hierba (10 %). Para mantener la Pokédex se aplicó el apartado 7.1 según las fichas de 206 y 218 y de los árboles de miel. Véase [encuentros.md](sinnoh/encuentros.md).

**CX-12.** Revisar con CL-7 las 274 filas listo sin etiqueta activa. Se mostraron 271 desde las fichas en sus mapas de destino y tres en las plantas bajas de los Centros de PastoriaCity, EternaCity y SandgemTown al faltar sus plantas superiores. Los diálogos trasladados de las casetas se probaron en el exterior. La prueba temporal no añade textos ni mapas al juego.

**CX-24.** No hay identificadores de Sinnoh para la especie del jardín ni el enjambre. Se calculan con el día de juego sin guardar nada. El visitante ocupa el 25 % tras la conversación diaria y el enjambre el 50 % con la Pokédex Nacional, sin sobrescribir los brotes de otras regiones. Los tres visitantes de los prismáticos ocupan los huecos 5 a 7 del Gran Pantano. Revisar la rotación si se desea reproducir el sorteo persistente de la base. El guardia de las cintas permanece ante la entrada hasta que se cumpla el requisito de diez.

**CX-11.** El objetivo de 130 mapas no coincide con los importados. Cinco fichas piden omitir el mapa y tampoco existe MAP_LAKE_VERITY_LOW_WATER. La Orilla Agudeza tiene terreno apto pero no figura en las 130 fichas. Revisar esas dos variantes y las excepciones propuestas de Glameow, Stunky, Feebas y Drifloon antes de ampliar las tablas.

**CX-10.** Se trasladaron los 28 personajes presentes de los 29 de las fichas de LiderMorti, 762efac5. El segundo de Route209_Access no venía en la importación. Revisar la escena del rival en CL-7. Al retirar las 14 carpetas, conservar los guiones y sus claves de traducción, todavía referenciados desde los exteriores.

**CX-9, ruinas.** Valorar con Franer el enlace de Ruinas Pico Roca con la Ruta 228 junto con la propuesta de Ruinas Iceberg. Ambos figuran en `repaso.tsv` sin habilitar puertas ni repetir los Regis de Hoenn.

**CX-9, norte.** El paso 2854 del paseo ignora la inercia del hielo de SnowpointTemple_B1F. El rompecabezas funciona en mGBA. Adaptar el cálculo del recorrido reservado según la ruta comprobada en `repaso.tsv`. Confirmar también el acceso propuesto a las Ruinas Iceberg sin duplicar los Regis de Hoenn.

CX-23 · Para CL-4, [inicio.tsv](sinnoh/textos/inicio.tsv) conserva las claves de la base. Revisar el salto con desplazamiento de Ciudad Vetusta al importar el oeste (§7.6). Para CL-6, comprobar el retorno desde Ciudad Puntaneva y el destino del barco de Zona de Combate al montar los viajes. La propuesta no elige las pruebas del Pokéathlon.

CX-22 · Al retirar los alias `ITEM_NONE` de CL-3, revisar los tres cupones, el diario y las dos entregas del mismo `ITEM_VS_RECORDER` de Jubileo. Las marcas de progreso que propone [objetos.tsv](sinnoh/objetos.tsv) corresponden a Claude. La base comprueba el Pokéradar en Ruta 202 sin entregarlo en los 403 mapas.

CX-19 · `test/hoenn_dex_reachability.py` falla en `P_REGIONAL_FORMS` también sobre `9b6ab790`. Presupone formas regionales activas y 214 entradas. La ROM ya tenía 211 y el umbral efectivo es 106, frente a los 107 de la documentación histórica. Se conserva el comportamiento. Conviene tenerlo en cuenta en CL-5.

CX-7 · Al revisar el guion, distinguir los rótulos de la guía de los nombres españoles. [Bahía Gresca](https://www.wikidex.net/wiki/Bah%C3%ADa_Gresca) corresponde a Battle Zone y [Zona de Combate](https://www.wikidex.net/wiki/Fight_Area) a Fight Area en cuarta generación. La guía usaba «Zona de Batalla» y «Área de la Lucha». No se ha modificado el guion. El glosario identifica los lugares por el índice de [PKHeX 39374235](https://github.com/kwsch/PKHeX/blob/393742353e7f679f5be8838b30acfd362e05bf98/PKHeX.Core/Resources/text/locations/gen4/text_hgss_00000_es.txt) y los objetos por el identificador de [PokéAPI acf7a9d3](https://github.com/PokeAPI/pokeapi/blob/acf7a9d3a061c6865648e8dc6ce970ae664962fc/data/v2/csv/item_names.csv) en español (7) e inglés (9).

**Respuesta de Claude a CX-7.** Comprobado. En los textos del juego, Battle Zone es «Bahía Gresca» y Fight Area es «Zona de Combate». Con el guion aprobado, el juego llama a Fight Area **Puerto Gresca**, y así va en los textos y en el mapa de la región. La guía conserva «Zona de Batalla» como nombre de trabajo, porque así lo escribe Franer.

**Repaso de CX-1 a CX-8.** Comprobado de nuevo: 98 huecos contra `wild_encounters.json`, los 130 mapas contra la base, las tablas de tierra de los 128 mapas con datos de Platino, las 204 entradas de la Pokédex y los 109 nombres de lugar de PKHeX. Sin diferencias. La isla no se ha recorrido a mano.

**Repaso de CX-18 a CX-23.** Comprobado de nuevo: la Pokédex y sus pruebas, la proyección de niveles, las 14 casetas y las 4.130 etiquetas contra la base, con los mismos códigos en los dos idiomas. En los textos se han leído enteros los que cambian el inglés, los que se retiran y una muestra de 110. Cambios al unir:

- Los guías de los Gimnasios, el Montañero de la Puerta Pirita y un entrenador de Ciudad Canal trataban al jugador de novato o de «futuro Campeón» (3.3).
- Lectro hablaba de su equipo donde el original habla del equipo del jugador.

**Respuesta de Claude a la ola 2.** Buen trabajo. El código de CX-24 está leído y vale como está. El hielo ya lo calcula `recorrido.py`. Las 14 carpetas de las casetas las iba a retirar Claude al final. Se quedan: ninguna puerta lleva a ellas, y quitarlas cambiaría los números de los demás mapas justo antes de la entrega. Las Ruinas Iceberg y Pico Roca quedan cerradas hasta que Franer decida. El repaso de los mapas sigue en marcha y no impide empezar la ola 3A.

**Aviso de Claude con CL-5 y CL-6.**

- El guion desarrollado está aprobado y lo monta Claude por actos. Ningún bloque de Codex toma textos ni ideas de propuestas anteriores. Los `guion` siguen sin tocarse.
- Han cambiado cuatro mapas de Sinnoh para los barcos: `FightArea`, `Route219`, `CanalaveCity` y `SnowpointCity`. El menú común está en `data/scripts/sinnoh_ports.inc`. No se quitan esos marineros ni sus casillas.
- Las pruebas en C ya no caben todas en una ROM. `make check` compila todo menos los efectos de movimientos, y `make check TEST_PART=1` compila esos efectos. Con las dos se pasa la colección entera.
- Para mover al jugador a Sinnoh en una prueba, `VAR_SINNOH_ACCESS` vale 0 cerrado, 1 solo la isla y 2 todo abierto. Hay un ejemplo en `test/overworld/lua/SinnohEntry.lua`. `F.setFlag` no sirve para las marcas de Sinnoh: se usan órdenes de guion.

**Pendiente para Codex.** Las olas 3A y 3B del apartado 3, en ese orden.

---

# Parte 2. Guía técnica

Los números de apartado que cita la parte 1 entre paréntesis son los de esta parte. La base de Sinnoh es [sinnoh-pokeemerald-expansion](https://github.com/LiderMorti00/sinnoh-pokeemerald-expansion), en el commit `762efac5`.

## 1. Alcance y objetivos

Sinnoh sale en la versión 2.5, con todos los cambios juntos. Llega hasta la Liga e incluye la Zona de Batalla.

1. **Región completa.** Ciudades, rutas, ocho gimnasios, la Liga con Cintia y la Zona de Batalla.
2. **Historia propia.** El Team Rocket ocupa el lugar del Equipo Galaxia. Aqua y Magma son aliados del jugador.
3. **Partidas conservadas.** Una partida actual carga en la versión nueva sin perder nada.
4. **Mapas continuos.** Se pasa andando de un mapa a otro, sin casetas donde el mapa lo permita.
5. **Dos idiomas.** Todos los textos en castellano y en inglés.
6. **Las otras regiones, igual.** Hoenn, Kanto y Johto funcionan como ahora. Solo cambia dónde salen los Pokémon de la cuarta generación (apartado 7.1).
7. **Los mismos sistemas.** Dificultad, banco, acompañante, viajes y guardado también valen en Sinnoh.

**Queda fuera:**

- El Equipo Galaxia.
- Arceus, Dialga, Palkia, Giratina, Azelf, Uxie y Mesprit.
- Cualquier texto que presente otra versión de la creación, también en libros, estatuas y descripciones.
- Un Frente Batalla en Sinnoh. El de Hoenn sigue donde está y no forma parte de la Zona de Batalla (S-11).
- Los túneles multijugador del Subsuelo.

**Cómo leer los datos.** «Medido» sale de compilar, contar o probar. «Estimado» es un cálculo. «Propuesto» es una recomendación que Franer todavía no ha confirmado con palabras.

## 2. Decisiones

Las decisiones aprobadas mandan sobre el resto del documento. Las propuestas se siguen mientras Franer no diga otra cosa.

| Código | Decisión | Estado |
| --- | --- | --- |
| S-01 | La historia de Sinnoh se escribe de nuevo, sin el Equipo Galaxia ni mitos de la creación | Aprobada |
| S-02 | Quedan excluidos Arceus, Dialga, Palkia, Giratina, Azelf, Uxie y Mesprit | Aprobada |
| S-03 | Salen Regigigas, Cresselia, Darkrai, Heatran, Shaymin, Manaphy y Phione | Aprobada |
| S-04 | Los miembros del Team Rocket que no se rindieron se reúnen en Sinnoh para recuperar su poder | Aprobada |
| S-05 | Aqua y Magma, retirados tras lo de Rayquaza, combaten al Team Rocket y ayudan al jugador | Aprobada |
| S-06 | Las instalaciones se disputan después en batallas periódicas sin final (apartado 4) | Aprobada |
| S-07 | Se entra por la Zona de Batalla, invitado por Israel desde el Frente Batalla. Una misión en la isla abre el resto | Aprobada |
| S-08 | Israel es el rival. León y Maya aparecen los dos, como ayudantes de Serbal | Aprobada |
| S-09 | La primera versión incluye la Liga y la Zona de Batalla | Aprobada |
| S-10 | Serbal da a elegir un inicial de Sinnoh. Los tres dejan de salir en Regio | Aprobada |
| S-11 | La Zona de Batalla no se une al Frente Batalla de Hoenn: son zonas distintas. Hace de pueblo, tiene otro Pokéathlon con otras pruebas y la historia de Sinnoh continúa allí. Entre las dos solo hay un barco, el de S-07 | Aprobada. Corregida por Franer el 28 de diciembre |
| S-12 | Se parte del Sinnoh de LiderMorti, citándolo y revisando el origen de gráficos y música | Aprobada |
| S-13 | Se quitan 14 de las 16 casetas. | Aprobada |
| S-14 | Sinnoh tiene su copa en los torneos al ganar su Liga | Aprobada |
| S-15 | Se puede picar en la Mina de Ciudad Pirita y en Isla Hierro, con límite diario y sin tablas | Aprobada |
| S-16 | Un jefe nuevo dirige al Team Rocket en Sinnoh | Aprobada |
| S-17 | Los Pokémon de la cuarta generación vuelven, en líneas generales, a sus lugares originales de Sinnoh. Los iniciales de Sinnoh salen en los tres lagos, una especie en cada uno. Se quitan de Regio los iniciales de todas las regiones. Cada uno queda solo en su región, como ya está hecho en esta ROM (apartado 7.3). | Aprobada |
| S-18 | Al hacerlo, los Pokémon de la cuarta generación dejan de salir en Hoenn, Kanto y Johto | Aprobada |
| S-19 | La Zona de Batalla de Sinnoh tiene un Pokéathlon con dos pruebas nuevas: Rompelosas y Descenso Nevado (apartado 7.9) | Aprobada por Franer el 29 de diciembre de 2026 |
| S-20 | Se sustituyen las explosiones de los lagos y todo lo que las une a la creación (apartado 3.4) | Aprobada |
| S-21 | En Regio, los Pokémon de las cavernas rotan sin parar entre ellas y la pradera, que el domingo queda vacía. También hay Pokémon en la hierba al bucear (apartado 7.3) | Aprobada |
| S-22 | Todos los cambios de este documento salen juntos en la versión 2.5, para no perder contenido | Aprobada |
| S-23 | Las frases del jefe del Team Rocket dependen de lo que el jugador haya hecho en Kanto y Johto (apartado 3.5) | Aprobada |
| S-24 | El cónyuge acude a veces a las instalaciones del Team Rocket y combate en dobles junto al jugador (apartado 3.6) | Aprobada |

La norma actual del proyecto limita el juego a tres regiones. La cambia el bloque CX-1.

## 3. Historia

El jugador llega a Sinnoh por invitación, ayuda a Serbal con la Pokédex y se une a Aqua y Magma contra el Team Rocket.

### 3.1 Comienzo

La idea es de Franer. Los detalles de cada escena son una propuesta que se cierra en el guion.

1. **El combate.** En la Torre Batalla de Hoenn, tras varias victorias, el siguiente rival es Israel. Tiene prisa y apenas se presenta.
2. **La invitación.** Si pierde, espera fuera. Cuenta que el puerto con la Zona de Batalla está recién terminado y que allí está su padre, Jericor.
3. **La isla.** Jericor recibe al jugador y le propone conocer la isla y sus Pokémon antes de seguir viaje.
4. **El profesor.** Al completar parte de la Pokédex de Sinnoh, Israel presenta a Serbal. El profesor conoce a Abedul e invita al jugador a su laboratorio.
5. **El laboratorio.** Un barco lleva a Pueblo Arena. Allí están León y Maya. Serbal da a elegir un inicial y pide ayuda con la Pokédex.
6. **El Team Rocket.** En Ciudad Jubileo, dos esbirros exigen a Serbal su investigación. El jugador los vence en un combate doble junto a León o Maya.
7. **Los aliados.** Llegan Aqua y Magma, reconocen al jugador de Hoenn y lo saludan con cordialidad. Explican qué busca el Team Rocket y piden ayuda.
8. **La aventura.** Empieza el camino de los gimnasios, con Israel como rival.

### 3.2 Escenas que hay que sustituir

En la base, la variable `VAR_SINNOH_STORY` marca el avance y 40 mapas la leen o la cambian. Cada escena del Equipo Galaxia que se quite necesita otra que deje la variable en el mismo valor. Si no, el camino siguiente no se abre.

Valores del comienzo nuevo, ya montado:

| Valor | Cuándo |
| --- | --- |
| Menos de 11 | Antes de entrar en el laboratorio de Pueblo Arena. No se sale del pueblo por el norte |
| 11 | Presentados Serbal, León y Maya. Falta elegir el inicial |
| 12 | Elegido. Serbal sale hacia Ciudad Jubileo |
| 16 | Ganado el combate de los cuadernos |
| 17 | Israel se ha despedido en la salida del este |
| 18 | Roco ha vuelto de la mina a su Gimnasio |
| 20 | Vencido Roco. La niña de Pueblo Aromaflor pide ayuda |
| 21 | Buscando la llave de la central del Valle Eólico, con Aquiles en la puerta |
| 22 | Vencida Sara. El puente de la Ruta 205 queda libre |
| 23 | Malta cruza el Bosque Vetusto por delante del jugador |
| 26 | Fuera del bosque |
| 27 | Vencida Gardenia. Magno espera en la puerta de servicio del edificio de Ciudad Vetusta |
| 28 | Vencida Celia. Abre la tienda de bicis y sigue así hasta la biblioteca de Ciudad Canal |
| 31 | Reunión en la biblioteca. El Team Rocket ocupa los tres lagos |
| 32 | Vencido Óscar en su despacho. Falta apagar la antena |
| 33 | Antena apagada. Se abren la puerta del este de la sede, la Ruta 222 y Ciudad Marina |
| 34 | Ganada la Liga. La fiesta espera en Puerto Gresca |
| 35 | Acabada la fiesta. Magno, Aquiles y Bulgur esperan en la entrada de la Montaña Dura |
| 36 | Dentro de la montaña, con los dos guardias de la primera sala |
| 37 | Vencidos los guardias. Aquiles se queda y cura al equipo. Faltan los calentadores de la segunda sala |
| 38 | Calentadores apagados. Juan espera en la última sala |
| 39 | Juan se entrega. Todos salen a ver el mar |
| 40 | Terminada la historia principal |

De Vetusta a Ciudad Canal cada escena lleva su propia marca, porque el jugador puede cambiar el orden de las ciudades:

| Escena | Aparece | Marca al acabar |
| --- | --- | --- |
| Óscar en el Monte Corona | Desde el valor 27 | `FLAG_SINNOH_MET_CYRUS_CORONET` |
| Israel en Ciudad Corazón | Siempre, hasta combatir | `FLAG_SINNOH_HEARTHOME_BARRY_DONE` |
| León a la salida del Gimnasio de Rocavelo | Con la 4.ª medalla | `FLAG_SINNOH_VEIL_GYM_SCENE_DONE` |
| Los dos de la puerta del almacén, con León o Maya | Con la 4.ª medalla | `FLAG_SINNOH_VEIL_GUARDS_DONE` |
| Juan y Diego dentro del almacén | Después de los de la puerta | `FLAG_SINNOH_VEIL_WAREHOUSE_DONE` |
| El Gran Pantano, en Ciudad Pradera | Con la 5.ª medalla | `FLAG_SINNOH_PAST_BOMB_DONE` |
| El esbirro de la Orilla Valor | Después del pantano | `TRAINER_SINNOH_ROBERT_2` |
| Cintia junto al hotel | Después del esbirro | `FLAG_SINNOH_RECEIVED_SECRET_POTION` |
| La antena de Pueblo Caelestis | Siempre, hasta combatir | `TRAINER_SINNOH_ELLIOT_1` |
| Israel en el puente de Ciudad Canal | Siempre, hasta combatir | `FLAG_SINNOH_CANAL_BARRY_DONE` |

La reunión de la biblioteca pide el valor 28, la 6.ª medalla y las marcas de Israel en Ciudad Canal, del almacén y del pantano. Si falta alguna, Israel espera allí y dice adónde ir. Con el valor 31:

| Escena | Aparece | Marca al acabar |
| --- | --- | --- |
| Juan en el Lago Valor, con Aquiles | Valor 31 | `FLAG_SINNOH_LAKE_VALOR_DONE` |
| Sara en el Lago Veraz, con León y Maya | Valor 31 | `FLAG_SINNOH_LAKE_VERITY_DONE` |
| Celia e Israel en el Lago Agudeza, sin combate | Valor 31 | `FLAG_SINNOH_LAKE_ACUITY_DONE` |
| Manu y María pierden la llave en Ciudad Rocavelo | Libres los tres lagos | `FLAG_SINNOH_KEY_GALACTIC_KEY` |
| El discurso de Óscar en la sala grande | Valor 31 | `FLAG_SINNOH_HQ_SPEECH_DONE` |
| Juan y Celia ante las escaleras de la sede | Hasta el valor 32 | `TRAINER_SINNOH_ROCKET_JUAN_HQ` y `TRAINER_SINNOH_ROCKET_CELIA_HQ` |
| Óscar en su despacho | Valor 31 | Valor 32 y `FLAG_SINNOH_HQ_MASTER_BALL` |
| Manu y María en la antena | Valor 32 | Valor 33 y `FLAG_SINNOH_GALACTIC_LEFT_LAKE_VALOR` |

Y con el valor 33:

| Escena | Aparece | Marca al acabar |
| --- | --- | --- |
| Israel ante la Calle Victoria | Con la 8.ª medalla | `FLAG_SINNOH_LEAGUE_BARRY_DONE` |
| Sémola a la entrada de la Calle Victoria | Después de Israel | `FLAG_SINNOH_MARLEY_MET` |
| Sémola al final del pasillo, donde cura al equipo | Después de la entrada | `FLAG_SINNOH_MARLEY_HEALED` |
| Sémola junto a la salida | Después de curar | `FLAG_SINNOH_MARLEY_ESCORTED` |
| Cintia y Serbal en la Liga | Vencido el Alto Mando | `FLAG_SINNOH_CHAMPION` y el valor 34 |

El cónyuge aparece en la Montaña Dura si la persona que juega está casada. `Companion_ScrGetSpouse` dice si lo hay y si es Maya o León, que ya estaban en la fiesta. En combate es `PARTNER_SPOUSE`, con los tres últimos Pokémon del equipo que usa en sus encuentros. Sin cónyuge combate Bulgur. Perder en la Liga de Sinnoh la reinicia con `Sinnoh_EventScript_ResetEliteFour`.

Los tres lagos se hacen en cualquier orden. `Sinnoh_EventScript_RocketDefeats` dice dónde ha caído el Team Rocket: 0 en ninguna región, 1 en Kanto, 2 en Johto y 3 en las dos. Si la Master Ball no cabe en la mochila, espera en el escritorio de Óscar.


| Mapa de la base | Valor | Qué abre hoy | Escena nueva propuesta |
| --- | --- | --- | --- |
| `LakeVerity` | 7 | La llegada a Pueblo Arena, tras ver a Helio y oír a Mesprit | Se elimina. El comienzo nuevo llega a Pueblo Arena en barco y fija el valor allí |
| `JubilifeCity` | 20 | El camino hacia el norte | Escenas 6 y 7 del comienzo |
| `Route205_South`, `FloaromaMeadow`, `ValleyWindoworks_Indoor` | 21 y 22 | La llave de la central (`ITEM_WORKS_KEY`) y el paso al Bosque Vetusto | El Team Rocket ocupa el Valle Eólico para tener energía. Aqua ayuda a recuperarlo |
| `EternaCity`, `EternaCity_GalacticBuilding_4F` | 25 a 28 | La tienda de bicis, al liberar a su dueño | El Team Rocket guarda allí Pokémon robados. Magma ayuda a entrar |
| `MtCoronet_1F_South` | Desde 28 | Encuentro con Helio | Encuentro con el jefe del Team Rocket, sin combate |
| `VeilstoneCity`, `VeilstoneCity_GalacticWarehouse` | Antes de 32 | La MO Vuelo | Se recupera un cargamento robado con León y Maya |
| `PastoriaCity`, `ValorLakefront` | Sin valor propio | La Poción Secreta de Cintia, que aparta a los Psyduck de la Ruta 210 | Persecución de un esbirro del Team Rocket con Israel |
| `CelesticTown_Ruins` | Sin valor propio | La MO Surf, que da la anciana | La anciana habla del pueblo y de su gente. Se quita la pintura |
| `CanalaveCity_Library_F3` | 31 | Los tres lagos y la sede de Rocavelo | El Team Rocket ocupa los tres lagos, sin explosión (apartado 3.4) |
| `GalacticHQ_4F`, `GalacticHQ_ControlRoom` | 32 | La Master Ball y la Columna Lanza | Asalto final junto a Aqua y Magma. Se vence al jefe |
| `SpearPillar` | 33 | El paso de la Orilla Valor hacia la Ruta 222 y Ciudad Marina | Se elimina. El valor 33 se da al salir de la sede |

### 3.3 Reglas para el guion

- Aqua y Magma siempre conocen al jugador. Para entrar en el Frente Batalla hay que haber ganado la Liga de Hoenn, posterior a su historia.
- El Team Rocket puede no haber caído todavía en Kanto y Johto. Sus frases consultan `Sinnoh_EventScript_RocketDefeats`, que mira a Giovanni en Ciudad Verde y la Torre Radio de Ciudad Trigal.
- Cintia habla de su viaje y de sus Pokémon, nunca de mitos.
- Los tres lagos y el Monte Corona no tienen leyendas. En cada lago sale un inicial de Sinnoh.
- Regigigas aparece sin la leyenda de los continentes.
- La persona que juega ya es Campeona o Campeón. Nadie la trata como novata.

**Decidido por Franer el 29 de diciembre de 2026**

- El jefe es Óscar y los altos mandos, Sara, Juan y Celia. Óscar huye al perder en la sede.
- El último capítulo es en la Montaña Dura, antes de que empiecen las batallas por las instalaciones. Ayudan los jefes de Aqua y Magma y, si lo hay, el cónyuge. Es la única escena de la historia en la que coinciden.
- Israel combate por última vez antes de la Calle Victoria y, después, una vez por semana.
- El almacén de Ciudad Rocavelo y la anciana de Pueblo Caelestis dan una MT de Sinnoh en lugar de las MO de Vuelo y Surf, que el jugador ya trae.

### 3.4 Los tres lagos sin explosión

El Team Rocket ocupa los lagos para llevarse sus Pokémon raros, los iniciales de Sinnoh. No hay bomba, el Lago Valor no se vacía y nadie busca a Azelf, Uxie ni Mesprit. Franer ha aprobado este cambio de escenas.

| Paso en la base | Qué ocurre hoy | Sustitución |
| --- | --- | --- |
| `PastoriaCity`, `Route213` | Prueban la Bomba Galaxia en el Gran Pantano | Prueban una señal de radio que atrae Pokémon. La persecución se conserva |
| `CanalaveCity_Library_F3` | Tiembla la biblioteca y explota el Lago Valor. Fija el valor 31 | Un aviso interrumpe a Serbal: el Team Rocket ha tomado los tres lagos. Fija el mismo valor |
| `LakeValor_Drained`, `LakeValor_Cavern` | Tres esbirros en el lago vacío y Saturno en la cueva | Los cuatro combates pasan a la orilla de `LakeValor`, que sigue con agua. Ayuda Aqua |
| `LakeVerity` | Venus y cuatro esbirros capturan a Mesprit | Un alto mando y cuatro esbirros. Ayudan León o Maya |
| `LakeAcuity` | Israel pierde ante Ceres, que se lleva a Uxie | Israel pierde ante un alto mando, que huye con Pokémon capturados. Magma llega tarde |
| `VeilstoneCity` | Un esbirro pierde la llave de la sede | Igual, con la llave del Team Rocket |

**Lo que no se puede perder.** El valor 31 activa las escenas de los lagos y al jefe en la sede. La escena del Lago Agudeza activa después `FLAG_SN_RECEIVED_GALACTIC_KEY`, y sin esa marca no aparece la llave de la sede. Los lagos Valor y Veraz no abren nada por sí solos en la base.

**Qué se quita**

- El temblor y el sonido de la explosión en la biblioteca.
- Las cuatro marcas `FLAG_SN_LAKE_VALOR_EXPLODED` y las frases que dependen de ellas en Ciudad Canal y las tres plantas de su biblioteca.
- Las menciones a la bomba en Ciudad Pradera, la Ruta 213, la Orilla Valor y Pueblo Caelestis.
- El mapa `LakeValor_Drained` y las tres cuevas de los lagos. La entrada desde `ValorLakefront` lleva siempre a `LakeValor`.
- Los libros de mitos de la biblioteca. En su lugar, libros sobre la fauna y las rutas de Sinnoh.

Al terminar, los iniciales siguen saliendo en los lagos (apartado 7.3).

### 3.5 El jefe recuerda Kanto y Johto

- Si el Team Rocket no ha caído en ninguna de las dos regiones, el jefe actúa con normalidad y habla de sus planes.
- Si ha caído en las dos, a veces arenga a sus esbirros para recuperar su antigua «gloria» y traer de vuelta a Giovanni.
- Si solo ha caído en una, menciona brevemente esa derrota. Lo de Giovanni queda para cuando hayan caído las dos. Confirmado por Franer el 28 de diciembre.
- Solo cambian las frases. Giovanni no aparece. Se consulta la derrota real del Team Rocket en cada región, no las medallas ni la Liga.

### 3.6 El cónyuge ayuda contra el Team Rocket

- Siempre que el jugador esté casado. Se puede rechazar la ayuda sin perder nada: se queda cerca y cura igual.
- Se combate en dobles con un equipo prestado de dos Pokémon:

| Cónyuge | Primer Pokémon | Segundo Pokémon |
| --- | --- | --- |
| Ari | Latias | Lapras |
| Franer | Latios | Latias |
| Los demás | Latios si es hombre, Latias si es mujer | Eevee o una de sus siete evoluciones, al azar |

- El Eevee se sortea una vez por instalación y no cambia al guardar y cargar.
- Mientras dura la misión cura tres veces al equipo entero. Al hablar ofrece la cura y dice cuántas quedan. Cuando se acaban, pide que se vaya con cuidado.
- La ayuda no da premios nuevos ni cambia los del lugar. Los Pokémon del cónyuge no se pueden atrapar, recibir ni retirar.
- No coincide con las escenas de la historia en las que ya ayudan Aqua, Magma, León o Maya, salvo en la Montaña Dura (3.3), donde trae a los tres últimos de su equipo de siempre. En las batallas por las instalaciones ocupa el lado de Aquiles o de Magno.

## 4. Batallas por las instalaciones

Terminada la historia, el Team Rocket y sus rivales se disputan cuatro lugares como en un «rey de la pista». El jugador puede inclinar cada batalla.

El ciclo de cada instalación:

1. **Día N, batalla.** Si vence el jugador, el lugar queda para sus aliados. Si no, se sortea.
2. **Día N+1, ocupación.** Si manda el Team Rocket, el jugador puede echarlo y el lugar pasa a los aliados.
3. **Día N+2, nueva batalla.** Desafía el bando que no ocupa el lugar.

Un día del juego son 30 minutos jugados. El tiempo no avanza con la consola apagada.

### 4.1 Reglas

| Situación | Gana el Team Rocket | Ganan los aliados |
| --- | --- | --- |
| El jugador vence a los altos mandos | Nunca | Siempre |
| El jugador no participa y lucha solo Aqua o solo Magma | 70 % | 30 % |
| El jugador no participa y luchan Aqua y Magma juntos | 40 % | 60 % |

- El jugador ayuda de dos formas: vence a los esbirros y altos mandos él solo, o combate en dobles junto a un aliado.
- El día N+1, si manda el Team Rocket, solo el jugador puede echarlo.
- El día N+2 desafía el bando que no ocupa el lugar.

### 4.2 Detalles propuestos

- **Lugares:** Valle Eólico, edificio de Ciudad Vetusta, almacén de Ciudad Rocavelo y sede de Ciudad Rocavelo.
- **Turno:** hay una sola batalla a la vez y cambia de lugar en cada ciclo. Cada lugar conserva a su dueño hasta la siguiente.
- **Quién lucha:** Aqua, Magma o los dos, con la misma probabilidad. Sin ayuda, el Team Rocket gana 6 de cada 10 batallas.
- **Si el jugador pierde:** cuenta como no haber participado. Puede volver a intentarlo ese mismo día.
- **Si pasan varios días:** el juego resuelve en orden las batallas pendientes.
- **Al empezar:** el Team Rocket conserva la sede de Ciudad Rocavelo y los otros tres lugares son de los aliados.
- **Aviso:** Aquiles o Magno llaman por el PokéNav una vez por cada incursión, con el lugar, y otra al día siguiente si se perdió o se aguantó sin el jugador. Llaman en las cuatro regiones, también en cuevas y edificios. Esperan si el jugador está en un desafío, en un concurso, en una zona safari, con otros jugadores o dentro de uno de los cuatro lugares. Pedido por Franer el 29 de diciembre. Además, una persona en cada Centro Pokémon de Sinnoh dice dónde se lucha y quién ocupa cada lugar.
- **Premio de cada victoria:** 13.000 ₽, un Huevo y una caja con tres Pokécubos raros (dorado, blanco o gris). El Huevo es siempre variocolor, sale de cualquier Pokémon de la ROM en su primera etapa, legendarios incluidos, y se abre a los 1.000 pasos. Los siete excluidos no existen en la ROM y no pueden salir. Pedido por Franer el 29 de diciembre.

### 4.3 Implementación

- Usar `AdventuraTime_GetDay()` como único reloj.
- Calcular el sorteo con el número de la partida, el lugar y el día, como las llamadas de `src/match_call.c`. Así no cambia al guardar y volver a cargar.
- Todo está en `src/sinnoh_sites.c` y `data/scripts/sinnoh_sites.inc`. `SinnohSites_OnMapLoad` resuelve los días pendientes al entrar en cualquier mapa, nunca en mitad de una escena, y coloca a los personajes. Al continuar no hace falta, porque el tiempo no pasa con la consola apagada.
- En los combates con dos entrenadores en un bando, cada uno lleva tres Pokémon como mucho (`B_MULTI_HALF_TEAMS`), los tres últimos de su lista en `trainers.party`: el Pokémon principal de cada jefe va entre ellos.
- Los combates dobles usan `PARTNER_SINNOH_SITE`, que se convierte en Aquiles, Magno o el cónyuge al preparar el combate.
- Los reclutas de la sede vuelven a luchar cada vez que se disputa. Si es de los aliados, no están.
- No cambia el tamaño del guardado. Usa diez de las 64 variables de Sinnoh, `VAR_SINNOH_SITE_*` y `VAR_SINNOH_BARRY_WEEK`: día, dueños, lugar, quién lucha, fase, escena, compañero, curas, última llamada y semana de Israel.
- El Huevo de 1.000 pasos se reconoce por la marca de encuentro especial (`IsFixedStepsEgg`). Ningún otro Huevo la lleva. Quien añada Huevos nuevos no debe ponérsela.
- El sorteo del Huevo y de los Pokécubos sale también del día y del número de la partida, así que recargar no lo cambia.

## 5. Base técnica

Sinnoh cabe en el cartucho y en la partida guardada. Lo que no se puede hacer es copiar los archivos tal cual, porque la base reutiliza los identificadores de Hoenn.

### 5.1 Punto de partida

| Dato | Adventura Mundi | Base de Sinnoh |
| --- | --- | --- |
| Versión de pokeemerald-expansion | 1.16.4 | 1.17.0 |
| Commit estudiado | `ecb5a409` | `762efac5` |
| Regiones | Hoenn, Kanto y Johto | Sinnoh sobre los datos de Hoenn |
| Mapas | 1.161 en 102 grupos | 403 de Sinnoh en 22 grupos |

Las dos versiones no coinciden. Cada macro o función de la base se comprueba antes de traerla. Ejemplos propios de la base: `trainerbattle_two_trainers_sn`, `sn_walkto` y los especiales de `src/sinnoh_specials.c`.

### 5.2 Memoria

| Recurso | Uso actual | Con Sinnoh | Origen |
| --- | --- | --- | --- |
| ROM española v2.4 | 22,98 MB de 33,55 | De 25,5 a 26,5 MB | Medido y estimado |
| EWRAM | 239.580 bytes de 262.144 | Unos 1.350 bytes más | Medido y probado |
| Mapa más grande | Límite de 10.240 casillas | 9.506 casillas | Medido |
| Grupos de mapas | 102 de 127 | 124 de 127 | Medido |

### 5.3 Identificadores

Este es el punto más delicado. De los 526 entrenadores de Sinnoh, 517 usan nombres que ya existen en Adventura Mundi. Por ejemplo, `TRAINER_DYLAN_1` es un esbirro del Equipo Galaxia en la base y un entrenador de Hoenn aquí. De las 991 marcas, 521 apuntan a otra marca, y las medallas son las de Hoenn.

**Regla:** todo identificador de Sinnoh recibe un nombre y un número propios antes de entrar en el proyecto. Un programa hace el cambio de nombres y una prueba comprueba que no queda ninguno compartido.

| Elemento | Dónde va | Tamaño reservado | Uso en la base |
| --- | --- | --- | --- |
| Marcas de historia, objetos y medallas | `FLAG_SINNOH_BASE` 0x6780 a 0x6C7F | 1.280 | 991 |
| Marcas de entrenadores | `FLAG_SINNOH_TRAINER_BASE` 0x6C80 a 0x6EFF | 640 | 526 |
| Variables | `VAR_SINNOH_BASE` 0xA180 a 0xA1BF | 64 | 34, con las temporales |
| Entrenadores | A partir del 1806, al final de la lista | 640 | 526 |
| Árboles de bayas | Banco propio | 110 | 110 |
| Árboles y rocas que se quitan | Tabla propia | 320 | 294 |
| Mapas, diseños, objetos y canciones | Al final de cada lista | Sin límite fijo | 403 mapas |

Las tres primeras filas y los entrenadores ya están en el código. `SINNOH_TRAINERS_COUNT` lo escribe `tools/sinnoh/ids.py`, no se cambia a mano. Los árboles de bayas y los obstáculos llegan con CL-4. No se renumera nada de lo que ya existe, porque las partidas guardan esos números.

### 5.4 Partida guardada

Los datos nuevos van al final de dos bloques que tienen hueco. Ese hueco se guarda siempre a cero, así que una partida actual se lee como «Sinnoh sin empezar».

| Bloque | Libre | Sinnoh | Contenido |
| --- | --- | --- | --- |
| `SaveBlock1`, estructura `SinnohSave` | 1.120 bytes | 412 bytes ahora, unos 490 al final | Marcas y variables. Después, equipo y centro de la región, batallas y minas |
| `PokemonStorage` | 1.568 bytes | 888 bytes | 110 árboles de bayas |

- **Probado:** cuatro partidas de prueba cargan igual en una ROM ampliada. Se escribieron datos, se guardaron desde el menú y se volvieron a leer. Cajas, bolsa, dinero y progreso no cambiaron.
- **Sin probar:** la partida real de Franer y una ROM con los mapas de Sinnoh.
- **Versión:** `SAVE_FORMAT_VERSION` ya es la 17 y acepta las partidas de la 16. La primera palabra de `SinnohSave` equilibra la suma de control. Así una ROM anterior avisa de que la partida es más nueva, en vez de darla por dañada, y no la modifica. Está probado.
- **Campos nuevos:** se añaden al final de `SinnohSave`. No hace falta otra versión, porque ese espacio siempre se ha guardado a cero.
- **Control:** los `STATIC_ASSERT` de `src/load_save.c` fijan la posición de los datos nuevos.
- `SaveBlock3` está casi lleno. No se usa para Sinnoh.

### 5.5 Región

`REGION_SINNOH` ya existe en `include/constants/regions.h`, pero el juego no la usa. La lógica por regiones aparece en 60 archivos y 291 líneas. Hay que revisarlas todas. Las principales:

| Archivo | Cambio |
| --- | --- |
| `include/regions.h` | `GetRegionForSectionId` devuelve Hoenn por defecto. Añadir el tramo de Sinnoh |
| `include/constants/region_flags.h`, `region_vars.h`, `src/event_data.c` | Bancos nuevos de marcas y variables |
| `src/battle_setup.c` | Relación entre entrenador y marca de derrota |
| `include/global.h`, `src/regional_travel.c`, `src/regional_centers.c` | `teams[3]` y `center[3]` solo admiten tres regiones. La cuarta se guarda en `SinnohSave` |
| `src/region_switch.c` | Acceso, región activa y Campeón de región |
| `src/region_map.c`, `src/field_region_map.c` | Mapa de la región y destinos de Vuelo |
| `src/story_progress.c`, `src/data/story_progress/` | Diario de Historia de Sinnoh |
| `src/trainer_card.c`, `src/hall_of_fame.c`, `src/diploma.c` | Medallas, Liga y Pokédex de Sinnoh |
| `src/competition.c` | Copa de Sinnoh |
| `src/vs_seeker.c` | Revanchas |

## 6. Mapas y accesos

Los mapas entran por zonas, siempre al final de las listas y con sus propios gráficos.

### 6.1 Mapas

- La base trae 403 mapas: 55 de pueblos, ciudades y rutas, 26 zonas especiales, 86 de cuevas y edificios grandes y 236 interiores.
- Sus 43 juegos de gráficos son nuevos o distintos de los de Hoenn con el mismo nombre. Se copian con nombre propio y no se toca ninguno de Hoenn.
- Las conexiones entre mapas ya son continuas en el motor. No hace falta código nuevo.
- Conviene juntar interiores pequeños en un solo grupo, para no llegar a 124 de 127 grupos.

**No entran 16 mapas (propuesto):** `HallOfOrigin`, `SpearPillar`, `SendoffSpring`, `SpringPath`, los ocho de `TurnbackCave`, las tres cuevas de los lagos y `LakeValor_Drained`. Hay que cerrar las puertas que llevan a ellos.

### 6.2 Casetas

[CX-20 · Fichas de las 14 casetas](sinnoh/casetas.tsv). Fuente de los mapas, diseños y guiones, LiderMorti, `762efac5`. Coordenadas locales x,y desde cero. El desfase de la conexión se suma al eje transversal de B para obtener el de A. Las listas `abrir_a` y `abrir_b` enumeran las 113 casillas con colisión entre las puertas y el borde. Retirar también los dos transportes de cada caseta y repintar el corredor completo con suelo de altura 3. En Route214 (16,3) y FightArea (22,3) ya se puede pisar la casilla siguiente. Las puertas de Route206 y Route212_North tienen altura 0, aunque ambos accesos están al 3.

Las 14 parejas comparten `gTileset_General`. Solo FightArea y Route225 comparten también el secundario. Para cada objeto se conserva su posición en la lista desde 1, dibujo, casilla y guion. Las 29 posiciones propuestas están libres de colisión y de eventos fijos. Al importar hay que comprobar los recorridos de los personajes, retirar la fachada, adaptar las escenas y probar el paso en ambos sentidos con y sin los requisitos indicados.

| Caseta de la base | Une |
| --- | --- |
| `Route206_North` | Ciudad Vetusta y Ruta 206 |
| `Route208_Access` | Ruta 208 y Ciudad Corazón |
| `Route209_Access` | Ciudad Corazón y Ruta 209 |
| `Route212_Access` | Ciudad Corazón y Ruta 212 |
| `HearthomeCity_WestGate`, `HearthomeCity_EastGate` | Ciudad Corazón y Plaza Amistad |
| `Route213_Access` | Ciudad Pradera y Ruta 213 |
| `Route214_Access` | Ciudad Rocavelo y Ruta 214 |
| `Route215_Access` | Ciudad Rocavelo y Ruta 215 |
| `Route218_East` | Ciudad Jubileo y Ruta 218 |
| `Route218_West` | Ruta 218 y Ciudad Canal |
| `Route222_Access` | Ruta 222 y Ciudad Marina |
| `Route225_Access` | Zona de Combate y Ruta 225 |
| `Route226_Access` | Ruta 226 y Ruta 228 |

Se conservan `PastoriaCity_GreatMarshGate` (Gran Pantano) y `FightArea_FrontierGate`, que pasa a ser la entrada del Pokéathlon. Antes de quitar cada una se comprueba si pide algo para pasar, como la bici del Camino de Bicis en la Ruta 206.

### 6.3 Entrada a Sinnoh

1. **Aparición de Israel.** Se añade en `SetNextTowerOpponent` (`src/battle_tower.c`), antes de elegir al rival al azar. Sale en el séptimo combate de una serie individual, mientras no se le haya vencido. Si el jugador pierde, vuelve a salir en otra serie.
2. **Invitación.** Al salir de la Torre, Israel espera en `BattleFrontier_OutsideEast`. La escena guarda la marca que abre el puerto, situado en la otra mitad del Frente Batalla.
3. **Atajo propuesto.** Con las tres Ligas ganadas, Israel espera fuera sin necesidad de la Torre.
4. **Acceso.** Una función `Adventura_GetSinnohAccess()`, como la de Johto, devuelve tres estados: cerrado, solo la isla o toda la región. La consultan barcos, Vuelo, Tránsito Mundial y Diario.
5. **Misión de la isla.** Cuenta las especies atrapadas de la Pokédex de Sinnoh, también las anteriores. Al llegar al número pedido, Israel presenta a Serbal.
6. **Barco a Pueblo Arena.** En la base, el barco de `FightArea` va a Ciudad Puntaneva. Se cambia el destino, porque llegar allí rompe el orden de los gimnasios.
7. **Viajes normales.** Después de la primera llegada se usa el puerto de Ciudad Canal y se añade la puerta de Sinnoh en el Tránsito Mundial.

## 7. Contenido

### 7.1 Pokémon salvajes

Los Pokémon de la cuarta generación vuelven, en líneas generales, a los lugares donde salían en Diamante, Perla y Platino. La base trae dos juegos de tablas, y solo uno sirve.

| Tablas de la base (medido) | Mapas | Especies | De la quinta generación o posteriores |
| --- | --- | --- | --- |
| Principales | 130 | 143 | 0 |
| Las que acaban en `_PostGame` | 123 | 434 | 170 |

**Cómo se hacen**

1. Partir de las tablas principales y descartar las `_PostGame`. En ellas están también los Prinplup, Empoleon y Shieldon salvajes.
2. Comparar cada zona con las de Platino, que se pueden consultar en el proyecto [pokeplatinum](https://github.com/pret/pokeplatinum). Esta comparación no está hecha.
3. Añadir lo que falta. Drifloon, Glameow, Stunky, Cherubi y Carnivine no salen en ninguna tabla. Burmy y Combee solo salen en los árboles de miel.
4. Ajustar los niveles con `src/wild_scaling.c`.
5. Pasar `test/overworld/AuditGenerationCap.py` al cerrar cada zona. Los equipos de los entrenadores y los regalos tampoco pasan de la cuarta generación.

**Qué cambia en las otras regiones**

Hoy salen 33 especies de la cuarta generación en estado salvaje. Seis están en Regio: los tres iniciales, Gible, Gabite y Garchomp. Las otras 27 ocupan sitios prestados en Hoenn, Kanto y Johto. Por ejemplo, Starly sale en la Ruta 29 y Shinx en la Ruta 110.

- Esas 27 dejan sus sitios prestados en la misma versión en que llega Sinnoh, y sus huecos se rellenan con especies propias de cada ruta.
- Los Pokémon que el jugador ya tenga no cambian.
- Riolu, Spiritomb, Cranidos y Shieldon no eran salvajes en los juegos originales. Necesitan otra vía, como un huevo, un encuentro especial o fósiles. Si los fósiles dependieran solo de las minas, la fase 5 dejaría de ser opcional.
- `AuditPokedex.py` debe confirmar que la Pokédex se sigue completando.

### 7.2 Pokédex de Sinnoh

El orden en `include/constants/pokedex.h` sigue las 204 filas de [la tabla de CX-4](sinnoh/pokedex.tsv). Los índices válidos son 1–204. `SinnohToNationalOrder` y `NationalToSinnohOrder` devuelven cero para una entrada ausente. La comprobación de ida y vuelta usa una lista independiente de números nacionales en `test/sinnoh_dex.c`.

`GetSinnohPokedexCount` lee las marcas nacionales de vistos o capturados, incluidas las anteriores al viaje. `GetRequiredSinnohPokedexCount` descuenta a Manaphy si consta en la partida. `HasAllSinnohMons` exige las 203 capturas obligatorias. No se activa la especie, no se registra un modo de pantalla y no se fija el umbral de la misión de la isla.

### 7.3 Iniciales

Serbal ofrece Turtwig, Chimchar o Piplup en el laboratorio de Pueblo Arena. Después, los tres salen salvajes en los lagos, uno en cada lago.

| Lago | Inicial propuesto | Cuándo se llega |
| --- | --- | --- |
| Lago Veraz | Turtwig | Al principio, desde la Ruta 201 |
| Lago Valor | Chimchar | Hacia la mitad, cerca de Ciudad Rocavelo |
| Lago Agudeza | Piplup | Al final, junto a Ciudad Puntaneva |

- Los tres lagos tienen hierba en la base. La del Lago Agudeza no tiene tabla de Pokémon y hay que crearla.
- Probabilidad propuesta: 10 %, la que tiene cada inicial en la hierba de la Ruta 101 de Hoenn.

**Regio.** Se quitan los doce iniciales de su hierba. Los otros nueve ya salen salvajes en su región: los de Hoenn en la Ruta 101, los de Kanto en la Ruta 1 y los de Johto en la Ruta 29. No se pierde ninguno.

- Los de Sinnoh se quitan en la versión 2.5, la misma que añade Sinnoh. Hasta entonces la isla es el único sitio donde salen, y sin ellos la Pokédex no se puede completar.
- Su sitio en la pradera lo ocupan los Pokémon de las cavernas, que rotan.
- Al surfear y al pescar no cambia nada.
- Hay que cambiar `src/data/wild_encounters.json`, `ChooseWildMonIndex_Land` y `VerifyPrivateIsland.py`. También hay que anotar en `DECISIONS.md` que esta decisión sustituye a la del 25 de diciembre de 2026.

**Rotación en la isla**

| Zona | Qué sale |
| --- | --- |
| Pradera | De lunes a sábado, dos de las cinco familias de las cavernas: Beldum, Bagon, Gible, Vibrava y Altaria. El domingo, ninguna |
| Cavernas | Las otras tres familias. El domingo, las cinco |
| Hierba del fondo al bucear | Dratini, Dragonair, Kingdra y Beldum. Son los que encajan bajo el agua |

- La rotación es continua: cada día entra una familia y sale otra. El lunes sigue donde quedó el sábado, así que las parejas no caen siempre en el mismo día de la semana.
- El domingo es el del juego, el que se ve en el menú de guardar. Una semana del juego son tres horas y media jugadas. Se calcula con `GetDayOfWeek()` y `AdventuraTime_GetDay()`. No ocupa espacio en la partida.
- `PrivateIsland_Underwater` ya tiene ocho casillas de hierba que admiten encuentros. Le falta la tabla de Pokémon.
- Se añade ese mapa a `PrivateIsland_IsWildArea`, para que también haya un solo Pokémon a la vista.
- Todo llega junto en la versión 2.5: Sinnoh, los iniciales en los lagos y la rotación. Así no se pierde ningún Pokémon por el camino.

### 7.4 Legendarios opcionales

Los legendarios de Sinnoh están apagados en `include/config/species_enabled.h`. Se activan solo las familias de esta tabla. La de Manaphy incluye a Phione.

| Pokémon | Mapa de la base | Estado en la base |
| --- | --- | --- |
| Regigigas | `SnowpointTemple_B5F` | Encuentro tras la Liga, a nivel 1 |
| Heatran | `StarkMountain_Room3` | Encuentro tras la Liga, a nivel 50 |
| Cresselia | `FullmoonIsland_Forest` | Encuentro tras la Liga |
| Darkrai | `NewmoonIsland_Forest` | Encuentro tras la Liga, a nivel 50 |
| Shaymin | `Route224` | Encuentro a nivel 30, con Oak y una losa |
| Manaphy y Phione | Ninguno | Hay que crear el encuentro |

Todos son opcionales y no cuentan para completar la Pokédex (propuesto). Sus textos no mencionan mitos.

### 7.5 Entrenadores y dificultad

- Los 526 entrenadores usan `src/trainer_scaling.c` y los salvajes, `src/wild_scaling.c`, con las reglas actuales de nivel, equipo y ataques.
- Los esbirros y altos mandos del Equipo Galaxia pasan a clases del Team Rocket, que ya tienen dificultad propia.
- El juego ya tiene gráficos de esbirros y jefes de Rocket, Aqua y Magma. Hay que crear al jefe nuevo.
- De los 167 dibujos de personajes que usa Sinnoh, 104 no están en el juego. Entre ellos, Israel, Jericor, Serbal, León y Maya. Se añaden al final de la lista.

### 7.6 Textos

**CX-23.** Los [siete TSV](sinnoh/textos/) conservan los identificadores y las 14.404 cadenas de los guiones de LiderMorti00, `762efac5eda195c59af3962cb39043c899720dc3`. Se cotejaron los 403 mapas. Hay etiquetas en 331 de ellos. El campo `ingles_base` reproduce la fuente, incluso en las filas que se descartan. Importar únicamente los campos `ingles` y `espanol` de las filas `listo`.

| Archivo | Listo | Guion | Quitar |
| --- | ---: | ---: | ---: |
| [Inicio](sinnoh/textos/inicio.tsv) | 172 | 219 | 4 |
| [Oeste](sinnoh/textos/oeste.tsv) | 787 | 222 | 42 |
| [Centro](sinnoh/textos/centro.tsv) | 598 | 74 | 55 |
| [Este](sinnoh/textos/este.tsv) | 719 | 190 | 74 |
| [Norte](sinnoh/textos/norte.tsv) | 187 | 14 | 1 |
| [Liga](sinnoh/textos/liga.tsv) | 184 | 22 | 0 |
| [Bahía Gresca](sinnoh/textos/batalla.tsv) | 478 | 84 | 4 |
| **Total** | **3.125** | **825** | **180** |

En cada zona se ejecutaron `check.py` y `widths.py` sobre el juego. Como los TSV aún no se cargan, se aplicaron además `Checker.problems` y `Layout.fits` a sus textos, con la ventana de mensaje de dos líneas y 208 píxeles, reservando 8 para la flecha. Pasaron 10.412 páginas entre los dos idiomas. Se cotejaron los códigos con la base. En `EternaCity_UndergroundManHouse_Text_Man` el último salto de la segunda página es `\l` en ambos idiomas porque el `\n` original escribiría fuera de la ventana. Las variables, las páginas y el resto de saltos coinciden.

En Bahía Gresca, el barco de Puerto Gresca va a Pueblo Arena y la puerta del norte da al Pokéathlon. Bomba Germen es un movimiento del tutor y conserva sus cuatro Partes Rojas y cuatro Verdes. Las escenas de la historia se dejan para CL-7. En CX-12 quedará comprobar los menús, las sustituciones de variables y las ventanas reales tras importar cada zona.

- La base tiene unos 425.000 caracteres de diálogo en inglés, antes de reescribir la historia.
- El castellano va en un archivo nuevo, `localization/es/sinnoh.tsv`.
- Después de cada zona se ejecutan `check.py` y `widths.py`, de `tools/localization/`.
- Los nombres de personajes, ciudades y objetos siguen los oficiales en español. Se añaden a `glossary.tsv`.

**Compilación de cierre de la ola 1B con CL-3.** GCC 14.2.1, sin mapas importados. Los TSV no se incorporan a las ROM. EWRAM 240.284 B e IWRAM 28.228 B en ambas. Frente a la compilación de CX-19 con A11 y A02, la integración de CL-3 añade 3.560 B en inglés, 3.528 B en español y 256 B de EWRAM. Los bloques CX no cambian el formato de guardado.

| ROM | Ocupación | SHA-256 |
| --- | ---: | --- |
| Inglés, `make modern -j8` | 23.060.632 B | `6d1c9fea3aefa21231f89b7ebedf8513e2f0e73eb3ad6d38a655bb2d4fbdcef1` |
| Español, `build_es.py --play` | 23.154.168 B | `fa7c6ade255d6dec5cc6c4c96a8e1217c5eca41b5dc10141c86096a3cdb7b9b7` |

### 7.7 Música

Faltan 32 canciones de Sinnoh. Las 47 de la carpeta original ocupan 342 KB. Hay que revisar su autoría antes de incluirlas.

### 7.8 Minas

- La Mina de Ciudad Pirita y el museo ya funcionan en la base. Isla Hierro solo necesita quitar al Equipo Galaxia de una sala.
- El minijuego se integró en el motor el 10 de noviembre de 2026 (83dc0468). El permiso para adaptarlo sigue sin comprobar. Véanse el [inventario de autoría](sinnoh/autoria.md) y los [borradores sin enviar](sinnoh/permisos.md).
- Se colocan paredes en la Mina de Ciudad Pirita y en Isla Hierro, con un límite diario.
- Se quitan las tablas de los premios, porque sus textos hablan de Arceus.

### 7.9 Pokéathlon

La Zona de Batalla tendrá su propio Pokéathlon con pruebas nuevas. Johto conserva Saltaobstáculos y Carrera Relevos.

En esas dos carreras cuenta sobre todo la Velocidad. Las pruebas de Sinnoh deberían dar valor a la Fortaleza, la Precisión y el Salto. La dificultad es una estimación a partir del código actual, `src/pokeathlon.c`, que mueve a tres corredores por calles.

| Prueba | Cómo se juega con botones | Estrellas | Dificultad |
| --- | --- | --- | --- |
| Rompelosas, de HeartGold y SoulSilver | Pulsar A cuando la barra llega al centro para romper más losas. 30 segundos | Fortaleza, Precisión y Resistencia | Baja. Una pantalla fija |
| Descenso Nevado, idea nueva | Bajar una pista y pasar entre banderas con arriba y abajo. A salta los montículos | Precisión, Velocidad y Salto | Baja. Aprovecha Carrera Relevos |
| Travesía, idea nueva | Nadar en la costa, bucear con A bajo los obstáculos y subir a respirar | Resistencia y Velocidad | Media. Aprovecha Carrera Relevos |
| Tira y Afloja, idea nueva | Pulsar L y R al ritmo para arrastrar al rival | Fortaleza y Resistencia | Baja. Una pantalla fija |
| Botaluces, de HeartGold y SoulSilver | Saltar en una cama elástica y apuntar a las luces | Salto, Precisión y Resistencia | Media. Movimiento nuevo |
| Atrapadiscos, de HeartGold y SoulSilver | Moverse por un muelle y saltar a por los discos | Velocidad, Salto y Fortaleza | Media. Movimiento libre |
| Fuera del ring, Nieve cruzada, Pisacírculos, Atrapabanderas y Metegoles | Varios Pokémon moviéndose y chocando a la vez | Varias | Alta. No se recomiendan |

**Elegidas por Franer el 29 de diciembre de 2026 y hechas:** Rompelosas y Descenso Nevado. Juntas dan valor a la Fortaleza, la Precisión y el Salto. Cómo se juegan y con qué números está en [POKEATHLON.md](POKEATHLON.md#el-pokéathlon-de-sinnoh).

- **Lugar:** el edificio al norte de la Zona de Combate, donde en los juegos originales está el Frente Batalla. Al fondo de la entrada está el vestíbulo, con los dos mostradores y la batidora, y por la escalera se sube a las gradas. A Hoenn se vuelve en barco.
- **Límite diario:** uno para las dos regiones, con `FLAG_DAILY_POKEATHLON_COMPETED`. Así no se duplica el premio, que llega a 30.000 al día.
- **Código:** `src/pokeathlon.c`, con las estrellas, los rivales, los premios y las apuestas de Johto.

## 8. Fases de desarrollo

Las fases dicen cuándo está terminada cada parte. El orden del trabajo y quién lo hace están en la parte 1.

### Fase 0. Preparar

- [ ] Cerrar las decisiones pendientes del apartado 10.
- [ ] Escribir el guion: comienzo, escenas del apartado 3.2, batallas y final.
- [ ] Pedir confirmación a LiderMorti y revisar la autoría de música y gráficos.
- [ ] Pedir permiso a los autores del minijuego de minas.
- [ ] Cambiar la norma de «tres regiones» (bloque CX-1).

**Termina cuando** Franer aprueba el guion y no queda ninguna decisión que bloquee la fase 1.

### Fase 1. Prueba pequeña

- [x] Crear los bancos de identificadores y `SinnohSave`, sin contenido.
- [x] Subir el formato de guardado a la versión 17.
- [ ] Escribir el programa que cambia los identificadores de la base por los propios.
- [ ] Traer de Pueblo Hojaverde a Ciudad Jubileo, sus gráficos y sus interiores.
- [ ] Quitar la caseta de la Ruta 218 en Ciudad Jubileo.
- [ ] Probar la ROM con una copia de la partida real de Franer.

**Termina cuando** la partida real carga sin cambios, se recorre la zona en los dos sentidos y Hoenn, Kanto y Johto siguen pasando sus pruebas.

### Fase 2. Mapas

- [ ] Traer el resto por zonas: oeste, centro, este, norte, Liga y Zona de Batalla.
- [ ] Dejar fuera los 16 mapas del apartado 6.1 y cerrar sus entradas.
- [ ] Quitar las otras 13 casetas.
- [ ] Usar las tablas principales de Pokémon salvajes, completarlas según Platino y descartar las posteriores a la Liga.
- [ ] Barcos del Frente Batalla de Hoenn a la Zona de Batalla y de esta a Pueblo Arena.
- [ ] Añadir la música revisada.

**Termina cuando** se puede recorrer toda la región sin quedarse atrapado y ninguna prueba encuentra especies fuera de límite.

### Fase 3. Historia y textos

- [ ] Montar el comienzo: Torre Batalla, Israel, Jericor, misión, Serbal y laboratorio.
- [ ] Sustituir las escenas del apartado 3.2 y conservar lo que abre cada una.
- [ ] Quitar todos los textos sobre los siete excluidos y los mitos.
- [ ] Traducir los diálogos por zonas.

**Termina cuando** la historia se completa del Frente Batalla a la Liga sin ayudas de prueba.

### Fase 4. Sistemas

- [ ] Viajes, Vuelo, centros, equipo de la región y mapa.
- [ ] Medallas, Liga, Campeón, Ficha y Diario.
- [ ] Pokédex de Sinnoh, iniciales y legendarios opcionales.
- [ ] Dificultad, revanchas, bayas, árboles y rocas.
- [ ] Batallas por las instalaciones.
- [x] Copa de Sinnoh.
- [ ] Iniciales en los lagos, rotación en Regio y huecos de la cuarta generación rellenados en las otras regiones.
- [x] Pokéathlon de la Zona de Batalla.

**Termina cuando** cada sistema de la lista funciona en las cuatro regiones y se conserva al guardar.

### Fase 5. Minas

- [ ] Adaptar el minijuego, si hay permiso.
- [ ] Colocar las paredes y el límite diario.
- [ ] Quitar las tablas y revisar los premios.

**Termina cuando** se puede picar, guardar y volver al día siguiente. Esta fase es opcional y no retrasa la entrega.

### Fase 6. Pruebas y entrega

- [ ] Pasar todas las pruebas del apartado 9.
- [ ] Jugar la región entera en la ROM en español.
- [ ] Actualizar créditos, registro de cambios y documentos del proyecto.
- [ ] Publicar el parche, nunca la ROM ni partidas.

**Termina cuando** Franer da el visto bueno a la versión candidata.

## 9. Pruebas

Cada cambio compila y pasa las pruebas de su zona antes de seguir. Al cerrar una fase se pasan todas.

| Qué se comprueba | Herramienta | Estado |
| --- | --- | --- |
| Compilación normal | `make modern -j8` desde `game/` | Existe. ROM inglesa compilada |
| ROM en español para jugar | `tools/localization/build_es.py --play` | Existe. ROM española compilada |
| Exclusión de las siete familias | `tools/verify_arceus_exclusion.py`, también con `--es` | Ampliada. 27 registros vacíos, sin referencias en los datos y textos comprobados |
| Límite de cuarta generación | `AuditGenerationCap.py` | Existe. 558 identificadores y 486 números nacionales en ambas ROM |
| Salvajes de Sinnoh frente a Platino | `VerifySinnohEncounters.py` | Existe. 125 tablas y 61 rotaciones. Seis mapas de referencia no están en esta versión. Compara especies e intervalos por método, sin deducir probabilidades |
| Pokédex completable | `AuditPokedex.py --require-complete` | Incluye Sinnoh. 475/475 obligatorios en ambas ROM |
| Legendarios | `AuditLegends.py --check` | Incluye los seis opcionales. 79 guiones de encuentros, sin pistas pendientes |
| Eventos, guiones y marcas de ocultar | `ValidateMapEvents.py`, `ValidateScripts.py`, `AuditHideFlags.py` | Existen. Sin referencias cruzadas injustificadas ni hallazgos nuevos de ocultación |
| Zonas accesibles y sin encierros | `ValidateReachability.py`, `ValidateZoneStructure.py`, `SinnohWalk.lua` | El censo separa los 370 mapas de Sinnoh. En todo el juego, 3299 objetivos accesibles y 107 en mapas que cambian durante el juego. Ninguno clasificado como inaccesible. Recorrido de puertas en CL-5 y CL-6 |
| Gráficos de mapas | `ValidateTilesetPalettes.py`, `ValidateMetatileBounds.py` | Existen. Se mantienen 309 referencias conocidas a metatiles vacíos en 28 diseños. Revisión visual general en CL-11 |
| Mapa y Diario | `ValidateRegionMap.py`, `story-progress/run.py`, `SinnohRegionMap.lua` | 83 secciones de Sinnoh sin discrepancias. Diario 2033 comprobaciones y 216 objetivos. Carteles y PokéNav 17/17 por idioma |
| Centros y Vuelo | `ValidateRegionalCenters.py`, `test/regional_centers.c`, `SinnohFly.lua`, `AdventuraFlyDestinations.lua` | 66 centros, 18 en Sinnoh. Se comprueba el camino al mostrador incluso con el informante. Visitas 40/40 y Vuelo 95/95 por idioma, incluido el acceso sur de la Liga |
| Viajes y vuelta a Hoenn | `SinnohEntry.lua`, `test/sinnoh_entry.c`, `test/regional_travel.c`, `test/region_switch.c` | Existen. Entrada, desbloqueo, barcos y regreso 27/27 por idioma. Tránsito Mundial y último centro regional comprobados en C |
| Ancho de textos | `ValidateTextWidth.py`, `tools/localization/widths.py` | Existen. Sin desbordamientos nuevos |
| Identificadores compartidos con Hoenn | `tools/sinnoh/check_ids.py`, `ValidateMapEvents.py`, `SinnohPersistence.lua` | Existen. 370 mapas sin errores. Tras ganar y recargar se conservan los bancos de entrenadores, obstáculos y bayas de Hoenn |
| Paso de guardado de 16 a 17 | `VerifySinnohMigration.py`, `SavePatch.py`, `SinnohMigration.lua`, `RefuseAdventuraSave.lua`, `test/save.c` | Existe. Dos guardados con reinicio, comparación de ambas ranuras y rechazo desde v16 sin escribir. Progreso de Sinnoh tras guardar y recargar en `SinnohPersistence.lua`, 23/23 por idioma |
| Ciclo de batallas | `test/sinnoh_sites.c`, `SinnohSites.lua`, `ValidateRegionalCenters.py` | Existen. Simulación de 700 días para las frecuencias y las recompensas. La parte 8 repite el resultado desde el guardado y avanza 700 días sin premios, 7/7 por idioma. Los combatientes se limitan a cuatro edificios opcionales |
| Revanchas | `test/rematch_badges.c`, `VsSeekerRematch.lua` | Existen. Los casos `sinnoh`, `sinnohTeam` y `kanto` distinguen el equipo original, el de revancha y la regresión de Kanto |
| Copa de Sinnoh | `test/competition.c`, `VerifyRegionalCatalogs.py`, `RegionalTournaments.lua` | Existen. Cuadro de ocho, tres rondas, reanudación, banco lleno y premio único. Regresión de las otras cuatro copas en CX-16 |
| Campaña completa | `SinnohCampaign.lua`, con el camino que busca `tools/sinnoh/camino.py`, y las pruebas por acto `SinnohStory.lua` a `SinnohStory4.lua` | Existe. 103/103 seguidas por idioma, con los combates dados por ganados |
| Pokéathlon de Sinnoh | `SinnohPokeathlon.lua`, `test/pokeathlon.c` | Existen en CL-9. Premios, límite diario y apuestas quedan fuera del encargo de CX-17B |

Las pruebas sin ruta están en `game/test/overworld/` y las de Lua en su subdirectorio `lua/`. [Comandos, versiones y huellas de las ROM](BUILD.md#ola-3b-de-sinnoh).

**Casos obligatorios de la partida guardada**

1. Una partida de la versión 16 carga con equipo, cajas, bolsa, dinero, medallas y Pokédex iguales.
2. Sinnoh empieza a cero en esa partida.
3. El progreso de Sinnoh se conserva después de guardar, apagar y cargar.
4. Vencer a un entrenador de Sinnoh no cambia ninguna marca de Hoenn.
5. Una ROM anterior avisa de que la partida es más nueva y no la borra.

**Casos obligatorios del ciclo**

1. Con el jugador ausente, el Team Rocket gana cerca del 70 % ante un equipo y cerca del 40 % ante los dos.
2. El resultado no cambia al guardar y volver a cargar.
3. Dejar pasar muchos días del juego no da premios repetidos ni bloquea un lugar.
4. Ninguna ocupación cierra un gimnasio, un centro o un paso necesario.

## 10. Riesgos y decisiones pendientes

### 10.1 Decisiones pendientes

Ninguna impide empezar la fase 0. La primera debe cerrarse antes de escribir el guion. El número de especies de la misión se elige al probar la isla.

| Pendiente | Propuesta |
| --- | --- |
| Victorias en la Torre Batalla antes de Israel | Seis seguidas, e Israel es la séptima |
| Especies que pide la misión de la isla | Empezar las pruebas con unas 30, contando las ya atrapadas |
| Si Sinnoh pide las 107 capturas de Hoenn del viaje internacional | No. Basta con ser Campeón de Hoenn |
| Premio por ayudar en las batallas | Dinero, un Huevo variocolor al azar y tres Pokécubos raros por victoria |
| Cada cuánto ayudan Aqua, Magma o los dos | Lo indicado en el apartado 4 |
| Quitar también las cuatro casetas fáciles del juego actual (Trigal con 35, Caoba con 43, Malva con 31 y Ruta 22 con 23) | Decidirlo después de la fase 1 |
| Qué pruebas tiene el Pokéathlon de Sinnoh | Rompelosas y Descenso Nevado. Johto conserva las dos suyas |
| Qué inicial sale en cada lago | Turtwig en el Veraz, Chimchar en el Valor y Piplup en el Agudeza |

### 10.2 Riesgos

| Riesgo | Cómo se reduce |
| --- | --- |
| Un identificador compartido daña el progreso de Hoenn | Nombres propios desde la fase 1 y prueba automática |
| La historia se bloquea al quitar una escena | Conservar lo que abre cada escena, según el apartado 3.2 |
| Una partida pasada a la versión nueva no vuelve a la anterior | Aviso claro y copia del `.sav` antes de actualizar |
| Fallos propios de la base, cuyo autor avisa de que los eventos son básicos | Prueba por zonas y partida completa en la fase 6 |
| Diferencias entre las versiones 1.17.0 y 1.16.4 | Traer mapas y datos, y adaptar el código a mano |
| Solo quedan tres grupos de mapas libres | Juntar interiores pequeños |
| La memoria EWRAM ya está al 91 % | Medirla en cada fase |
| Falta un permiso de música, gráficos o minijuego | Sustituir ese elemento o dejarlo fuera |

## 11. Créditos y fuentes

El autor de la base solo pide que se le cite. Su repositorio no incluye un archivo de licencia, así que conviene pedirle confirmación por escrito.

- **Base de Sinnoh:** LiderMorti, [hilo de PokéCommunity](https://www.pokecommunity.com/threads/sinnoh-pokeemerald-expansion.535472/) y [repositorio](https://github.com/LiderMorti00/sinnoh-pokeemerald-expansion).
- **Motor:** pokeemerald-expansion, de RHH, [repositorio](https://github.com/rh-hideout/pokeemerald-expansion).
- **Minijuego de minas:** [guía](https://github.com/volromhacking/pokeemerald-expansion/wiki/Mining-Minigame) y [propuesta 6692](https://github.com/rh-hideout/pokeemerald-expansion/pull/6692).
- **Nombres en español:** WikiDex, [Israel](https://www.wikidex.net/wiki/Israel), [León](https://www.wikidex.net/wiki/León) y [Pokédex de Sinnoh](https://www.wikidex.net/wiki/Pok%C3%A9dex_de_Sinnoh).
- **Medidas:** hechas sobre Adventura Mundi `ecb5a409` y la base `762efac5`. Los datos marcados como estimados se vuelven a medir en la fase 1.
