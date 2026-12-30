## 2.6 · Ataques propios para rivales y salvajes

Los Pokémon de los entrenadores ya no llevan movimientos de tutor. Del nivel 50 en adelante, el 53 % llevaba Doble Filo; ahora, el 3 %, y solo si son de tipo Normal. Eligen entre lo que su línea aprende por nivel, sus movimientos huevo y las MT de su propio tipo, y cambian de un combate a otro. Los salvajes, que llevaban siempre los cuatro últimos de su nivel, combinan ahora todos los que su línea ha aprendido. [Informe](DIFICULTAD.md#ataques-propios-en-la-26)

## 2.6 · Más movimientos de tutor

La página de tutor del menú de recordar movimientos pasa de 34 a 373: todos los de las cuatro primeras generaciones que no enseña ninguna MT ni MO y que el Pokémon o sus preevoluciones pueden aprender. Cada uno se desbloquea al nivel medio al que se aprende por nivel, también los que ya estaban. Los tutores del mapa no cambian y los rivales no usan los nuevos. [Informe](TUTORES.md)

## 2.5 · Entrenadores iguales en el mapa y en combate

Franer vio que la Ornitóloga del puente de la Ruta 225 era un chico moreno en el mapa y una Ranger en el combate. Se han cotejado todos los entrenadores de Sinnoh:

- **En combate:** 25 clases que usaban dibujos prestados llevan ya su figura de Pokémon Platino, y la reportera y el cámara del restaurante, la suya.
- **En el mapa:** cambian de miniatura los niños ninja, los veteranos, tres médiums, dos aromaterapeutas, tres colegiales, dos Niñas Pokémon, una pareja y el detective. En el Prado Aromaflor, los dos reclutas estaban al revés.
- **En español:** las mujeres salen como «Ornitóloga» y «Esquiadora».

## 2.5 · Los personajes ya no desaparecen junto a los barcos

En Puerto Gresca, al subir del muelle hacia la Ruta 225, los personajes y el Pokémon acompañante desaparecían durante unos fotogramas. Cada barco se dibuja con 15 piezas y entre todos agotaban las 64 plazas de dibujo del campo. Ahora las piezas que quedan fuera de la pantalla no gastan plaza, y el campo usa las 128 de la consola. Vale para todos los puertos y todas las regiones. Lo comprueba `SinnohHarbour.lua`.

En las cuatro pruebas del Pokéathlon, al cambiar de Pokémon ya no se ve durante un fotograma el anterior con los colores del nuevo.

## 2.5 · Mapa de Sinnoh redibujado

El mapa de la región usa ahora el estilo de los de Hoenn, Kanto y Johto en el PokéNav, los carteles, Vuelo y la Pokédex. Tiene costas naturales, nieve en el norte, el Monte Corona como una cordillera continua y las cuevas y otros sitios en marrón. Se han corregido los caminos que salían cortados o mal unidos. Las casillas, los nombres y los destinos no cambian. Lo dibuja `tools/sinnoh/mapa_region.py`.

## 2.5 · Pokéathlon: controles que responden

En las cuatro pruebas, las de Johto y las de Sinnoh, el juego ya no pierde las pulsaciones hechas un poco antes o un poco después de tiempo, y también se cambia de fila durante el salto. [Detalle](POKEATHLON.md#controles).

## 2.5 · Los personajes de Sinnoh, con su propio retrato

El Alto Mando, Cintia, los ocho líderes de gimnasio, Israel, Maya, León, Bulgur, Quinoa, Malta, Sémola y Maiza ya salen en combate con su figura de Pokémon Platino. Hasta ahora usaban dibujos de otros entrenadores.

Bulgur, Malta, Quinoa, Sémola y Maiza salían con el nombre inglés en los combates de la Zona de Batalla. Ya llevan el español, y las tres chicas salen como «Entrenadora».

## 2.5 · Las flores rojas de Sinnoh

Las flores rojas del Prado Aromaflor, la Ruta 224 y otros 19 mapas de Sinnoh se convertían en las de Hoenn al entrar. Ahora se quedan como están dibujadas y se mecen con el viento.

## 2.5 · Edificios con colores más naturales

Los edificios rosas pasan a tonos teja y los morados a gris pizarra en Hoenn, Kanto, Johto y Sinnoh, de día y de noche. Son 35 mapas, entre ellos Ciudad Malvalona, Plateada, Azafrán, Malva, Trigal, Pirita, Jubileo y Rocavelo. Los cerezos y las flores siguen rosas, y los Centros Pokémon no cambian.

El PokéNav dice ya en español «Mapa de Sinnoh», «Vista completa» y «Vista parcial».

## 2.5 · Sinnoh: la historia, jugada de principio a fin

Una partida automática recorre Sinnoh entera andando, de la invitación en la Torre Batalla a la Montaña Dura, y guarda y continúa entre capítulos. Con ella se han corregido estos sitios:

- **Liga Pokémon:** ya se puede subir a la entrada.
- **Lago Valor:** Aquiles y los reclutas ya no cierran el paso.
- **Gimnasio de Ciudad Pradera:** un entrenador ya no ocupa la pasarela que lleva a Mananti.
- **Isla Hierro y Torre Perdida:** se puede llegar a todos los objetos y entrenadores, también a la MT27.
- **Ciudad Rocavelo:** la vecina que vigilaba el almacén dice otra cosa cuando el Team Rocket se va.

No cambia el guardado.

## 2.5 · Sinnoh: mapa de la región, Vuelo, Copa y revanchas

- **Mapa:** Sinnoh tiene su mapa en el PokéNav, en los carteles de las ciudades y en la Pokédex.
- **Vuelo:** lleva a los 18 pueblos y ciudades de Sinnoh que ya se hayan visitado.
- **Copa de Sinnoh:** se juega en el Centro Pokémon de la entrada a la Liga, después de ganarla. Son tres rondas, y entre los trece posibles rivales están los líderes, el Alto Mando y Cintia.
- **Revanchas:** 78 entrenadores de ruta llevan mejores equipos al retarlos de nuevo con el Buscapelea a partir de 3, 5 y 7 medallas de Sinnoh.

No cambia el guardado.

## 2.5 · Pokéathlon de Sinnoh: Rompelosas y Descenso Nevado

El edificio al norte de la Zona de Combate abre su Pokéathlon, con las dos pruebas que eligió Franer. En Rompelosas hay que golpear cuando la aguja pasa por el centro, y en Descenso Nevado, pasar entre las banderas y saltar los montículos. Hay mostradores, gradas con apuestas, batidora y gente nueva. Se compite una vez al día entre Johto y Sinnoh. No cambia el guardado. [Informe](POKEATHLON.md#el-pokéathlon-de-sinnoh).

## 2.5 · Personajes rediseñados

- **Team Rocket:** Celia, Juan, Óscar y Sara dejan de ser los de Johto con otros colores. Tienen diseño nuevo en el combate y en el mapa, con el estilo de los juegos oficiales. Celia lleva melena roja larga, chaqueta gris verdosa, cuello alto y botas malva, según un diseño de Franer. Juan va de frac abrochado, con capa y pajarita. Óscar es bajo, algo gordo, con sombrero, chaleco y bastón. Sara lleva coleta rubia, chaqueta y botas rojas, top negro corto con la R y vaqueros metidos en las botas, y masca chicle.
- **Aliados de espaldas:** León, Maya, Bulgur y Quinoa usan su dibujo de Pokémon Platino, y Lance el de HeartGold y SoulSilver, adaptados al tamaño de este juego. Aquiles y Magno llevan de espaldas el mismo peinado y la misma ropa que en su dibujo de frente: Aquiles, el pañuelo anudado, la barba y el cuello levantado; Magno, el pelo hacia atrás, el cuello alto y el abrigo de dos colores, según un dibujo de Franer.

No cambia el guardado. [Procedencia](sinnoh/autoria.md#personajes-de-combate)

## 2.5 · Combates dobles: tres Pokémon por entrenador y aliados de espaldas

En todos los combates con dos entrenadores en un bando, cada uno lleva como mucho tres Pokémon, los tres últimos de su equipo, y al jugador solo le acompañan los que elige. Antes algunos jefes sacaban cinco o seis, y el jugador podía seguir usando el equipo entero. Aquiles, Magno, Lance, León, Maya, Bulgur y Quinoa salen ahora de espaldas, mirando a los rivales. No cambia el guardado.

## 2.5 · La hierba alta deja ver al personaje

En la hierba alta de Hoenn y de Sinnoh solo asomaba la gorra. Ahora se ve al personaje, y al Pokémon que lo sigue, hasta el pecho. No cambia el guardado.

## 2.5 · Sinnoh: batallas por las instalaciones

Terminada la historia de Sinnoh, el Team Rocket disputa con Aqua y Magma el Valle Eólico, el edificio de Ciudad Vetusta y el almacén y la sede de Ciudad Rocavelo. Hay una batalla cada dos días de juego. Aquiles y Magno avisan por el PokéNav en cualquier región, y una persona en cada Centro Pokémon cuenta quién manda en cada sitio. Se puede luchar en solitario, junto a uno de ellos o junto al cónyuge, que además cura tres veces por misión. Cada victoria da 13.000 ₽, un Huevo variocolor de cualquier Pokémon del juego, que se abre a los 1.000 pasos, y tres Pokécubos raros. Israel espera cada semana una revancha en Puerto Gresca. El resumen de los Huevos de 1.000 pasos muestra ahora los que faltan de verdad. También se pueden terminar ya dos encuentros que se quedaban a medias: Maiza sale de la Cueva Extravío y Quinoa lucha junto al jugador en Isla Hierro contra dos reclutas del Team Rocket antes de darle su Huevo. Los cinco compañeros hablan con más madurez en el Café Revancha. No cambia el guardado. [Reglas](SINNOH.md)

## 2.5 · Sinnoh: la Liga, la Montaña Dura y el Diario

Montado el final de la historia, según el guion aprobado: Israel ante la Calle Victoria, Sémola dentro de ella, el combate con Cintia, el Hall de la Fama con Serbal, la fiesta de Jericor en Puerto Gresca y la Montaña Dura, con tres combates dobles junto a Aquiles, Magno y el cónyuge, o Bulgur si no lo hay. Perder en la Liga de Sinnoh obliga a empezarla de nuevo, como en las demás. El Diario de Historia muestra la cuarta región con 45 pasos. Los esbirros del Monte Corona, Quinoa y el abuelo de la Ruta 228 tienen frases nuevas, y ya no queda ningún texto de Sinnoh en inglés en la ROM española. No cambia el guardado. [Guía y valores de la historia](SINNOH.md)

## 2.5 · Sinnoh: tercer acto de la historia

Montadas las escenas de la biblioteca de Ciudad Canal a la sede del Team Rocket en Ciudad Rocavelo, según el guion aprobado: la reunión con Serbal, los tres lagos en cualquier orden, la llave que pierde María, el discurso de Óscar, los combates con Juan, Celia y Óscar, y la antena que apagan Manu y María. El Lago Valor ya no se seca ni hay explosión. Las frases de Óscar dependen de si el Team Rocket ha caído en Kanto y en Johto. Vencido Óscar se abre el paso a Ciudad Marina. No cambia el guardado. [Guía y valores de la historia](SINNOH.md)

## 2.5 · Sinnoh: segundo acto de la historia

Montadas las escenas de la Ruta 203 a Ciudad Canal, según el guion aprobado: los tres combates con Israel, la central del Valle Eólico con Aquiles, el Bosque Vetusto con Malta, el edificio de Ciudad Vetusta con Magno, el encuentro con Óscar en el Monte Corona, la maleta de Maya en Ciudad Rocavelo, el Gran Pantano, la poción de Cintia y la antena de Pueblo Caelestis. Los discos de Gigaimpacto y Danza Espada se reciben en la historia y ya no se canjean en el casino. La Poción Secreta de Johto y la de Sinnoh no se estorban. No cambia el guardado. [Guía y valores de la historia](SINNOH.md)

## 2.5 · Maya y León, en los encuentros

Al conocerlos en el laboratorio de Pueblo Arena, Maya (con jugador chico) o León (con jugadora chica) se suma a los encuentros con los ayudantes, y se le puede dar la Pulsera Gemela. En el Lago Veraz no hay encuentros mientras lo ocupa el Team Rocket. No cambia el guardado. [Informe](AYUDANTES.md#más-encuentros-y-diálogos-en-la-25)

## 2.5 · Sinnoh: primer acto de la historia

Montadas las escenas del comienzo, según el guion aprobado: el combate con Israel en la Torre Batalla, la bienvenida de Jericor y su encargo en Puerto Gresca, el laboratorio de Serbal en Pueblo Arena con la elección del inicial, el combate doble con León o Maya en Ciudad Jubileo y la despedida de Israel. No cambia el guardado. [Guía y valores de la historia](SINNOH.md)

## 2.5 · Diálogos de romance más maduros

Se han reescrito 643 diálogos de amistad, noviazgo y matrimonio, en español y en inglés, para que los personajes hablen con más inteligencia y menos gritos, sin perder el humor. Cambian sobre todo Maya, León, Aura y Lira. No cambian las condiciones, los encuentros ni el guardado. [Informe](AYUDANTES.md#más-encuentros-y-diálogos-en-la-25)

## 2.5 · Oratorio en la parcela de Regio

A la izquierda de la parcela, al lado contrario del pozo, hay un pequeño oratorio con la imagen de la Virgen del Carmelo, vestida de azul y con el Niño en brazos. Tiene velas, que de noche se ven encendidas, y un texto al mirarlo. No cambia el guardado. [Informe y pruebas](ISLA_PRIVADA.md#oratorio)

## 2.5 · Colores de los árboles de bayas

Los árboles de bayas de Hoenn, Kanto y Johto vuelven a tener sus colores. Desde que entraron los mapas de Sinnoh, 123 árboles salían pintados con los colores de personajes de allí, porque el juego elegía la paleta por su posición en la tabla. Ahora la busca por su etiqueta, en `SetBerryTreeGraphicsById`. No afectaba a la v2.4 ni al huerto de Regio. No cambia el guardado.

## 2.5 · Obediencia desde la primera charla con el padre

Todos los Pokémon obedecen siempre hasta que el jugador habla por primera vez con su padre en el Gimnasio de Ciudad Petalia. Desde entonces obedecen según su amistad, igual que en la v2.4. [Informe y pruebas](OBEDIENCIA.md)

## 2.5 · Más encuentros y diálogos con los ayudantes

Los ayudantes aparecen cada 1 a 3 días del juego y en nueve lugares más de Hoenn, Kanto y Johto, y en otros seis de Sinnoh. En Regio, la pareja pasa de seis sitios a doce, con la playa, la cima, el huerto, el comedor, el sofá y el dormitorio. Cada uno tiene el triple de conversaciones de amistad, de pareja y de casados, que no se repiten hasta haberlas oído todas, y frases para la noche, la lluvia y la vuelta de un viaje. Lo que hace falta para la pulsera, el atardecer y la boda no cambia. «censurada» habla ya con su propia voz. [Informe](AYUDANTES.md#más-encuentros-y-diálogos-en-la-25)

## 2.5 · Regio: desniveles, casa y barco

La isla queda en alto y solo se entra al mar por la playa del sur. La casa tiene siete estancias: planta baja, pasillo, dormitorio principal con baño, habitaciones de niños, niñas e invitados y baño común, con muro y árboles alrededor. En el embarcadero hay un barco blanco propio que lleva gratis a los puertos visitados. Al salir surfeando entre las boyas se pregunta adónde ir. Regio aparece en el mapa de Vuelo tras la primera visita. No cambia el formato de guardado. [Informe y pruebas](ISLA_PRIVADA.md#versión-25-desniveles-casa-de-siete-estancias-y-barco)

## 2.5 · Regalos y Pokémon fijos de la versión con nombre propio

La chica llamada «censurada» recibe al principio un Lapras, la Piedra Lunar, 15 Poké Balls en lugar de 5 y las MT de Terremoto, Rayo Hielo y Pulso Umbrío. Tras la Medalla Dinamo, el rival llama para verse en el Museo Oceánico y regala un Riolu, o un Latias si el jugador es el chico llamado «censurado». Desde el segundo combate, el rival lleva dos Pokémon fijos: Latias y Lapras, o Latios y Latias. La MT51, Pulso Umbrío, es nueva. [Informe y pruebas](REGALOS_Y_EQUIPOS.md).

## 2.5 · Tipo en los combates y pista del Pokéathlon

Aspecto aprobado por Franer. Al elegir un ataque, los iconos de tipo ya no quedan detrás de la barra del Pokémon: van en la línea del nombre, pegados al nivel. Además se ven enteros. Frente a la Carpa Pokéathlon, las tres calles de la entrada quedan centradas con la puerta. No cambia el guardado. [Informe y pruebas](TIPO_Y_PISTA.md)

## 2.5 — Bicicletas

- **Desasignar:** «Desasignar» quita la bici de todas las direcciones de SELECT. Antes solo quitaba la primera, y la bici seguía asignada si ocupaba dos. Eso pasaba al cambiar de bici en Malvalona con las dos asignadas, y el cambio ya no deja repetida la nueva. La opción se llamaba «Anular».
- **Bici Negra:** `ITEM_BLACK_BIKE` (895), con dibujo propio en las nueve apariencias. La regala el personal de las tiendas de Malvalona, Trigal y Celeste a quien ya tiene una bici suya, una sola vez. Corre y hace las mismas maniobras que las demás, y vale para el Camino de Bicis.
- **Guardado:** no cambia el formato. `FLAG_BLACK_BIKE` (0x37, antes sin usar) recuerda si la última bici usada fue la negra. Los nueve gráficos nuevos van al final de su lista.
- **Pruebas:** `BikeRegister` da 21 de 24 antes del arreglo y 32 de 32 después. `BlackBike` pasa con las nueve apariencias en la ROM inglesa y con una en la española. También pasan `BikeShopsAcrossRegions`, `CyclingRoadAnyBike` y `SelectWheelStaleSlot`. Falta la prueba de Franer en su partida.

## 2.5 · Ari, Regio, experiencia y niveles salvajes

Se corrige la presentación de Ari para Franer y se adopta el nombre Regio en ambos idiomas. En Regio transcurren al menos ocho segundos de campo entre apariciones visibles. Los salvajes dan el 10 % de la EXP original, los entrenadores el 20 % y los líderes, Ligas, rivales y jefes el 30 % (antes 30, 45 y 65 %). Los encuentros escalables admiten hasta ±30 niveles con los límites de las etapas no finales intactos. [Informe y pruebas](AJUSTES_2_5.md).

## Sinnoh: espacio propio en la partida (versión 2.5)

Sinnoh tiene sus propias marcas, variables y entrenadores, separados de los de Hoenn, Kanto y Johto. Todavía no hay nada nuevo que ver en el juego. Está en la rama `sinnoh-2.5`. [Guía](SINNOH.md)

## Boda con cualquier ayudante

Quien complete el recorrido romántico puede casarse con su pareja, con cualquier nombre de jugador y con cualquiera de los seis ayudantes: Aura, Hoja, Lira, Bruno, Rojo o Eco. Cada uno pide matrimonio a su manera y tiene sus votos, sus diálogos de casados y su traje. El jugador va vestido según su aspecto. La boda de «censurado» y «censurada» no cambia. Es posterior a la v2.4. [Informe](AYUDANTES.md#boda-con-cualquier-ayudante)

## Pokéathlon en la Ruta 35

Al oeste de la Ruta 35 está la Carpa Pokéathlon, con dos carreras: Saltaobstáculos y Carrera Relevos. Se compite una vez al día, con cuota y premio, y se entrena gratis. Correr sube la amistad, y los Pokécubos mejoran las estrellas de cada Pokémon. Arriba, desde las gradas, se apuesta por un Pokémon o un equipo y se ve la carrera. Los Pokémon ya no dejan de comer Pokécubos, tampoco para los concursos. Va en la v2.4. [Informe](POKEATHLON.md)

## Menús con fondo de papel milimetrado

Los menús ya no tienen fondos en movimiento. Detrás queda una cuadrícula fija en blanco y gris claro, y el rojo pasa a ser un ámbar oscurecido. Cambian el menú principal, las opciones, el progreso de la historia, recordar movimientos, la mochila, el equipo, los datos del Pokémon y las cajas del PC. En el menú START cambia solo el rojo. Todas las cajas del PC comparten el fondo, así que desaparece la opción «Fondo» de cada caja. El padre de Anapel, en Ciudad Férrica, ya no promete un fondo nuevo y solo da las gracias, y las notas de Aredia hablan solo del nombre de las cajas. Los huecos del equipo en la mochila llevan un borde gris fino para que se distingan. El PokéNav y el Domo de Batalla siguen igual. La cuadrícula y los colores salen de `game/tools/graphics/build-menu-grid.py`. Va en la v2.4.

## Pokémon en la Ruta Helada

En las cinco plantas de la Ruta Helada vuelven a salir Pokémon. El suelo no estaba marcado como zona de encuentros y su tabla no se usaba. Se añaden Snover, Snorunt y Delibird, y Sneasel también en la primera planta. Salen menos que en otras cuevas: uno a la vista cada vez y un combate cada 40 o 50 pasos, más o menos. Es la v2.4. [Informe](CUARTA_GENERACION.md#ruta-helada-v24)

## Obediencia según la amistad

Un Pokémon con 0 de amistad desobedece siempre, con 50 la mitad de las veces y con 100 o más obedece siempre. Las medallas y los niveles ya no cuentan. En las partidas anteriores, los Pokémon que tengan menos de 100 suben a 100 al continuar por primera vez. Cambian los 12 diálogos que hablaban de obediencia y medallas. Va en la v2.4. [Informe](OBEDIENCIA.md)

## Huevo de Latios o Latias solo para «censurada» y «censurado»

La partida nueva empieza con el huevo de Latias si es una chica llamada «censurada» y con el de Latios si es un chico llamado «censurado». Con cualquier otro nombre empieza sin Pokémon, y el primero es el inicial de Abedul. Las partidas ya empezadas conservan su huevo. Entra en la v2.4. [Informe](AYUDANTES.md#huevo-del-principio)

## Toda la 4.ª generación sin legendarios

Entran los 52 Pokémon de la 4.ª generación que faltaban, sin legendarios ni singulares, repartidos por Hoenn, Johto y Kanto en zonas que encajan con su tipo. Riolu sale en la Cueva Granito. Rotom, en su forma normal, aparece al azar al tocar la cocina de la casa de la Isla Privada. La Pokédex nacional pasa a 479 entradas y la de Hoenn sigue en 211, con la misma condición para viajar. Es la v2.3. [Informe](CUARTA_GENERACION.md#los-que-faltaban-v23)

## Opciones de cada Pokémon en círculo

En el menú de Pokémon, arriba en la primera opción lleva a la última, y abajo en la última, a la primera. Antes solo pasaba con listas de 4 a 9 opciones. Ahora también en las largas, que se desplazan, y en las de 3 o menos, como la del combate. Al mantener pulsado, la lista sigue dando vueltas. Está en `Task_HandleSelectionMenuInput` y lo comprueba `PartyActionWrap`. Es la v2.2.

## Combates sin Pokémon añadidos

Uno de cada diez combates ya no añade ningún Pokémon al equipo del entrenador. El resto añade de 1 a 4. Es la v2.2. [Informe](DIFICULTAD.md#pokémon-de-los-entrenadores)

## Pokémon salvajes en la Isla Privada

En la hierba de la Isla Privada salen los doce iniciales de Kanto, Johto, Hoenn y Sinnoh. En las cavernas, Beldum y dragones como Bagon, Gible o Altaria, y al surfear, Dratini y otros dragones de agua. Solo hay uno a la vista cada vez. Turtwig, Chimchar, Piplup, Gible y sus evoluciones son nuevos en el juego, y la Pokédex pasa a 427 entradas. Es la v2.2. [Informe](ISLA_PRIVADA.md#pokémon-salvajes)

## Ataques acordes al nivel

Los entrenadores ya no reciben por MT o tutor ataques muy por encima de su nivel. Adaptación deja de convertirse en Terremoto con nivel bajo, también en los Pokémon salvajes y del jugador. Es la v2.2. [Informe](DIFICULTAD.md#pokémon-de-los-entrenadores)

## Textos en castellano repasados

Se han vuelto a leer los textos propios del juego y cambian unos 600. Los avisos usan un solo pasado («ha usado», «ha recibido»), los nombres en mayúsculas se escriben siempre igual, desaparecen restos de inglés («Pase del Hub» es ahora «Pase Mundial») y suenan naturales las frases que eran literales. Entra en la v2.2. [Informe](REVISION_ESPANOL.md#lectura-de-la-v22)

## Veneno y quemaduras fuera del combate

Al caminar, el veneno quita 1 PS cada 4 pasos y la quemadura 1 PS cada 8, y los dos pueden debilitar. Si cae todo el equipo, el jugador despierta en el último Centro Pokémon. Los personajes que hablaban del veneno explican la regla nueva. Es la v2.2. [Informe](VENENO_Y_QUEMADURAS.md)

## Entrenadores más difíciles

Los Pokémon de los entrenadores evolucionan. Todos los equipos, también los de líderes, llevan mejores ataques según su nivel, con las MT y los tutores que cada especie puede usar. Además, en cada combate se añaden de 1 a 4 al azar si hay hueco, también a los líderes. Suben los IV y EV de todos y salen más entrenadores por encima del jugador. Los rivales cuentan como líderes y los equipos Magma, Aqua y Rocket salen con niveles de líder. Los rivales ya no bajan la velocidad de quien ataca después ni pasan dos turnos seguidos sin atacar. Es la v2.1. [Informe](DIFICULTAD.md)

## Diálogos en las revanchas y «Lucha» sin exclamaciones

Las revanchas del Buscarrevanchas tienen diálogo antes del combate y al ganar, en las tres regiones. Los líderes de Kanto ya no presumen de ganar cuando pierden la revancha. En el menú de combate pone «LUCHA». Es la v2.1. [Informe](REVANCHAS.md)

## Armarios de Villa Raíz y personaje al escribir el nombre

Los armarios de las dos habitaciones de Villa Raíz están apoyados en el suelo, en línea con el resto de los muebles. Al empezar partida, la pantalla del nombre enseña la apariencia elegida, y no siempre la de Hoenn. Es la v2.0. [Informe](ROPA.md#retoques-de-la-v20)

## El juego termina en la 4.ª generación

La Pokédex tiene 415 entradas y todas se consiguen en el juego. Salen las megaevoluciones, las formas de Galar, Hisui y Paldea, el tipo Hada y los Pokémon, ataques y objetos de la 5.ª en adelante. Los Pokémon aprenden sus ataques de HeartGold y SoulSilver. La Red de Combate, las tiendas y los campeonatos dan otros premios en lugar de megapiedras, mentas, plumas y chapas. [Informe](CUARTA_GENERACION.md)

## Isla y casa mejoradas tras la prueba

Las montañas pequeñas y los extremos de los acantilados de la Isla Privada tienen el borde bien cerrado, cada roca va con su suelo y la cascada cae sobre agua, sin arena. En la casa, los cuadros cuelgan de la pared, las macetas están en el suelo y las estanterías son de cuerpo entero. El ordenador del estudio explica qué son los IV y los EV y cómo se usa. [Informe](ISLA_PRIVADA.md#mejoras-tras-la-rom-de-prueba)

## Boda de «censurado» y «censurada»

Quien juega como «censurada» o como «censurado» puede casarse. Cuando se acaban los diálogos de pareja, la pareja espera en la cima de la Isla Privada y «censurado» pide matrimonio. Un sí lleva a la boda en la iglesia, guarda la partida y vuelve a la casa, con diálogos nuevos de casados. Los encuentros con los ayudantes llegan ahora cada 2 a 4 días del juego. [Informe](AYUDANTES.md#boda-de-censurado-y-censurada)

## Surf, buceo y armario

Al hacer surf, el personaje va sentado sobre el lomo del Pokémon: de frente asoma por detrás de su cabeza, y de lado y de espaldas se le ve entero. Al bucear, las nueve apariencias conservan su ropa y sus colores. Los armarios ya no dicen que cambiar de aspecto es gratis. [Informe](ROPA.md#al-hacer-surf-y-al-bucear)

## Menú del banco más cómodo

«Banco» está en la primera lista del PC, sin pasar por el PC del jugador. Al ingresar o retirar se elige «Todo», «La mitad» u «Otra cantidad», y cada opción enseña su importe. Ya no hay que confirmar. En «Otra cantidad» el cursor empieza en la cifra más alta. [Informe](BANCO.md#menú-del-pc)

## Armario en Villa Raíz y tienda de la Liga de Hoenn

La habitación del protagonista en Villa Raíz tiene un armario para cambiar de apariencia gratis desde el principio. La tienda de la Liga de Hoenn vende Revivir Máximo y cobra 1,15 veces el precio normal. [Armario](ROPA.md#quién-la-lleva) · [Tienda](BANCO.md#la-tienda-de-la-liga-de-hoenn)

## Pagar con efectivo y banco

Los premios de combate y los 3000 ₽ iniciales son efectivo. Todos los pagos cobran primero el efectivo y completan con el banco lo que falte, también la isla y la casa. El recuadro de dinero enseña el saldo del banco. [Informe](BANCO.md)

## Barba completa de Night en miniatura

En el mapa, la barba de Night sigue el dibujo de Franer: sube por las patillas y ya no parece una perilla. También pasan a negro los píxeles marrones que quedaban en las piernas. [Informe](ROPA.md)

## Nueve apariencias

Una chica elige entre cinco apariencias y un chico entre cuatro. Vuelven Aura y Eco con su ropa original, y hay tres opciones más: Summer («censurada» de blanco), Winter («censurada» de negro con gabardina) y Night («censurado» de negro, con el pelo castaño oscuro y barba). Si el jugador es un chico llamado «censurado», la rival «censurada» lleva la gabardina. [Informe](ROPA.md)

## Ropa de «censurado» y «censurada»

«censurado» viste de negro, con pantalón largo y una gorra negra sin Poké Ball ni franja amarilla. «censurada» viste de blanco, con pantalón largo, cinturón y bolsa negros, el ribete del chaleco oscuro, toques negros en el pañuelo y el pelo más oscuro y algo rizado. [Informe](ROPA.md)

## Seis grupos de dificultad

Los IV y EV de los rivales van por seis grupos, de los equipos malvados a los Ultra Élites. Bajan los entrenadores, los líderes, el Alto Mando y los Campeones. Rojo, Máximo y la revancha de Azul son el último reto, con todo al máximo, y Máximo se puede repetir. [Informe](DIFICULTAD.md#iv-y-ev)

## Banco activo desde el inicio

La cuenta del banco está abierta desde el principio de la partida. Los 3000 ₽ iniciales y todo lo que se gana en combate van al banco. El efectivo sale de vender o de retirarlo en un PC. Desaparece la opción de ahorro automático del 25 %. [Informe](BANCO.md)

## Entrenadores, líderes y Alto Mando algo más suaves

Los Pokémon de los entrenadores y de los líderes de gimnasio tienen menos IV y EV que en la v1.3, y los del Alto Mando, menos EV. Los Campeones no cambian. [Informe](DIFICULTAD.md#iv-y-ev)

## Colores de los montañeros

Los montañeros de Hoenn y Johto llevan en el mapa sombrero pardo, camisa verde y pantalón marrón, como en su imagen de combate. Antes salían con sombrero rosa y camisa celeste. [Informe](MONTANEROS.md)

## Golpe Cabeza en Hoenn y Kanto

Los árboles de Hoenn y Kanto responden a Golpe Cabeza, y cada zona tiene sus Pokémon. [Informe](GOLPE_CABEZA.md)

## Líderes y entrenadores más difíciles

Los entrenadores eligen su mejor ataque el 85 % de los turnos, los equipos malvados y los rivales el 90 %, los líderes el 95 % y el Alto Mando y los Campeones siempre. Quien llevaba curas lleva el doble. Los líderes, el Alto Mando y los Campeones suelen salir por encima del nivel del jugador, con su Pokémon estrella al 110 %. Siete líderes de Hoenn y el Alto Mando estrenan equipo. Los Pokémon de los entrenadores, los líderes, el Alto Mando y los Campeones tienen además IV y EV altos, y Marcial lleva a Heracross y a Sableye. [Informe](DIFICULTAD.md)

## Clima en Hoenn y Kanto, amanecer y noche más clara

La lluvia, la nieve y el sol intenso salen también en Hoenn y Kanto, donde estaban bloqueados. [Informe](CLIMA.md) El primer minuto de cada día tiene luz de amanecer y la noche es algo más clara. El menú principal pone la versión, `v1.1`. [Informe](ATARDECER.md)

## Subida de nivel, Golpe Cabeza y simulación

La ventana que indica quién ha subido de nivel mide lo justo para los que han subido. Golpe Cabeza ya no pide medalla para golpear árboles. Al volver de una simulación, el equipo ya está recuperado antes de aparecer en el Centro Pokémon, y acompaña al jugador el primer Pokémon aunque se hubiera debilitado. [Informe](SUBIDA_Y_SIMULACION.md)

## Huevos del principio y Latios de «censurado»

El huevo de Eevee del rival eclosiona a los 1000 pasos. El Latios o Latias inicial sabe Dragoaliento desde el huevo, y las partidas empezadas lo reciben una vez al continuar. «censurado» lleva un Latios en los encuentros posteriores a la Liga. [Informe](AYUDANTES.md#versión-con-nombre-propio)

## Repaso de las mujeres en español

La ficha de la Cúpula Batalla pone «ENTRENADORA» a una jugadora. Quince mujeres dejan de hablar de sí mismas en masculino y ocho hombres dejan de hacerlo en femenino. [Informe](REVISION_ESPANOL.md#quién-habla)

## Atardecer y luz después de la mochila

Abrir la mochila encendía por error la luz de atardecer, de día o de noche, hasta entrar en otra zona. Corregido. Además, el día acaba ahora con un atardecer de verdad, de las 19:00 a las 22:00 del reloj del juego, que se mantiene al cambiar de zona. [Informe](ATARDECER.md)

## Textos fijos sin masculino por defecto

Con una protagonista, la ficha pone «CAMPEONA». Las pantallas de continuar y guardar y el diploma ponen «Nombre» en lugar de «Jugador», y el menú pone «Ficha» en lugar de «Entrenador». 15 diálogos dejan de tratar en masculino a quien juega.

## Clase de las entrenadoras en español

En combate, Aura, «censurada», Hoja y Lira salen como «ENTRENADORA» en lugar de «ENTRENADOR». [Informe](AYUDANTES.md#datos-técnicos)

## Rival de Hoenn con nombre propio

Si la jugadora se llama «censurada», el rival de Hoenn es «censurado», con el aspecto de Eco y diálogos propios. Si el jugador se llama «censurado», su rival es «censurada». En los dos casos el rival regala un huevo de Eevee tras el primer combate, con los IV y EV del huevo inicial. [Informe](AYUDANTES.md#versión-con-nombre-propio)

## Comienzo más suave

Hasta que la media del equipo llega al nivel 12, los Pokémon salvajes la superan como mucho en un 50 %. Antes podían salir de nivel 15 en la primera ruta. El rival de Hoenn sale uno o dos niveles por debajo del jugador en su primer combate. [Informe](NIVEL_ENTRENADORES.md#comienzo-de-la-partida)

## Niveles más justos de los entrenadores

Los entrenadores normales van del 85 al 110 % del nivel de referencia, y la mayoría queda cerca del jugador. El nivel de referencia sale de los dos Pokémon más fuertes y queda cerca del primero. El Pokémon estrella de los líderes baja al 105–110 %. Un solo Pokémon muy fuerte ya no hace que los rivales salgan con niveles bajos. [Informe](NIVEL_ENTRENADORES.md)

## Repaso de pantallas en español

La ROM española escribe bien los plurales de los objetos, el cartel de habilidad ya no lleva la posesiva inglesa y 30 megapiedras tienen su nombre oficial. Se arreglan rótulos cortados o montados en el PC, el banco, el autoguardado, la mochila y la consola del chalet. Las cifras de los premios usan el formato español y el rótulo de las fichas ya no se emborrona en Ciudad Azulona. [Informe](REVISION_ESPANOL.md)

## Nivel de los entrenadores

El nivel de los entrenadores parte de la media de los tres Pokémon más fuertes del equipo. Cada entrenador hace un solo sorteo, así que unos son claramente más débiles y otros un reto. Los líderes, el Alto Mando y los Campeones llevan un equipo parejo y un Pokémon estrella más fuerte. [Informe](NIVEL_ENTRENADORES.md)

## Experiencia por tipo de combate y textos españoles corregidos

Los Pokémon reciben el 65 % de la experiencia que calculaba el juego con líderes, Ligas, rivales y jefes, el 45 % con los demás entrenadores y el 30 % con los salvajes, para que el equipo llegue al nivel 100 cerca de la tercera Liga. La opción de ×0,5 a ×2 se aplica sobre esa base. En la ROM española se corrigen unos 420 textos, entre ellos el botón «POKÉMON» del combate, que ponía «POKMON». Hay una variante de la ROM para jugar, sin los menús de pruebas. [Experiencia](EXPERIENCIA.md) · [Revisión del español](REVISION_ESPANOL.md)

## Encuentros con los ayudantes de los profesores

Tras la Liga de Hoenn aparecen por las tres regiones los ayudantes de Abedul, Oak y Elm, cada 2 a 7 días del juego. Charlan, dan regalos y proponen combates. Un objeto clave, la Pulsera Gemela, se entrega a uno de ellos y abre una historia romántica con una escena al atardecer y visitas a Isla Privada, también dentro del chalet. [Informe](AYUDANTES.md)


## Continuidad entre regiones

Kanto va antes que Johto: tras la Liga de Kanto, Oak recomienda a la persona al Prof. Elm y abre el viaje. La pantalla de Historia y Abedul explican las 107 capturas. El teléfono suena como mucho dos veces por día del juego, el día empieza a las 6:00, la ventana de guardar muestra el día de la semana y la versión es la 1.0. Unos 75 diálogos tienen en cuenta que se llega con la Liga de Hoenn ganada. [Informe](CONTINUIDAD.md)

## Isla Privada — Parcela ampliada

La parcela pasa de 20×16 a 30×24, con un muro de piedra, cuatro árboles dentro y el bosque alrededor. Los bancales conservan sus plantas y el equipo pasea por una pradera mayor. [Informe](ISLA_PRIVADA.md#parcela-ampliada)

## Isla Privada — Montaña, buceo y cavernas

Se puede bucear en el lago de la cascada, salir a una orilla interior y cruzar unas cavernas hasta la cima, donde está ahora Jirachi. Un salto de terreno lleva de las cavernas a la pradera, cerrada por un árbol que se corta. Los bordes de la montaña están rehechos para que se distinga cada altura. [Informe](ISLA_PRIVADA.md#montaña-buceo-y-cavernas)

## Isla Privada — Baño

La planta alta gana un baño junto al dormitorio, con bañera, lavabo doble e inodoro, y pasa de 17×11 a 22×11. [Informe](ISLA_PRIVADA.md#baño)

## Isla Privada — Casa ampliada

Las dos plantas pasan de 13×10 a 17×11, con cocina, comedor, salón con chimenea encendida, dormitorio y estudio. Una escalera sustituye a la puerta que unía las plantas. [Informe](ISLA_PRIVADA.md#casa-ampliada)

## Isla Privada — Pozo

El pozo de la parcela puede dar una baya rara al día. [Informe](ISLA_PRIVADA.md#pozo-de-la-parcela)

## Isla Privada — Fallos, pesca y muebles

El seto y tres bordes de roca dejan de ser transitables, la hierba alta se puede cruzar, las jardineras de la fachada usan sus colores y el armario responde en sus dos mitades. Se puede pescar en el mar, el lago y el río. Los muebles de la casa responden, la puerta principal se abre al pasar y las ventanas se encienden de noche. [Informe](ISLA_PRIVADA.md)

## 10.8 — Obediencia en las tres regiones

El equipo que llega de Hoenn ya no desobedece en Johto y Kanto. La obediencia y la penalización de captura miran solo las medallas de Hoenn, y 28 textos de Johto, Kanto y el Tránsito Mundial dejan de decir lo contrario en los dos idiomas. [Informe](PHASE10_8.md)

## 10.7 — Adventura Mundi

El juego pasa a llamarse Adventura Mundi: portada, menú principal, bienvenida, avisos y archivos (`adventuramundi.gba` y `adventuramundi-es.gba`). Corrige el marco de textos de la Mezclabayas, las ventanas que se veían encendidas de día y la consulta de un entrenador inexistente en combates sin segundo rival. Traduce al inglés los textos de Isla Privada que seguían en español en la ROM inglesa. La partida guardada se conserva; hay que cambiar una vez el nombre del `.sav`. [Informe](PHASE10_7.md)

## 10.6 — Revisión del idioma

Corrige 640 textos españoles: tildes, erratas, concordancias y nombres de objetos que no coincidían entre pantallas. Añade Ñ, Ü y vocales con tilde al teclado de la ROM española. `check.py` detecta estos fallos desde ahora. La ROM inglesa no cambia. [Informe](PHASE10_6.md)

## 10.5 — Johto en español

Añade 2.663 textos en español: diálogos, letreros, entrenadores y Diario de Historia de Johto. Corrige en las dos ROM un bloqueo que impedía salir de Pueblo Primavera tras entregar el Huevo al Prof. Elm. El jugador automático completa la campaña en las dos ROM. [Informe](PHASE10_5.md)

## 10.4 — Kanto e Islas Sete en español

Añade 4.729 textos en español: diálogos, letreros, entrenadores y Diario de Historia de Kanto y de las Islas Sete. El jugador automático completa la campaña con las islas en las dos ROM. La ROM inglesa no cambia. [Informe](PHASE10_4.md)

## 10.3 — Hoenn y textos comunes en español

Añade 8.263 textos en español: la historia de Hoenn, los textos comunes, el Tránsito Mundial, los torneos, la Red de Combate, los Pokémon especiales y el Diario de Historia de Hoenn. El letrero FRONTIER del Tránsito Mundial dice FRENTE. El jugador automático completa la campaña de Hoenn en las dos ROM. La ROM inglesa no cambia. [Informe](PHASE10_3.md)

## 10.2 — Sistema y combate en español, con dos ROM

Añade `localization/es/` con la traducción de menús, combate, movimientos, objetos, habilidades, Pokédex, Frente Batalla, charla fácil, entrenadores y carta regional. `tools/localization/build_es.py` compila la ROM española. La ROM inglesa no cambia. [Informe](PHASE10_2.md)

## 10.1 — Preparación de la localización

Añade `tools/localization/` con el inventario de textos, el glosario español y el comprobador. La ROM no cambia respecto a 9.5. [Informe](PHASE10_1.md)

## 9.5 — Cierre de la Fase 9

Regresión integrada de la colección y las apariencias con 3.427/3.427 aserciones. Se añaden la suite `Phase9Appearance`, partidas de prueba del chalé, la parcela y el Hub y un verificador del guardado. Se ajustan oráculos de pruebas desfasados. La ROM no cambia respecto a 9.4. [Cierre](PHASE9_CLOSE.md)

## 9.4 — Personalización del protagonista

El protagonista elige en la intro una de tres apariencias del género: Hoenn (Brendan/May), Johto (Ethan/Lyra) o Kanto (Red/Leaf), con paleta fija. Se cambia gratis en el armario del chalé o del Hub con el mismo selector. Se retiran el cuarto estilo, los colores y el recoloreado. Las partidas propias conservan su estilo regional. Las poses que faltaban en Kanto y Johto se derivan de los fotogramas de cada personaje. [Informe](PHASE9_4.md)

## 9.2 — Colección en solitario

Añade nueve especies o formas a tablas existentes, once objetos a comercios y el encuentro nocturno de Jirachi en Isla Privada. La Pokédex consulta las tablas de DexNav y muestra las evoluciones disponibles. Se restauran los errantes de Hoenn derrotados y se mantienen las marcas únicas de los encuentros compartidos. [Informe](PHASE9_2.md)

## Fase 9 — Retirada del PC remoto

Se elimina la entrega y el uso del Box Link heredado. Las partidas que ya lo tengan conservan el objeto inactivo. Se retira RF-34 sin reutilizar su identificador, se sustituye O-11 y se cierra D-11. [Decisión](DECISIONS.md#fase-9--retirada-del-pc-remoto)

## 9.1 — Auditoría del plantel

Añade un inventario reproducible desde el cartucho y un registro de carencias de obtención e interfaz. La ROM conserva el contenido de 8.5. [Censo y evidencias](PHASE9_1.md)

## 8.5 — Cierre dirigido de la Fase 8

Consolida Battle Net, las copas regionales, el Mundial y su coexistencia con Domo, banco y viajes. Reutiliza los artefactos de 8.4. [Cierre y evidencias](PHASE8_CLOSE.md)

## 8.4 — Campeonato mundial

Integra el cuadro diario de 32 en el mostrador del Domo, con cinco rondas, reanudación y abono bancario de 30.000.000 ₽. Conserva los premios secundarios y permite terminar campeonatos del Domo guardados en versiones anteriores. [Informe](PHASE8_4.md)

## 8.3 — copas regionales

Añade inscripción, reanudación, cuadro textual, abandono y premios en los terminales de las tres Ligas. Tres victorias individuales conceden 10.000.000 ₽ íntegros al banco. [Informe](PHASE8_3.md)

## 8.2 — motor común de competiciones eliminatorias

Añade cuadros de ocho y 32 participantes, intentos diarios independientes, reanudación, resultados reproducibles y cobro íntegro al banco. Mantiene el título, las Chapas Doradas y los PB del mundial. [Informe](PHASE8_2.md)

## 8.1 — rivales de Battle Net

Se eligen equipos completos en los simuladores. Se cubren todos los tipos y tamaños de equipo previstos y los rivales procedurales excluyen legendarios y singulares. [Informe de cierre](PHASE8_1.md)

## 7.9 — cierre dirigido de la Fase 7

Se consolida la compatibilidad con partidas propias de 6.9 y 7.7 y la coexistencia de parcela, servicios, banco, base secreta y guarderías. Se acredita la recuperación de una sola generación y se reutilizan los artefactos jugables de 7.8. [Regresión, recursos y requisitos](PHASE7_CLOSE.md)

## 7.8 — guarderías tradicionales e incubación inicial

Se acreditan las guarderías originales en las tres regiones. El huevo inicial de Latios o Latias cuenta 100 pasos al llevarlo en el equipo, también en partidas propias anteriores donde sigue sin eclosionar. [Informe y evidencias](PHASE7_8.md#cierre-estable-y-regla-de-100-pasos)

## 7.7 — ahorro automático y contratos bancarios

El PC permite activar o desactivar el ahorro del 25 % de las victorias ordinarias contra entrenadores. El reparto muestra los abonos a cartera y banco. Se incorpora el servicio de premios regionales y mundiales preparado para la Fase 8. [Cierre y evidencias](PHASE7_7.md)

## 7.6 — intereses bancarios

El banco abona el 2 % compuesto por cada día de 30 minutos jugados. La cuenta conserva el registro del último día y el tope de 999.999.999 ₽. Las partidas anteriores empiezan a devengar desde su primera carga en 7.6. [Cierre y evidencias](PHASE7_6.md)

## 7.5 — consola doméstica de IV y EV

El mueble del dormitorio abre el editor del equipo activo. La interfaz muestra valores y objetivos y permite aplicar, cancelar o preparar un reparto de 85 EV por estadística. [Cierre y evidencias](PHASE7_5.md)

## 7.4 — jardín y cultivo de bayas estable

`adventura-7.4-stable` identifica el candidato `d81fe785`, aprobado el 2026-12-18. Se habilitan 28 cultivos independientes, riego con la Regadera Wailmer y cosecha madura persistente, con guardado v16/AMND del mismo tamaño. [Cierre y evidencias](PHASE7_4.md#cierre-estable)

## 7.3 — interacción individual en la parcela estable

Aprobación visual y funcional del 2026-12-18 sobre `c5b06449`. `adventura-7.3-stable` cierra las reacciones por ranura, la vuelta al paseo y la oportunidad de regalo compartida. El cierre documental reutiliza la compilación validada y las 180/180 comprobaciones de mGBA. [Evidencia y hashes](PHASE7_3.md#cierre-estable)

## 7.2 — equipo activo en la parcela

Aprobación visual del 2026-12-18 sobre `30b27d1b`. `adventura-7.2-stable` cierra el movimiento y la representación de hasta seis Pokémon del equipo activo y la restauración del acompañante al regresar al chalet. El cierre documental reutiliza la compilación y las 97/97 comprobaciones del candidato en mGBA. [Evidencia y hashes](PHASE7_2.md#cierre-estable)

## 7.1 — parcela trasera estable

Aprobación visual del 2026-12-14 sobre `7ecfebc9`. Parcela de 20 × 16, fachada posterior de seis filas con sombras laterales suavizadas, pozo ornamental y cuatro bancales con las 28 posiciones accesibles. La puerta norte se habilita con la propiedad residencial y enlaza en ambos sentidos con animación. `adventura-7.1-stable` cierra la integración física de la parcela. [Evidencia y reproducción](PHASE7_1.md#cierre-estable).

## 6.9 — cierre dirigido de la Fase 6

- Acreditado el recorrido integrado entre el banco convencional, las dos compras, el chalet y el ferri con una base secreta decorada.
- Verificada la recuperación del slot anterior a las compras con el conjunto de datos coherente.
- Conservados los artefactos de juego de 6.7 y 6.8. Publicación de pruebas y documentación.

## 6.8 — bases secretas originales validadas

- Recuperadas las dos suites de bases secretas sobre la ROM de publicación. El repertorio se selecciona por acción y los viajes se prueban con la autorización internacional preparada.
- Validadas las seis modalidades, la decoración, los traslados y el desmantelamiento junto con la propiedad residencial.
- Cierre dirigido de RF-12 con los mismos artefactos de juego que 6.7.

## 6.7 — cama matrimonial y PC doméstico

- La cama recupera PS, PP y estados del equipo activo tras confirmar el descanso.
- El PC del chalet abre las cajas globales, el PC personal, los servicios habituales y el banco de la cuenta existente.
- El monitor se enciende y apaga mediante la animación original. Las operaciones se conservan con el guardado ordinario.

## 6.6 — chalet amueblado de dos plantas estable

Aprobación visual expresa del 2026-12-14 para `37475225`. Cierre en `adventura-6.6-stable`.

- Cerradas las paredes bajas de ambas estancias y señalado el acceso principal con un umbral de un metatile y felpudo.
- Representadas las puertas entre plantas como puertas de madera con el ciclo original de apertura y cierre.
- Detallados los electrodomésticos y el comedor, el salón tapizado, el PC con escritorio, y la cama, mesillas, armario, mesas y consola del dormitorio.
- Verificadas las 260 casillas, el recorrido con acompañante, el acceso al PC, el guardado del candidato anterior y la recuperación del slot previo.

## 6.6 — candidato interior para revisión visual

- Añadidas la planta baja con cocina, comedor y salón, y la planta alta con dormitorio matrimonial.
- Conectadas la fachada aprobada y ambas plantas con warps del motor. El PC tiene acceso físico y la puerta de la futura parcela permanece cerrada.
- Verificados el acompañante, el reloj y Save/Continue dentro de los dos pisos, incluido el respaldo del slot anterior.

## 6.5 — adquisición y fachada aprobadas

- Añadida la compra bancaria del chalet por 50.000.000 ₽ después de adquirir Isla Privada.
- Integrada la fachada de dos plantas dentro del solar reservado. Se puede llegar a su puerta sur, que seguirá cerrada hasta la implementación de la planta baja.
- Verificados el guardado y la recuperación de ambos inmuebles y del saldo. Los planos interiores y de parcela, incluido el pozo lateral, quedan documentados para sus tareas futuras.

## 6.4 — adquisición y acceso de Isla Privada

- Integrada la compra por 50.000.000 ₽ en el puerto de Ciudad Calagua, después de la Liga de Hoenn y con confirmación bancaria explícita.
- Registrada la propiedad mediante una bandera persistente dentro de v16/AMND. La transacción conserva la cartera. El guardado ordinario y la recuperación conservan juntos el pago y la propiedad.
- Añadido el ferri gratuito de ida para propietarios. Se conservan el regreso a Calagua, los billetes y destinos originales y el mapa exterior aprobado.

## 6.3 — rediseño aprobado de Isla Privada

- Ampliado el exterior de Hoenn de 40 × 32 a 92 × 80. La costa sur da paso a praderas, cinco escaleras, un curso de agua occidental con cascada, un estanque oriental y un bosque al pie de la montaña.
- Conservados los identificadores, tilesets, actores y retorno a Calagua. Navegación costera limitada por agua oscura con colisión. Corregidos los metatiles que animaban espuma en arena seca durante la revisión.
- Ampliados el análisis de conectividad y la prueba real de exploración y persistencia. Añadida la reproducción de la vista completa desde el mapa. Sin acceso continental de ida, compra, vivienda ni cambios de guardado.
- Revisadas las transiciones de arena, césped, roca, caminos, agua y paredes con 23 combinaciones de piezas existentes. Verificadas las rutas contra el diseño previo y ampliada la revisión visual a 21 capturas de mGBA.
- Completadas las copas con sus bases y sombras. Ajustados los remates de roca y escaleras, las paredes y la espuma de Cascada y las uniones de la playa con las costas laterales. El mapa y las capturas documentan la revisión visual.
- Recompuesto el pie de monte con grupos de árboles, arbustos, rocas pequeñas y remates de pared. Las 302 casillas modificadas pertenecen a la barrera existente.
- Corregidos los nueve montículos marcados y dos repeticiones. Continúan los frentes y las bases en los sectores de montaña y detalles A–D. Recuperados ocho árboles grandes en el pie de monte.
- Rehecha la franja norte como una masa rocosa continua y un bosque al pie, separados por terreno verde. Los bloques de colisión, la costa y el resto de recorridos se conservan.
- Aplicada la tercera propuesta anotada. Se añadió una cueva decorativa y quedaron dos hileras, de árboles grandes y compactos, con las colisiones previas.
- Aprobado el exterior de 92 × 80 el 13 de diciembre de 2026. La etiqueta `adventura-6.3-redisenio-stable` identifica esta versión y la etiqueta estable anterior conserva su referencia.

## 6.2 — banco desde el PC

- Añadida la opción Banco en los menús personales y domésticos, con apertura gratuita, consulta de efectivo y saldo, ingresos y retiradas.
- Selector de seis cifras y saldo visible de nueve cifras, con confirmación y cancelación, sin alterar los límites monetarios.
- Validada la recuperación conjunta de cartera y banco, y el acceso en las tres regiones sobre una misma partida.

## 6.1 — contrato y persistencia de cuenta bancaria

- Cuenta global cerrada a cero al iniciar o cargar partidas propias anteriores. Saldo máximo de 999.999.999 y validación de abonos y débitos completos.
- SaveBlock2 conserva el estado en cuatro bytes incluidos en su checksum, dentro del guardado v16/AMND. La cartera conserva su límite y comportamiento.
- El conversor del motor representa las nueve cifras. Quedan pendientes el acceso desde PC, las transferencias y los demás servicios económicos.

## Cierre dirigido de la Fase 5 (5.9)

- Se consolidaron la exploración, las 18 habilidades, las medallas y el acompañante con pruebas integradas de tierra, agua, viaje y guardado.
- Se corrigió la preparación heredada de `SpinTileFollowerMenu`. Los dos casos reales pasan sobre la ROM de 5.8, que se reutilizó sin cambios de juego.
- Se registraron la trazabilidad, los márgenes de recursos y los puntos de reutilización futuros. RF-05, RF-06, RF-20, RF-22, RF-23, P-06 y V32-P02 conservan su acreditación dirigida.

## Reacciones, amistad y equilibrio del acompañante (5.8)

- La reacción contextual orienta al acompañante hacia el terreno del mensaje seleccionado cuando coinciden varios destinos posibles.
- Se auditaron las emociones, la amistad y las caricias, así como la frecuencia, el catálogo y la integridad de los regalos. RF-23 queda cerrado en alcance dirigido.

## Interacciones naturales con el Pokémon acompañante (5.7)

- Pulsar A frente al Pokémon visible conserva el diálogo original y puede provocar una caricia o la entrega ocasional de una baya. El mote, el grito y la reacción pertenecen al Pokémon representado.
- El regalo usa una oportunidad temporal cada 128 pasos válidos. El sorteo consume la oportunidad y la Bolsa confirma una sola unidad. El guardado v16/AMND conserva su disposición.

## 2026-12-07 — elección y persistencia del acompañante (5.6)

- El submenú permite elegir cualquier Pokémon válido del equipo activo y volver al modo automático. La selección conserva su identidad al reordenar dos miembros con personalidad e ID de entrenador original coincidentes.
- El PC, las fusiones, los intercambios y las retiradas reales aplican la elección al integrante correspondiente. El Frente Batalla y el Concurso de Captura de Bichos preservan el índice de la plantilla original al usar equipos temporales.
- Se acota la consulta de gráficos fuera del plantel. Se utilizan los gráficos y el sustituto originales. Guardado v16/AMND y espacio persistente conservados.

## 2026-12-06 — equivalencias regionales de medallas y Vuelo global (5.5)

- Una de las medallas Pluma, Tormenta o Trueno habilita Vuelo en las tres regiones. La confirmación conserva las cartas, destinos y requisitos de progresión originales.
- Las otras habilidades conservan sus equivalencias locales y condiciones de contexto. RF-20 y P-06 quedan cerrados en alcance dirigido.
- Pasaron 20/20 casos C y 380/380 aserciones Lua. La ROM enlazada añade 80 B con la misma RAM y el mismo formato v16/AMND.

## 2026-12-06 — repertorio completo de habilidades de campo (5.4)

- Dieciocho habilidades disponibles por especie y forma, con excepciones aditivas y uso independiente de movimientos equipados, PP y MT/MO.
- El submenú original desplaza el repertorio completo. Smeargle alcanza las 18 habilidades mediante Esquema. Torbellino y Cabezazo comparten la comprobación central con sus interacciones originales.
- Se comprobó el efecto real de las 18 habilidades. Treparrocas usó terreno temporal autorizado. Pasaron 15/15 casos C y 320/320 aserciones Lua con v16/AMND.

## 2026-12-06 — Vuelo tradicional y destinos descubiertos (5.3)

- El mapa y la confirmación de Vuelo usan los puntos originales y las condiciones de descubrimiento. Se conservan los aterrizajes y las animaciones, con protección para Safari activo y llegadas pendientes.
- La auditoría mantiene el Vuelo limitado a la carta de origen y documenta el acceso existente desde el Frente Batalla tras la autorización internacional. Los ferris y el hub conservan sus rutas.
- Validación dirigida de 190/190 aserciones Lua y 50/50 puntos de aterrizaje. Ahorro de 384 B de ROM enlazada y guardado v16/AMND verificado.

## 2026-12-06 — unificación funcional de bicicletas (5.2)

- La Bicicleta, la Bici Mach y la Bici Acro comparten la aceleración original Mach y las maniobras Acro mediante B y dirección. Conservan inventario, obtención, apariencias y reglas de acceso.
- RF-06 cerrado en alcance dirigido con 5.1 y 5.2. V32-P02 acredita las bicicletas y sprites de Johto. Los submenús y las habilidades de campo siguen en sus subtareas correspondientes.
- La compilación enlaza 960 B menos de ROM con la misma EWRAM e IWRAM. Validación dirigida de 306/306 aserciones en la ROM de 5.2 y guardado v16/AMND verificado.

## 2026-12-06 — eliminación de monturas independientes y vuelo libre (5.1)

- Se retiraron el vuelo libre, su entrega opcional y sus controles, estados y efectos exclusivos. Las partidas anteriores conservan Sky Charm como objeto clave inerte y liberan sus antiguos accesos de Select al continuar.
- Se verificaron las bicicletas originales, Surf, Cascada, Buceo, Vuelo tradicional, Teletransporte, acompañantes y conexiones regionales. Se acreditó la parte de RF-06 relativa a monturas y vuelo libre.
- La compilación enlaza 3.936 B menos de ROM y 8 B menos de EWRAM. IWRAM y el formato v16/AMND conservan sus tamaños. Evidencia dirigida de 236/236 aserciones Lua sobre 5.1.

## 2026-12-06 — cierre dirigido de la Fase 4 (4.6)

Se consolidaron experiencia, dificultad única, escalado de entrenadores y salvajes, MT reutilizables y revanchas. Se verificaron la ROM de 4.5, el contrato de guardado v16/AMND, las secuencias de Liga y la exclusión de Arceus. Pasaron 123 aserciones Lua de regresión dirigida. El cierre es documental y mantiene el mismo binario de juego.

## 2026-12-06 — Buscapelea universal 4.5

El Buscapelea está disponible y cargado al empezar una partida nueva. Los entrenadores derrotados de las tres regiones pueden aceptar revanchas en el campo. Los equipos y premios normales usan las reglas existentes. Las solicitudes caducan y la carga se conserva al guardar. Las tres Ligas mantienen sus recorridos originales. Lorelei y Koga pueden aceptar revanchas en sus ubicaciones de campo originales.

## 2026-12-06 — máquinas técnicas reutilizables 4.4

Las MT siguen enseñando sus movimientos sin consumirse. Los regalos repetidos conservan una sola copia y los casinos comprueban la posesión antes de cobrar. Las copias antiguas guardadas en el PC siguen siendo recuperables.

## 2026-12-06 — escalado de Pokémon salvajes 4.3

Los encuentros ordinarios ajustan su nivel a la media válida del equipo y a los límites por etapa evolutiva. El 2 % corresponde a la referencia ajustada. Las demás alternativas reciben pesos proporcionales hasta veinte niveles de diferencia. Los encuentros visibles, enjambres y búsquedas DexNav conservan su nivel al comenzar el combate. Se mantienen las tablas de especies, los filtros compatibles y los niveles especiales.

## 2026-12-06 — dificultad única y escalado 4.2

Los entrenadores de combates abiertos sortean una vez los niveles de cada rival alrededor del Pokémon de mayor nivel del equipo. Los formatos fijos, los equipos de revancha, la IA y el guardado propio conservan sus reglas. Se reservó la opción antigua y se redujo el espacio ocupado por las tablas de entrenadores. Se corrigió el recuento documental de 4.1 a 17/17 casos C y 32/32 aserciones Lua.

## 2026-12-06 — reparto de experiencia 4.1

Cada adversario concede la base completa a los participantes aptos y tres cuartos a los observadores aptos del equipo. Se retira el selector Shared Exp y el objeto Repartir Exp se conserva como coleccionable. Los multiplicadores, bonos, escalado individual y persistencia de Exp Rate conservan sus reglas. Validación dirigida de combates, juego nuevo, evolución y Continue en `TEST_PLAN.md`.

## 2026-12-06 — cierre dirigido de 3.3 y Fase 3

Consolidadas RF-01 (149/149 aserciones previas) y RF-02 (cinco comprobaciones estáticas PASS; 18/18 entradas deshabilitadas) sobre la misma ROM de 3.1. Hashes ROM/ELF/mapa y presupuesto contrastados; sin código funcional, build ni prueba funcional nueva. Fase 3 completada solo en su alcance dirigido; límites y obligación transversal de Arceus en `PROJECT_STATUS.md`. Fase 4 no iniciada.



## 2026-12-05 — exclusión de Arceus 3.2

Auditoría dirigida y verificación reproducible sobre la ROM 3.1: 18/18 entradas de Arceus/formas deshabilitadas, sin referencias en datos jugables; rutas Pokédex, generación, Frente Batalla, objetos y narrativa clasificadas en `AUDIT.md`. No hubo cambio funcional ni build. Recursos e identificadores internos conservados. 3.3 pendiente de autorización.



## 2026-12-05 — huevo inicial 3.1

Huevo Latios/Latias directo al equipo de partida nueva según sexo, naturaleza Seria, IV31/EV85; eclosión original conserva los datos y fija amistad191. Sin entrega ni regla especial de 100 pasos. Build incremental y 149/149 aserciones dirigidas, incluida partida propia anterior sin añadido retroactivo. Contrato v16/AMND y memoria persistente sin cambios; decisiones y pruebas registradas. 3.2 no iniciada.

## 2026-12-05 — integración climática de combate 2.4

Configurado `B_OVERWORLD_SNOW=GEN_8` para que nieve ambiental produzca granizo en combate mediante la ruta existente, conservando nieve moderna de otros orígenes. Sin cambios de reloj, probabilidades, mapas, guardado ni mecánicas globales de hielo. Nuevas pruebas C y Lua: 28/28 y 60/60. Decisiones de granizo y futura unificación funcional de bicicletas registradas; bicicletas sin implementación en esta sesión. Fase 2 cerrada solo en alcance dirigido; límites en `PROJECT_STATUS.md`.

## 2026-12-05 — meteorología dinámica 2.3

Selección determinista por día lógico, región y periodo para exteriores elegibles; reutilización de Drought, lluvia, nieve y transiciones existentes. Prioridad de climas fijos/argumentales, diferimiento seguro en escenas y combate, sin cambios de guardado ni reloj. Build incremental, 104/104 pruebas nuevas y 22/22 de regresión visual; mediciones y hashes en `BUILD.md`. 2.4 no iniciada.

## 2026-12-05 — cierre visual dirigido de 2.2

El tintado ya funcionaba en la ROM estable 2.1. Sin cambios funcionales ni build; dos casos Lua nuevos pasaron 22/22 y 11/11, con capturas locales. v16/AMND y diseño normativo intactos. 2.3 no iniciada.

## 2026-12-05 — cierre dirigido de 2.1

Último día procesado u32 en 0xA4, marcador interno 0x4D42 para migrar v16 propia anterior y WIP sin interpretar bytes reservados, `VAR_DAYS` como vista de 16 bits y procesamiento por tramos de consumidores heredados. Build incremental, ABI 53/53 y pruebas dirigidas aprobadas; hashes y límites en `BUILD.md`. 2.2 no iniciada.

## 2026-12-04 — checkpoint WIP de 2.1

Servicio temporal de tiempo jugado, día virtual 30 min (20/10), reajuste visible 998→620 con continuidad lógica, fecha sintética sin RTC y adaptación de eventos diarios, bayas, fans y TM semanal. Layout propio v16/AMND invariable; ABI 53/53, build final y pruebas dirigidas documentadas en `BUILD.md`. Pendiente: resolver el límite de 65.536 días sin eventos; 2.1 no está cerrada. No se iniciaron 2.2 ni sistemas consumidores futuros.

## 2026-12-04 — 2.1 WIP, decisión temporal y viabilidad

Registrada la decisión posterior a v3.3 de tiempo de juego (30 min/día, 20/10, reajuste 998→620). Inspección dirigida detectó dependencia del layout v16, campos temporales de 16 bits y lectores directos de horas visibles. Sin cambios funcionales, build ni pruebas; `PROJECT_STATUS.md` conserva el punto de reanudación. Fase 1 y su evidencia intactas.

## 2026-12-04 — cierre dirigido de 1.4

Conexiones Johto/Kanto, alojamientos de visitante y diálogos del hub del checkpoint WIP conservados; texto final del tour compilado y probado. Siete casos anteriores 161/161 en su ROM; caso de tour 13/13 en ROM final, con captura del texto. ROM final SHA-256 `1c0efc742bdf9ba8d675083d8721013bbf42837325af1857b9a892cc0f125640`, memoria estática en `BUILD.md`. Fase 1 cerrada solo para pruebas dirigidas; campañas completas y suite general pendientes. Sin cambio de diseño normativo ni formato de guardado.

# Registro de cambios

## 2026-12-03 — consolidación documental del roadmap v3.3

`ROADMAP.md` se establece como plan rector técnico de fases 0–10, con 1.0–1.3 cerradas y 1.4 pendiente de autorización. `AGENTS.md` explicita responsabilidades documentales; `DECISIONS.md` clasifica pendientes por fase; `PROJECT_STATUS.md` distingue el estado actual de checkpoints históricos. Se verificó cobertura RF-01–RF-37 y sincronización raíz/`game/`. Sin cambios de especificación normativa, código, build ni pruebas funcionales.

## 2026-12-03 — cierre de 1.3

Se preservó el inicio Hoenn/Abedul y el desbloqueo internacional del checkpoint WIP; se corrigió únicamente el bypass del shuttle del Frente Batalla con el gate compartido. Pruebas nuevas: introducción femenina 20/20, inicial/primer combate 44/44, Abedul/ferri/persistencia 33/33, shuttle bloqueado 5/5. Build incremental final código 0, ROM SHA-256 `33d8178573bda63830377e3f5f8091f3cd3e9deb7f78e0b2c4a454c62ef385fb`; v16/AMND y guardado intactos. C 4/4, masculino 17/17 y alcanzabilidad 214/107 previos conservados. Evidencia y límites en `BUILD.md`; no se inició 1.4.

## 2026-12-03 — cierre de 1.2

Sin cambios funcionales ni nuevo build. Añadidas pruebas dirigidas `GlobalTeamCenters.lua` (57/57) y `GlobalTeamOpenings.lua` (12/12). Se verificaron whiteout, centros y entradas originales hasta la llegada, conservando el equipo global y las cajas. El error inicial de identidad fue causado por la fixture de combate de depuración y se corrigió en la prueba. Documentados límites de 1.3/1.4 y conservadas evidencias. Commit y etiqueta local `adventura-1.2-stable`; `main` sincronizada con el remoto privado autorizado.

## 2026-12-03 — 1.2, entorno y validación parcial (histórico)

Copia operativa Ubuntu nativa completa; Git normalizado localmente y acceso al remoto privado verificado. Build incremental 1.2 aprobado; pruebas C 4/4 y Lua 65/65. No se modificó formato de guardado ni se inició 1.3. 1.2 permanece WIP.


## 2026-12-03 — 1.2 WIP

Rutas activas del hub y viaje adaptadas para conservar el equipo global y no depender de espacio libre en PC. Captura de salida mantiene identidades sin registrar equipos regionales. Build incremental interrumpido y pruebas pendientes; sin cambios de layout ni etiqueta estable.


## Preparación documental

- Original v3.1 conservado literalmente en DESIGN_MASTER.md.
- Bloques temáticos extraídos sin cambios; índice y comprobador incluidos.
- AGENTS.md operativo, prompt de arranque y plantillas preparados.
- Sin modificaciones al código del juego, sin compilación y sin auditoría técnica ejecutada.

En cada fase registrar fecha, commit, requisitos, archivos afectados, atribuciones, pruebas, impacto, bloqueos y decisiones.

## 2026-12-02 — Fase 0, inicialización y auditoría estática

- Clonada la base en `game/`, commit `2c690f10db1f39f1ca325109abee2d01911f8c59`; creada rama local `phase0-audit`, historial intacto y sin push.
- Copiados AGENTS.md, especificación íntegra, 32 extractos, auxiliares, prompt y verificador a la base sin sobrescribir archivos existentes. El `.gitignore` original mantiene AGENTS y `docs/*` locales/ignorados.
- Documentados requisitos RF-01–RF-37 y subidentificadores, arquitectura, guardado, capacidad estática, referencias y roadmap propuesto. Añadido plan manual complementario. Sin cambios de código ni motor, sin recursos importados; créditos preexistentes preservados.
- Pruebas: `verify_spec.py` pasó; `validate-host.py` informó 26/44 con cp1252 y 35/44 con UTF-8 (log guardado); `ValidateZoneStructure.py` y `ValidateConfigRules.py` pasaron directamente con UTF-8. `make modern -j8` no pudo iniciar: falta GNU Make. No hay ROM, hash ni medidas ELF; impacto incremental funcional/ROM/guardado: cero.
- Bloqueos y riesgos: toolchain ausente, incompatibilidades del validador con Windows, inconsistencia documental de save v14/v15, equipos recordados y vuelo libre frente a v3.1, y permisos de referencias sin verificar. D-01–D-12 y P-01–P-11 sin resolución. Fase 1 no autorizada.

## 2026-12-02 — Continuación de Fase 0 en Ubuntu

- Ubuntu WSL2 aportó GNU Make 4.4.1, GNU Arm 14.2.1, GCC 15.2.0 y Python 3.14.4. Se compiló la base sin cambios funcionales mediante `make modern -j8`; salida 0 y log completo en `phase0-build-ubuntu.log`. Se conservó el historial y no hubo push ni actualización de motor.
- ROM local de referencia `pokemonworld.gba`, 33 554 432 B, SHA-256 `cf832ddf361a8866ad4a7ff3a942d27e206d6ad8a4e6a5cf83f4825cf0f553eb`, commit `2c690f10db1f39f1ca325109abee2d01911f8c59`. No distribuida.
- ELF y mapa midieron ROM ocupada 23 333 768 B, EWRAM 239 468 B e IWRAM 28 212 B; estructuras y márgenes de guardado detallados en `MEMORY_BUDGET.md` y `SAVE_COMPATIBILITY.md`. Medidas dinámicas de VRAM/pila/heap y prueba de compatibilidad real de partidas siguen pendientes.
- `validate-host.py` pasó 44/44, `SavePatch.py --probe` 43/43 y paletas 4/4 en Ubuntu. `make check` compiló y ejecutó parcialmente, pero salió 15 (`Killed`); `verify.py smoke` compiló de nuevo en copia aislada y falló en bootstrap por CMake ausente. Ninguna de esas dos suites se declara superada; sus logs y punto de reanudación están en `BUILD.md`. Las pruebas manuales de campañas y guardado siguen pendientes.

## 2026-12-02 — Reanudación optimizada de Fase 0

- CMake 4.2.3 apareció en Ubuntu. Se identificó conversión CRLF del parche de mGBA en el clon Windows; una copia LF en `.cache/phase0-mgba-bootstrap/` permitió construir el emulador de pruebas fijado, sin modificar archivos rastreados ni recompilar la ROM.
- El smoke Lua pasó 4/4 casos y 88 aserciones. Pasaron además casos dirigidos de viaje (225/225), guardado/Continue tras viaje (292/292), almacenamiento regional (58/58), 50 rondas de corte/reinicio de guardado (149/149), iniciales por región (25/25) y primeros hitos de Kanto/Johto/Hoenn (8/8, 11/11 y 10/10). Evidencia archivada sin duplicar ROM/ELF.
- Una sonda de solo lectura registró 11 520 B asignados del heap en hub y 15 068 B con menú Inicio abierto, con retorno a 11 520 B. Sigue sin medirse el pico global de memoria gráfica/pila/heap.
- El intento filtrado mediante Make agotó 480 s preparando dependencias; el caso `Front anims work` ejecutado directamente sobre el ELF quedó en 1/97 hasta un límite de 420 s. `make check` global permanece sin aprobar. No se corrigió el motor ni se inició Fase 1.
- `AUDIT.md`, `BUILD.md`, `MEMORY_BUDGET.md`, `SAVE_COMPATIBILITY.md`, `PHASE0_MANUAL_TESTS.md`, `PROJECT_STATUS.md` y el roadmap se actualizaron para separar escenarios aprobados, limitaciones y recorridos completos pendientes de intervención humana. Las especificaciones literales siguen sin cambios.

## 2026-12-02 — integración documental v3.3

Verificado ZIP v3.3 (28 apartados, 32 bloques, 37 RF, SHA-256 42bffe81515ae80fa2512b630140f9872a18a7b6ff7992a433825cde49a9a4a0). Integrados maestro y extractos v3.3, históricos v3.1/v3.2 y AGENTS operativos en raíz y game. Reconciliados AUDIT, MEMORY_BUDGET, SAVE_COMPATIBILITY, ARCHITECTURE, DECISIONS, ROADMAP, PROJECT_STATUS, BUILD y plan manual sin reemplazar evidencias recientes. Sin código, compilaciones, pruebas nuevas ni publicación.

## 2026-12-02 — subtarea 1.0 y planificación 1.1

Retiradas del nivel documental activo las 33 copias idénticas v3.1; originales íntegros conservados en `historico/v3.1`. Archivos auxiliares de inicialización v3.1 comprobados, archivados y retirados de la raíz operativa. Corregidas rutas de `AGENTS.md` y referencias históricas de `AUDIT.md`; `ARCHITECTURE.md` etiqueta propuestas descartadas. `.gitignore` permite seguir solo instrucciones, Markdown y metadatos históricos explícitos, conservando evidencia binaria local ignorada. Roadmap aprobado como estructura y subdividido 1.0–1.4; contrato propio 1.1 planificado en `SAVE_COMPATIBILITY.md`. Sin código funcional, cambio de formato, build ni pruebas nuevas.

## 2026-12-02 — 1.1, checkpoint incompleto

Rama local de 1.1; v16 y marca `AMND` añadidas al final de SaveBlock2, verificación previa a admisión, aviso de formato ajeno y pines ABI/test actualizados. ABI previo 43/43 y posterior 44/44; build interrumpido por cuota durante compilación de objetos, sin ROM nueva. Makefile temporal restaurado. Código y logs conservados; no se inicia 1.2.

## 2026-12-02 — 1.1, reanudación y checkpoint WIP de validación

Build propio incremental terminado; `SavePatch.py --check`, pruebas de guardado/Continue, viajes, PC/huevo, cortes, rechazo de variantes incompatibles y recuperación de slot pasaron en los escenarios documentados. Se corrigieron `src/start_menu.c` y `src/save_dialog.c` para exigir aviso adicional de sobrescritura de partida rechazada, y se añadieron pruebas Lua de rechazo, recuperación y confirmación; `NativeRunner.py` fijó por hash una fixture v15 auténtica y otra v14 derivada. Build final código 0, ROM SHA-256 `74f228d5d8d209b1bc55edf332e25f6b00fcfb957cf2b14296dccb55424ee303`; Makefile restaurado. Evidencia y artefactos conservados. 1.1 permanece WIP por pruebas imprescindibles pendientes; sin cambios de 1.2 ni publicación.

## 2026-12-03 — 1.1, validaciones de persistencia (en curso)

Se reparó únicamente el inspector de `SavePatch.py` añadiendo offsets de warps de SaveBlock1; `--check` e inspección v16/v15 pasaron. Se creó una fixture desechable con objetos, correo e identidades regionales no triviales y una prueba Lua dirigida: guardado, reinicio y Continue 13/13, con postflight de flash. El filtro `test/save.c` se interrumpió antes de ejecutar casos; sin resultado. Makefile restaurado y objetos conservados. No hay ROM nueva, modificación de structs, investigación de sistemas posteriores ni inicio de 1.2.

## 2026-12-03 — filtro de guardado dirigido

`test/save.c` completó 8/8 casos PASS, código 0; Makefile restaurado. La ROM propia no se recompiló. La única decisión abierta para cerrar 1.1 es la aceptación de la cobertura alternativa ante la ausencia de fixture v14 auténtica. Se mantiene checkpoint WIP y no se inicia 1.2.
