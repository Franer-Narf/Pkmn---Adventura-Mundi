# Revisión de la ROM española

Franer pide una comprobación intensa de la ROM española. Está terminada el 23 de diciembre de 2026. Falta la prueba en partida de una persona.

## Textos

Se han leído los textos de la ROM española y se han corregido 208: Pokédex, movimientos, habilidades, objetos, bayas, menús y diálogos. La mayoría eran nombres que no coincidían con los oficiales, concordancias y frases traducidas de forma literal. Las comprobaciones de idioma, de ancho y de nombres de `tools/localization/` quedan sin avisos.

Una segunda lectura, después de ver los textos en pantalla, rehace otros 179: las frases del Pokémon que acompaña a la persona, que sonaban a traducción literal, los avisos del Frente de Batalla cuando el equipo no vale, que se cortaban y decían «Los HUEVOS y hay especies que no valen participar», y varios mensajes de combate.

Una compilación de prueba avisa cuando una letra queda fuera de su ventana, y con ella se repiten todos los recorridos. Hasta ahora ha encontrado:

- El botón del equipo, en todos los combates, ponía «POKMON»: su fuente no tiene la «é» minúscula. Ahora pone «POKÉMON». También faltaba la «¡» de «¡LUCHA!», y `check.py` rechaza desde ahora las letras que esa fuente no tenga.
- «ACERCARSE» tapaba el borde de su botón en la Zona Safari. Ahora pone «AVANCE».
- Las 20 descripciones de los tutores de movimientos del Frente se cortaban a mitad de frase.
- El aviso de que el banco no está disponible perdía el punto final.
- La pregunta del Recordador de Movimientos perdía las últimas letras.
- En el PC, un Pokémon de nivel 100 perdía el rótulo del nivel.
- El aviso de autoguardado, «Precisión» en la mochila y la columna «FIJAR» de la consola del chalet se cortaban.

Mirando las pantallas una por una aparecen fallos que esa compilación no detecta:

- El cartel de habilidad ponía el nombre con la posesiva inglesa: «Gyarados'» o «Pikachu's».
- Los objetos sin plural propio añadían una «s»: «Pocións», «Revivirs». `items.h` tiene ahora el plural de los 527 y cada uno se traduce.
- El saldo del banco se escribía encima de «Saldo en el banco». Ahora pone «En el banco».
- En la consola del chalet, los valores tapaban los nombres de las características, y cada fila cortaba la de arriba.
- 30 megapiedras no tenían su nombre oficial: «Mewtwoita X», «Lucarita», «Raichunita X». «Scovillainita» sigue la misma regla, pero no se ha encontrado su nombre publicado.

Los mensajes que se completan con un número o un nombre necesitaban otra lectura, porque solo fallan con el dato puesto:

- Las Bayas: «recogió el 3 Bayas Peragu», «una Zreza ha brotado». Se rehace todo el bloque de plantar, regar y recoger.
- Sacar y tirar objetos en el PC, renovar el repelente, subir PS o PP con una vitamina y cambiar los objetos de dos Pokémon («Pikachu Poción y Snorlax Restos fueron cambiados»).
- En la agenda del móvil, «Prof. Abedul» perdía la última letra.

En una última lectura se corrigen además:

- Las cifras con formato inglés de los premios del Campeonato Mundial y del casino: «30,000,000¥» es ahora «30.000.000¥».
- El rótulo «Fichas» de la sala de premios de Ciudad Azulona, que se emborronaba al abrir dos listas de premios porque eran una casilla demasiado anchas. `widths.py` avisa desde ahora si una lista vuelve a pasarse.
- Varias frases que trataban en masculino a una protagonista.

## Campañas en español

Las campañas automáticas llegan al final de cada región. Las que llevan la nueva dificultad usan también la nueva experiencia.

| Campaña | Protagonista | Tramos | Dificultad |
| --- | --- | --- | --- |
| Hoenn | Chico | 87 de 87 | Anterior |
| Hoenn | Chica | 87 de 87, con un reintento | Nueva |
| Kanto e Islas Sete | Chico | 83 de 83 | Nueva |
| Johto | Chica | 85 de 85 | Anterior |
| Johto | Chico | 85 de 85, sin reintentos | Nueva |

Las campañas usan un equipo preparado para la prueba, así que no dicen si la dificultad resulta agradable.

## Quién habla

Se ha cruzado cada texto con el dibujo del personaje que lo dice: 2908 textos de mujeres y 5769 de hombres, más las llamadas y las fichas del POKéNAV. Se han corregido 23 frases con el género cambiado.

`GetTrainerClassNameByGender` da la clase en combate, en el POKéNAV y en la ficha de la Cúpula Batalla. La única clase española que cambia con el sexo y que llevan mujeres es «ENTRENADOR». Las demás tienen una clase femenina propia («NADADORA», «CHICA») o valen para los dos («LÍDER», «ENTRE. GUAY», «POKéGUARDA»).

`DomePlayerCard` abre la ficha de «censurada» y la de «censurado». `PersonalNameTyped` comprueba «ENTRENADORA» y su nombre y «ENTRENADOR» y su nombre en el primer combate.

## Recorridos en español

Los recorridos de mGBA buscaban frases en inglés, así que casi nunca se habían pasado sobre la ROM española. `test/overworld/EnglishTextMap.py` genera, a partir de `localization/es/`, una tabla que relaciona cada texto español con el inglés. Con esa tabla, cada recorrido lee la pantalla española como si fuera la inglesa, sin tocar el juego.

Desde `game/`:

```bash
python3 tools/localization/build_es.py -j8
python3 test/overworld/EnglishTextMap.py /tmp/es2en.lua
python3 test/overworld/NativeRunner.py bundle --rom build/es/adventuramundi-es.gba \
  --elf build/es/adventuramundi-es.elf --out /tmp/es
python3 test/overworld/NativeRunner.py run test/overworld/lua/RECORRIDO.lua \
  /tmp/es/adventuramundi.gba --bundle /tmp/es --out /tmp/salida \
  --case-name RECORRIDO --env PW_TEXT_MAP=/tmp/es2en.lua
```

Los cultivos, la cama, el PC, el banco y la consola de la casa ampliada vuelven a tener recorridos obligatorios: `PrivateGardenCrops`, `PrivateChaletServices` y `PrivateChaletStats`.

## Entrega de la v2.2

Compilada desde `c6cf92f6`. `adventuramundi-es-play.gba`: SHA-256 `1080320d6db69c4ed21c25006d951be5a6832e54273bd3996b8d9aa65919ca34`.

| Prueba | Resultado |
|---|---|
| Los 426 recorridos obligatorios, en la ROM española de pruebas de `8b56d2f8` (`8a24393784dd705225a2a58800a27ac850d92d5078b2c71d45135d0169242ed2`), que solo se diferencia en el menú de cada Pokémon | Pasan todos |
| Los 66 obligatorios que usan el menú de Pokémon, con `PartyActionWrap`, que es nuevo, en `c6cf92f6` | Pasan todos |
| `PlayRomNoDebugMenus`, `PartyActionWrap` y `VsSeekerRematch` `gym`, en la ROM para jugar | 10 de 10, 35 de 35 y 18 de 18 |
| Partida de la v2.1, en la ROM para jugar: continuar, caminar con veneno y quemadura, guardar y volver a continuar | 23 de 23. Conserva nombre, dinero, equipo, cajas, Pokédex y sitio |

`VsSeekerRematch` `koga` no termina en la ROM para jugar: el combate automático agota su tiempo con los equipos nuevos. La frase de antes del combate sí sale. No está en la lista obligatoria.

**Sonido en Lemuroid.** No se ha cambiado nada en la ROM. Con estados guardados en la misma versión, el sonido vuelve siempre en el emulador que usa Lemuroid, en más de 200 cargas con la v2.1. No se ha probado en un móvil. Un estado guardado con otra versión de la ROM sí puede dejar el juego mudo, congelado o en negro. Al cambiar de versión hay que guardar desde el juego y entrar con «Continuar».

## Resultado de los recorridos

Sobre la ROM española de pruebas de la v2.2 sin los Pokémon de la isla (`ea9a00b3`, SHA-256 `238a32878df1b9d3b441bf4b89078dad4f37996e2917576510be8041a1c3e7ea`) pasan los 425 recorridos obligatorios. Seis se han adaptado y ninguno señalaba un fallo del juego:

- `TowerMultiRoomMenu`, `TowerMultiRoomBoxes`, `BattleBgMultiIntro` y `PyramidSummaryRelearn` seguían pulsando A en la sala de compañeros de la Torre y volvían a hablar con la encargada una y otra vez. Con los textos nuevos, los tiempos coincidían siempre.
- `GoldenrodPrizeClerk` distinguía dos frases inglesas que en español son ya la misma.
- `CutGrassStubble` no encontraba ningún combate al pisar la hierba del Bosque Verde, porque los Pokémon del mapa llegaban antes. Ahora deja de sacar Pokémon del mapa tras 100 pasos, y el combate de la hierba sale.

Los 415 recorridos obligatorios pasan sobre la ROM española definitiva. De los 21 que no pasaban en la primera vuelta, ninguno señalaba un fallo del juego. Se han adaptado así:

- Los que comparan una palabra o una casilla de la pantalla usan la española cuando la ROM está en español (`F.lang` y `F.spanish` en `lib.lua`).
- Los que interrumpía un Pokémon salvaje del mapa lo impiden mientras preparan la escena (`F.holdWildSpawns`).
- Los que se quedaban sin tiempo tienen un límite mayor, porque los textos duran más en español.

Sobre la ROM española de pruebas de la v2.1, compilada desde `cdd24d1a`, pasan los 424 recorridos obligatorios. Dos fallaron en la primera vuelta y ninguno señalaba un fallo del juego:

- `OweApproachLatency` usa un Mewtwo de nivel 100 que ganaba siempre. Con los equipos nuevos perdía combates y acababa en otro mapa, o un Gengar le anulaba el único ataque que sabía elegir. Ahora los combates duran un turno y pasa 12/12 con cuatro recorridos distintos.
- `BattleYesNoFrames` no reconocía «Take Down» ni «Razor Leaf» en la ROM española por el espacio del nombre. Ahora no lo tiene en cuenta y pasa 228/228.

`RegionalTournaments` es manual y suponía que cada rival llevaba su equipo escrito. Ahora acepta los Pokémon evolucionados y añadidos, que también salen en los campeonatos, y pasan los cinco. Pasan además la boda, la compra de la isla y los cuatro recorridos de la ROM para jugar.

Sobre la ROM española de pruebas de la v1.8 pasan los 423 recorridos obligatorios. Tres fallaron en la primera vuelta y ninguno señalaba un fallo del juego:

- `HofSharedCap` y `HofDexNumbers` buscaban el Salón de la Fama en la fila que tenía antes de que el PC enseñara el banco. `HofDexNumbers` y `GateRecallTrades` llamaban además a una función del juego por un número que había cambiado, y ahora lo toman de la ROM.
- `CutGrassStubble` falló una vez en un salto de mapa que hace la propia prueba, y pasó entero al repetirlo.

`HofKantoFrames` tenía el mismo problema de la fila y se corrigió antes de que le tocara. `GateRecallTrades` es manual y no pasa: cruza las puertas del Hub sin las ligas que ahora hacen falta.

Aparte pasan también la boda con chico y con chica, la compra de la isla y los cinco campeonatos. En las versiones de la v1.3 a la v1.7 pasaron los 422 recorridos que había entonces. `FamilyBattleOptions` falló antes en una compilación intermedia de la v1.3, porque el Terremoto de la revancha de Petra debilitaba ahora al Pokémon de la prueba. La prueba le da más PS. `PlayRomNoDebugMenus`, `PersonalNameTyped`, `HoennStart` y `HoennStartFemale` pasan también en la ROM para jugar.

Con la dificultad de `0bad377b`, la partida automática completa Hoenn, Kanto y Johto con ayudas. Johto se atascó una vez en la Ruta 39, por un fallo de la prueba al moverse, y se retomó desde ese punto. Sin ayudas ganó a los ocho líderes de Hoenn: perdió tres veces en el gimnasio de Petra, una en el de Norman, una en el de Vito y Leti y dos con Sixto, donde se paró. Esa partida es anterior a los equipos de `d5bb017d`.

Con los seis grupos de dificultad de la v1.5 (`dae795c6`), la partida automática sin ayudas ganó otra vez a los ocho líderes de Hoenn. Perdió cuatro veces en el gimnasio de Marcial, cinco en el de Norman, dos en el de Alana y una en el del octavo líder, y ninguna en los otros cuatro. Llegó a la Liga con niveles 54 a 58, donde ganó dos veces a Sixto y perdió cinco combates, tres con Sixto y dos con Fátima. Se paró ahí, sin terminar la Liga.

La vuelta anterior dejó dos fallos de 414, los dos de la prueba:

- `AdventuraKantoStarter` perdía a veces el combate contra el rival de Kanto y no sabía elegir al siguiente Pokémon. Ahora el inicial aguanta, como en la prueba de Johto.
- `Companions` comparaba los diálogos de «censurada» con su traducción inglesa y se quedaba sin tiempo. Ahora lee las letras de la ROM y comprueba siempre el nombre en combate: 660/660 en español y 662/662 en inglés.

`PersonalNameTyped` es nuevo: empieza partidas escribiendo «censurada», «censurado» y Nuria en el teclado del juego y llega hasta el huevo de Eevee. También pasa en la ROM para jugar.

La partida automática empezó diez veces con cada uno de esos nombres y siempre llegó a la Pokédex. Sin ayudas, y con una versión anterior de la misma dificultad, completó Hoenn hasta el Alto Mando y ganó a Sixto y a Fátima. Se quedó en Nívea: perdió ocho combates con un equipo de nivel medio 47 a 55. Esa partida elige mal los movimientos y los objetos, así que no mide la dificultad para una persona.

`check.py`, `widths.py`, el inventario de textos y la exclusión de Arceus pasan sobre la misma ROM.

## Lectura de la v2.2

Franer pide el 25 de diciembre de 2026 revisar la traducción para mejorar los textos. Se han leído enteros los textos propios del juego, unos 725 000 caracteres. El resto viene de Pokeemerald Base Hispana y se ha repasado con búsquedas. Cambian unos 600 textos:

- **Un solo pasado.** Unos avisos decían «ha recibido» y otros «recibió». Los que cuentan algo que acaba de pasar van ahora en pretérito perfecto: «¡Pikachu ha usado Rayo!», «¡Pikachu se ha debilitado!», «{PLAYER} ha recibido la MEDALLA PIEDRA». Los concursos y los programas de televisión conservan «Intentó asustar…», porque narran.
- **Nombres en mayúsculas.** «LIGA Pokémon» y «LIGA POKéMON» convivían. Queda la segunda, también en gimnasios, centros, tiendas, concursos, guardería, lotería y noticias.
- **Restos de inglés.** El «Pase del Hub» es el «Pase Mundial», «HUB DE TRÁNSITO MUNDIAL» es «TRÁNSITO MUNDIAL» y los «stats» son «características». En movimientos y habilidades se abrevia en «caract.» cuando no cabe.
- **Frases literales.** Los líderes ya no saludan con «¡Quien ganó la LIGA!», sino con «¡Has ganado la LIGA!». Cambian también «Esperamos que destaques», «¡Derribado en llamas!», «¡No hay sed!» o «Estaba bajo una posesión».
- **Nombres que no coincidían.** HALL DE LA FAMA, REY del KÁRATE, REVISTA FAN POKéMON, BOLSILLO DE BAYAS y el lema del TEAM ROCKET.
- **Pausas a mitad de frase.** 18 diálogos de Johto cortaban la frase al pasar de página.
- **Ganar experiencia con caramelos.** El aviso del equipo no cabía en su ventana con nombres largos. Ahora ocupa dos líneas.

`check.py` y `widths.py` pasan sin avisos sobre los textos cambiados.

## ROM para jugar

La ROM de pruebas abre menús que pueden estropear una partida si se pulsan por accidente: R + START en el mapa, SELECT en combate y SELECT en la ficha de un Pokémon. `build_es.py --play` y `make modern DEBUG_MENUS=0` hacen la misma ROM sin ellos. `PlayRomNoDebugMenus.lua` pasa 10/10 en esa ROM y detecta los menús en la de pruebas.

| ROM | SHA-256 |
| --- | --- |
| `adventuramundi-es.gba` | `01d86fe717927ed79bc04b9836af6a89f411a6d3f559fda95c7837318f66de26` |
| `adventuramundi-es-play.gba` | `dd1734d505c21d98503c9e19b23c5cb929acc32e47acb2c16593db14a8b68c04` |

Son las de la v2.1, y el menú principal muestra ese número. Una partida de la v2.0 continúa en ella. La v2.0 para jugar, anterior a los diálogos de las revanchas y a la dificultad nueva, es `b9d5559a85b8ef86178fff64259bba6742aeeaa923cdd4f9624cc4407c9adee4`, sale de `a220ed23` y continúa las partidas de la v1.9. La v1.9 para jugar, anterior a los retoques del armario y de la pantalla del nombre, es `cc6b6d4b521532798e5077a6ed0bd33561a1f8d7895771d519159edbf79da810` y sale de `a0199799`. Con una partida anterior a la v1.9 conviene empezar de nuevo: puede detenerse si guarda un Pokémon retirado. La v1.8 para jugar, anterior al límite de la 4.ª generación, es `f60426a2ad4ab72d6de30793e604ca7f1a6ec45ad2ed9e36ee263d65233089e0` y sale de `0cf4e38f`. La v1.7 para jugar, anterior a la boda y a los cambios de la isla, el surf, el buceo y el PC, es `883a3e75b637dd5e9f575424a01730c9b536a37dca44bef7893bf5c191e3a13a` y sale de `ebf2d170`. La v1.6 para jugar, anterior a los pagos con efectivo y banco y al armario de Villa Raíz, es `6f467288c6fd112c0e0b3dd8993ee9a37048a29563a6bbaf1057ce02c4091aa1` y sale de `287cea6d`. La v1.5.1 para jugar, anterior a las nueve apariencias, es `aad8a06ebfc87e7480d3efe8d101c881c561a8ffc45da5265dad1224a6a2709a` y sale de `c72cdd3e`. La v1.4 para jugar, anterior a los seis grupos de dificultad y a la ropa de «censurado» y «censurada», es `e836b4d12018b0d68ad7c61526e2b5592822d011a2d91693c2993c1d4ca38046` y sale de `3f98b8ac`. La v1.3 para jugar, anterior al banco activo desde el inicio, es `2ab511793d81b131240301746815ac73b2a461270f841d212291b996145d0ded`. La v1.2 para jugar, anterior a los IV y EV de los entrenadores, es `d654dc01c95b3e33ec5c71b700e6e342cf70de5d219edb46e44c191caa9d910c` y sale de `f8d3ba52`. Hasta la v1.8, una partida guardada dentro del juego en Ciudad Petalia con las copias anteriores seguía en la nueva, con el mismo equipo, el mismo nombre y los mismos avances, y se puede volver a guardar. Con una partida de la v1.3 se ha comprobado también que conserva el efectivo y recibe la cuenta abierta y vacía. El Lati@s inicial recibe Dragoaliento al continuar. Los estados rápidos del emulador no sirven entre copias distintas.
