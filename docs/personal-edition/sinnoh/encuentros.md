# Comparación de encuentros de Sinnoh

[La tabla](encuentros.tsv) recoge las 130 tablas principales de LiderMorti, [revisión 762efac5](https://github.com/LiderMorti00/sinnoh-pokeemerald-expansion/blob/762efac5/src/data/wild_encounters.json), desde MAP_ROUTE201, sin las 123 variantes de posjuego. La referencia son los archivos `<zona>/encounters.json` de [pret, pokeplatinum 25e2ded8](https://github.com/pret/pokeplatinum/tree/25e2ded837610b4e2606528beead512eaa8d4ef9/res/field/maps). Las propuestas quedan para revisión antes de CX-11.

- T indica tierra, S Surf, V Caña Vieja, B Caña Buena y M Supercaña. En la base las cañas usan 2, 3 y 5 posiciones. Las tasas de pesca de Platino son independientes y la base usa una sola. Mantener esta última evita cambiar la mecánica.
- Cada perfil indica especie y extremos de nivel por método, antes del escalado de `wild_scaling.c`. Los relevos de día y noche sustituyen las posiciones terrestres tercera y cuarta. Las diferencias de especies incluyen esos relevos. Los huecos distintos comparan las listas ordenadas de especie y niveles de la tabla ordinaria. Un guion indica ausencia de datos o de diferencias.
- Si varias zonas comparten mapa se muestra la unión y se marca el método si difiere en alguna. Para la segunda planta de la Vieja Mansión se agrupan el corredor y las habitaciones posteriores. En Cueva Retorno se comparan por grupo de pilar a título orientativo. La equivalencia física está sin comprobar. Se propone omitirla con Fuente Despedida y el lago vaciado.
- No hay tabla independiente para la Orilla Veraz ni para el Lago Valor seco en Platino. La Orilla Agudeza sí tiene tabla en Platino pero carece de fila propia en las 130. Conviene comprobar su mapa en CX-11. El Lago Agudeza sí tiene fila y le falta tierra en la base.
- Se comparan encuentros ordinarios, sin enjambres, radar, cartuchos insertados ni visitantes diarios. Las excepciones propuestas de miel y Gran Pantano se basan en `encounters_honey_tree.json` y `encounters_great_marsh_lookout.json`. Los eventos y las exclusivas de otras ediciones se proponen aparte. La asignación de iniciales sigue pendiente.

Se comprobaron los nombres contra `game/include/constants/species.h`, incluidos los alias de Shellos y Gastrodon. Hay 143 especies en la base y 152 en los perfiles y relevos de Platino comparados. Las nueve adicionales son Ariados, Banette, Clefairy, Cleffa, Kricketune, Ledian, Noctowl, Oddish y Snorunt.

## Aplicación en CX-11

Se cruzaron las 130 filas con los identificadores importados. Tienen mapa 124. Se excluyeron Fuente Despedida, las tres salas de Cueva Retorno y el Lago Valor seco según la propuesta. Tampoco existe `MAP_LAKE_VERITY_LOW_WATER`. El Lago Veraz conserva su propia tabla. La Orilla Agudeza tiene hierba y agua, pero no figura entre las 130 filas. Queda pendiente su asignación.

- Se mantienen las tasas GBA. Se añadió tierra al Lago Agudeza con tasa 30. La Ruta 204 une los niveles de norte y sur. El Gran Pantano reúne las especies y niveles de los seis sectores en un mapa, con los dos relevos nocturnos distintos. La planta alta de la Vieja Mansión comparte tabla.
- Al pasar las cañas de 5/5/5 a 2/3/5 se agrupan huecos repetidos de una misma especie desde el final y se conservan sus niveles mínimo y máximo. Las probabilidades por hueco son las del motor GBA.
- En `src/data/sinnoh_land.h` quedan los 60 pares de relevos de día y noche para CX-24. Los visitantes del Jardín Trofeo, los enjambres y la selección del Gran Pantano se aplican sobre las tablas ordinarias. No se activó el cambio horario global.
- Las excepciones que la ficha pide proponer (Glameow, Stunky, Feebas y Drifloon) no se han añadido a ninguna tabla ordinaria. Tampoco se han repartido iniciales ni se han sustituido especies en otras regiones.

## Traslado en CX-13

Los 98 cambios de [huecos.tsv](huecos.tsv) mantienen el método, el nivel y el peso de cada posición. La [rotación y los lagos](isla.md) cubren la pradera y los tres iniciales. La Orilla Agudeza usa la tabla de la Ruta 217 con sus relevos horarios. El enjambre sigue limitado a la ruta.

Para conservar las vías de captura del apartado 7.1 se aplican las fichas de las rutas 206 y 218. Stunky y Glameow ocupan respectivamente la séptima posición de hierba (5 %), antes repetida de Machop y Floatzel. Cherubi ocupa una de las tres posiciones de Combee en los árboles de miel. Se mantiene la tirada independiente de Munchlax. Drifloon ya tiene un encuentro en el Valle Eólico.

La auditoría de la Pokédex consulta las tablas de horarios, el Gran Pantano, los enjambres, el Jardín Trofeo y los árboles de miel de la ROM. Su recuento demuestra que existen vías de obtención en los datos. El acceso desde la campaña depende aún de los viajes y de las escenas de historia.
