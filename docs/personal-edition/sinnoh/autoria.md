# Procedencia y permisos de Sinnoh

Revisión de la [base de LiderMorti00 en 762efac5](https://github.com/LiderMorti00/Sinnoh-pokeemerald-expansion/tree/762efac5) frente a [RHH 1.17.0 en e8bd1cd7](https://github.com/rh-hideout/pokeemerald-expansion/tree/e8bd1cd7). Se compararon nombres e identificadores de objetos Git. La columna de integración identifica al responsable de la adaptación en la base. La autoría original y el permiso específico se consignan por separado. Los identificadores abreviados de las tablas se refieren a la base. En esta revisión no se incorporó ningún recurso.

## Mapas y gráficos

- Lider Morti explica en [PokéCommunity](https://www.pokecommunity.com/threads/sinnoh-pokeemerald-expansion.535472/) que trasladó sus mapas desde su base de Rojo Fuego y permite usar la base dando crédito. Los 22 grupos iniciales contienen 403 mapas, cada uno con diseño y guion. El commit `0aa6084c` documenta la ampliación con interiores, plantillas y referencias de Platino. [Inventario de conjuntos](autoria_tilesets.tsv) con 43 directorios. Respecto a RHH 1.17 hay 17 nuevos, 14 modificados y 12 idénticos. Esta comparación usa otra referencia que la de Adventura Mundi 1.16.4 del apartado 6.1.
- El autor enlaza [Hoenn FR Style](https://github.com/Jaizu/Hoenn_FR_Style/blob/fe1eb3ffe8bb4096bd79426d55a86ef4cb088810/README.md). Jaizu permite usarlo con créditos a Jaizu, Citrus Bolt, TheDeadHeroAlistair y Poffin_Case. Agradecimiento especial a Syreldar. La revisión de referencia de Jaizu usada en cada mapa está sin comprobar.
- En la [base anterior](https://www.pokecommunity.com/threads/pokemon-fr-with-sinnoh-region.530884/) se cita Sinnoh Legacy y el [paquete de nieve](https://whackahack.com/foro/threads/tiles-de-nieve-invierno.62667/). SoyUser documenta que Fanking Omega creó los gráficos de nieve y Splash los insertó. Falta confirmar qué piezas se conservan, sus permisos y los autores de las piezas de Sinnoh Legacy.
- [Inventario gráfico](autoria_graficos.tsv) con 580 archivos PNG, PAL y BIN nuevos o modificados en 30 directorios de `graphics/`. El commit `e52eb815` identifica el paquete «Overlworld» y gráficos de Rojo Fuego. `09f1df01` añade a Alecrán y Delos. `291a9b49` documenta 61 retratos de combate adaptados de hojas de DS, espaldas, fondos y Pokémon de mapa. `5f16cd30` identifica más sustituciones de Rojo Fuego. El nombre del paquete y la mención a recursos aportados por un usuario son insuficientes para atribuir cada dibujo.
- Las pantallas iniciales, la presentación y los elementos excluidos por S-01 y S-02 se inventarían solo para distinguir su procedencia. No forman parte de la selección de esta ola.

## Música

[Inventario de 47 pistas](autoria_musica.tsv). Se revisaron únicamente metadatos de los archivos `mus_dpp_*` en el [historial de la carpeta](https://github.com/LiderMorti00/Sinnoh-pokeemerald-expansion/commits/762efac5/sound/songs/midi). Se cotejaron las versiones de los objetos entre `f3c9e86b` y `ffb691ba` con las de `762efac5`. El registro de 37 pistas y el banco de instrumentos figuran en `daa613b7`. Las diez incorporaciones posteriores corresponden a `93f393d8`, `f39fcbc7`, `0a2e5fc9`, `5a67774c` y `ffb691ba`. Las 32 que menciona la guía como necesarias son una selección pendiente de cotejar con los mapas definitivos.

La referencia posible se da como disco.pista del [catálogo de Diamante y Perla](https://www.squareenixmusic.com/albums/p/pokemondiamond.shtml) cuando el nombre permite proponer una correspondencia. El crédito corresponde a esa referencia y la correspondencia con el arreglo sigue sin comprobar. El álbum acredita a Go Ichinose, Hitomi Sato, Junichi Masuda y Morikazu Aoki. Los [créditos de Platino](https://docs.pokeamice.com/credits/platinum/) identifican a Sato, Masuda e Ichinose. Para la Ruta 216 el catálogo presenta iniciales inconsistentes. No se atribuye la pista por conjetura. Faltan las fuentes de las secuencias, sus arreglistas y los permisos aplicables. No se descargaron pistas.

## Código y minas

[Inventario de código](autoria_codigo.tsv) con 151 archivos nuevos o modificados de código, datos y guiones comunes, fuera de las carpetas de mapas y sonido. El motor procede de [pret](https://github.com/pret/pokeemerald) y [Rom Hacking Hideout](https://github.com/rh-hideout/pokeemerald-expansion). Conservar los [créditos de la base](https://github.com/LiderMorti00/Sinnoh-pokeemerald-expansion/blob/762efac5/CREDITS.md). LiderMorti00 integra 1.17 en `f3c9e86b`, los sistemas regionales en `80d18a84` y los árboles de miel y encuentros diarios en `97513ad6`. La revisión de NPC de `291a9b49` cita también a [pret, pokeplatinum](https://github.com/pret/pokeplatinum). La licencia general de la base está sin comprobar. Las licencias de herramientas concretas solo cubren sus respectivos componentes.

La [propuesta 6692](https://github.com/rh-hideout/pokeemerald-expansion/pull/6692) de outside08, rama de volromhacking, se integró el 10 de noviembre de 2026 en [83dc0468](https://github.com/rh-hideout/pokeemerald-expansion/commit/83dc0468d65c6cef958eeca223b1ff4ea4a8c3f8). La [guía del minijuego](https://github.com/volromhacking/pokeemerald-expansion/wiki/Mining-Minigame) atribuye contribuciones directas a vol y psf (pkmnsnfrn) e indirectas a Skeli y sbird. El [código integrado](https://github.com/rh-hideout/pokeemerald-expansion/blob/83dc0468/src/mining_minigame.c) también cita a PSF y Skeli. El permiso para portar módulo, gráficos y efectos por separado a esta versión está sin comprobar. La fase de minas sigue siendo opcional.

## Lo que ya está publicado

Franer aprobó el 28 de diciembre de 2026 subir los mapas con créditos. Si un autor se opone, retirará el material o hará privado el repositorio.

La zona de Pueblo Hojaverde a Ciudad Jubileo trae 37 mapas, sus guiones y equipos de entrenadores, ocho tilesets, una puerta y 21 personajes y Pokémon de mapa. De los ocho tilesets y los 21 dibujos de mapa no se conoce el autor pieza a pieza. No trae música, retratos, fondos de combate, nieve ni nada de las minas.

## Personajes de combate

| Dibujo | Procedencia |
| --- | --- |
| Celia | Diseño de Franer. Pelo y ropa dibujados para Adventura Mundi sobre la Bella de Rojo Fuego y Verde Hoja. En el mapa, sobre Karen, de [Heart & Soul](https://github.com/PokemonHnS-Development/pokehns-expansion) |
| Juan | Frac y capa dibujados para Adventura Mundi sobre el cuerpo de Eusine, de Heart & Soul, y la cabeza de Norman, de Esmeralda. En el mapa, sobre Norman |
| Óscar | Traje, chaleco, bigote y bastón dibujados para Adventura Mundi sobre el Montañero de Esmeralda. En el mapa, sobre el Caballero y el hombre gordo de Esmeralda |
| Sara | Ropa, botas y chicle dibujados para Adventura Mundi sobre la Entrenadora Guay de Rojo Fuego y Verde Hoja. En el mapa, sobre la de Esmeralda |
| León, Maya, Bulgur y Quinoa, de espaldas | Pokémon Platino, de GAME FREAK, Nintendo y Creatures, tomados de [pret, pokeplatinum](https://github.com/pret/pokeplatinum). Son de 80 × 80 y aquí caben 64 × 64, así que se han acortado brazos y bufanda |
| Alecrán, Gaia, Fausto, Delos, Cintia, Roco, Gardenia, Brega, Mananti, Fantina, Acerón, Inverna, Lectro, Israel, Maya, León, Bulgur, Quinoa, Malta, Sémola y Maiza, de frente | Pokémon Platino, de GAME FREAK, Nintendo y Creatures, tomados de [pret, pokeplatinum](https://github.com/pret/pokeplatinum). Los de 80 × 80 se han acortado del cuello abajo para que quepan en 64 × 64. Maya y León llevan la ropa de Diamante y Perla |
| Clases de entrenador de Sinnoh, de frente: Entrenadores Guays, también con ropa de nieve, Artista, Bella, Ornitóloga, Criapokémon, Ciclista, Dúo de Élite, Caballero, Damisela, Camarera, Chica, Detective, Doncella, Niña Pokémon, Ruinamaníaco, Escolar, Esquiadores, Aristócrata, Pareja Joven y Padre e Hija | Pokémon Platino, de la misma fuente y con el mismo ajuste. Chica, Escolar y Camarera toman los colores de su miniatura del mapa, y la Doncella es la Camarera con otros colores. La reportera y el cámara son las dos mitades del dibujo de Esmeralda |
| Detective y Ornitóloga, miniaturas del mapa | El detective es Diego con el sombrero de la Aristócrata. La Ornitóloga conserva su dibujo, con los colores de su figura de combate |
| Lance, de espaldas | HeartGold y SoulSilver, en la versión de [Heart & Soul](https://github.com/PokemonHnS-Development/pokehns-expansion), con el pelo del color de su retrato |
| Aquiles, de espaldas | Cabeza, pañuelo, barba y cuello dibujados para Adventura Mundi según su dibujo oficial de frente, sobre la postura del Magno de Franer, más ancha. El brazo de los fotogramas de lanzamiento es el de Máximo, de Esmeralda |
| Magno, de espaldas | Dibujo de Franer, adaptado a los 16 colores del juego. En los tres fotogramas de lanzamiento, el brazo derecho es el de Máximo, de Esmeralda, con la manga de Magno |

No se ha usado ningún retrato de la base de Lider Morti. Como los demás dibujos oficiales del juego, las figuras de Rojo Fuego, Esmeralda, Platino y HeartGold pertenecen a sus autores y no tienen un permiso concreto.

## Contacto

| Autor | Qué hizo | Dónde escribirle |
| --- | --- | --- |
| Lider Morti | Base de Sinnoh | [Perfil](https://www.pokecommunity.com/members/lider-morti.560855/) e [hilo](https://www.pokecommunity.com/threads/sinnoh-pokeemerald-expansion.535472/) |
| Jaizu | Hoenn FR Style | [Repositorio](https://github.com/Jaizu/Hoenn_FR_Style) y [web](https://jaizu.moe) |
| Citrus Bolt, Poffin_Case y Syreldar | Hoenn FR Style | Sin encontrar. Preguntar a Jaizu |
| TheDeadHeroAlistair | Hoenn FR Style | Sin confirmar. Hay una [copia de su galería](https://art.cleberg.net/post/thedeadheroalistair/Project-Heliodor-Tileset-866752039) |
| vol y psf | Minas, sin incorporar | [vol](https://github.com/volromhacking), [psf](https://github.com/pkmnsnfrn) y el Discord que enlaza [su guía](https://github.com/volromhacking/pokeemerald-expansion/wiki/Mining-Minigame) |
| Skeli y sbird | Minas, sin incorporar | [Skeli](https://github.com/Skeli789). De sbird no hay enlace en la guía |
| Splash y Fanking Omega | Nieve, sin incorporar | Sin encontrar. Splash publicó en PokéCommunity |

**Estado de permisos.** [Borradores para Franer](permisos.md) pendientes de envío. Conservar las respuestas antes de incorporar material. Para cualquier componente sin permiso confirmado, dejarlo fuera o emplear recursos autorizados del proyecto.
