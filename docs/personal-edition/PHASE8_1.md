# 8.1 — Battle Net procedural

Base `49d9697b` (`adventura-7.9-stable`). RF-16, V32-11 y O-01. El alcance de este candidato comprende Nivel 50 y Little Cup. La cobertura de las modalidades por tipo queda pendiente de la decisión sobre los huecos siguientes.

## Auditoría de modalidades y fuentes

| Modalidad | Reglas de la base y fuente disponible |
|---|---|
| Simulador por Tipo | Combate individual de dos a cuatro Pokémon de un tipo elegido, con especies distintas, en nivel abierto. Los guiones dan 1 BP y pueden entregar un fragmento. |
| Racha de Torre | Misma familia de combates abiertos, con tipo sorteado por ronda. Siete victorias por racha, 1 BP por victoria y 5 BP adicionales al completarla. |
| Nivel 50 | Oponente de tres miembros a nivel 50. El equipo admitido del jugador no supera nivel 50. Los datos de campaña y varios equipos fijos del Frente Batalla aportan tríos compatibles. |
| Monotipo | Trío rival del tipo elegido, con niveles abiertos. El equipo del jugador debe cumplir el tipo. |
| Little Cup | Trío rival al nivel 5 de especies de etapa inicial que todavía evolucionan. El equipo del jugador cumple nivel y etapa. Los datos de campaña aportan tríos compatibles. |
| Simulación de líderes | 24 líderes en sus tres regiones. Al coronarse en la región, el terminal reutiliza el equipo e IA de revancha y abona 2 BP por victoria. |
| Revanchas y mostradores | Se conservan fragmentos, piedras de firma, fichas, vendedores, récords y guardas originales. |

La auditoría leyó los registros enlazados de `gTrainers`, `gTrainerRematches` y `gSpeciesInfo` con los tamaños y offsets comprobados mediante DWARF. Aplicó tamaño, formato individual, especies distintas, lista de exclusión y coincidencia de tipo a todos los integrantes. Los equipos de campaña sin composición fija, los dobles y las listas con integrantes pendientes de sorteo quedan fuera del selector. Entre las tablas normales y de revancha, 195 tríos pasan los filtros de especie y tamaño de Nivel 50, de los que 30 también pasan el requisito de especie de Little Cup. La creación al nivel efectivo aplica la adaptación de movimientos de 4.2 donde corresponda.

El Frente Batalla conserva sus repertorios originales. Los 316 `monSet` de la Torre tienen de 5 a 100 posibles integrantes. Los de las tiendas tienen de 5 a 14. Esas listas generan equipos por integrante y quedan fuera de O-01. Los equipos de insignia de los Ases ya están definidos como tríos y se reutilizan cuando cumplen las reglas del simulador. La Fábrica elige sus integrantes en juego. Su trío de reserva comparte las tres especies con el equipo fijo de Máximo de `battle_partners.party`. El selector utiliza el registro original de Máximo, con sus propios movimientos y objetos.

### Tipos sin equipo compatible

| Modalidad | Hueco al exigir equipos completos y las reglas actuales |
|---|---|
| Simulador por Tipo | Dragón. Hay combinaciones con Pokémon repetidos o equipos de un tamaño diferente al formato. |
| Racha de Torre | Dragón puede salir en el sorteo de tipos y tiene el mismo hueco. |
| Monotipo | Fantasma, Hielo, Dragón y Siniestro carecen de un trío individual con tres especies distintas. Acero dispone del trío fijo de Máximo. |

Las tres modalidades de la tabla conservan su selector existente en el candidato. La decisión solicitada es si mantenerlo solo en los tipos sin cobertura, mantener las tres modalidades como están o aportar equipos completos compatibles. Las revanchas y simulaciones de líderes mantienen los equipos y desbloqueos originales.

## Implementación y pruebas

Las salas fijas sortean una referencia a un equipo completo elegible. El selector usa las tablas enlazadas del proyecto y una sola pasada de muestreo. El cargador original preserva composición, orden, objetos equipados y atributos del equipo. Los niveles se aplican con la rutina de escalado compartida. Los nombres de estos rivales reproducen los originales o combinan un nombre existente de género compatible con el par clase/sprite de un entrenador existente. La selección de la batalla vive en memoria temporal. Se conserva la IA de los equipos de campaña cuando está definida y la IA de instalación para los equipos sin una propia.

Las pruebas usan copias de una partida propia de 7.9. El equipo y los PS durante la pelea se preparan en la copia de prueba para acortar las secuencias. La entrada a las salas, los niveles, la entrega de EXP y BP, la derrota, la curación, la repetición y Guardar/Continuar siguen los caminos del juego. Dos ejecuciones independientes con la misma semilla reproducen la selección y movimientos. Los viajes se ejecutan con el Pase y las puertas reales del Hub.

| Caso en el candidato | Resultado |
|---|---:|
| Nivel 50, rivales de campaña, dos combates consecutivos y Guardar/Continuar | 8/8 |
| Nivel 50, equipo de un As del Frente Batalla (semilla 19), con especies, orden, objetos y movimientos exactos | 8/8 |
| Little Cup, victoria con la semilla 91 y repetición desde la misma partida | 6/6 y 6/6 |
| Little Cup, derrota, curación y ausencia de premio | 6/6 |
| Rechazo de un nivel 51 y de una especie evolucionada en Little Cup | 2/2 y 2/2 |
| Simulador por Tipo a nivel 100, adversarios 85–100, 1 BP y techo de EXP | 4/4 |
| Monotipo original, tres rivales del tipo elegido, escalado y derrota sin premio | 4/4 |
| Racha original, siete rondas con 7 BP más los 5 BP de bonificación | 10/10 |
| Regresión de escalado, Simulación de líderes y Frente Batalla | 70/70 |
| Pase del Hub, viajes regionales y Guardar/Continuar con servicios domésticos activos | 19/19 |
| **Total de aserciones ejecutadas** | **145/145** |

El recuento incluye la repetición de la semilla 91 y la verificación de casos existentes. El triunfo de Monotipo comparte el guion de premios de las otras dos salas. El caso nuevo de Monotipo verifica el ingreso y la derrota. Las pruebas de victoria y derrota usan los valores de PS preparados para resolver los turnos, y comprueban los abonos, la curación y el retorno por los guiones reales.

La compilación utiliza `make modern -j8` desde `game/`. Los tests nuevos usan `test/overworld/lua/BattleNetProcedural.lua` mediante el runner nativo con un bundle inmutable. La partida de origen es `.cache/phase7-9-final/travel.raw.sav`, SHA-256 `502d98214e00f6811da65b15e325a6158460b7715d8fcd2fb29fee36a14beb87`. [Informe de la Fase 7](PHASE7_CLOSE.md)

```sh
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/phase8-1/reproduction
python3 test/overworld/NativeRunner.py run test/overworld/lua/BattleNetProcedural.lua \
  pokemonworld.gba .cache/phase7-9-final/travel.raw.sav --bundle .cache/phase8-1/reproduction \
  --case-name fixed-frontier --env PW_BNET_SEED=19
```

`PW_BNET_ROOM` elige `lv50` (predeterminado), `lc`, `scale100`, `monotype` o `streak`. `PW_BNET_LOSE=1` selecciona derrota en una sala fija, y `PW_BNET_REJECT=1` prueba sus condiciones de acceso. Los logs, las copias de prueba y los artefactos permanecen en la caché local.

## Recursos y guardado

| Recurso | 7.9 | Candidato parcial | Diferencia |
|---|---:|---:|---:|
| ROM enlazada | 23.184.448 B | 23.185.424 B | +976 B |
| EWRAM | 239.492 B | 239.492 B | 0 B |
| IWRAM | 28.204 B | 28.220 B | +16 B |
| SaveBlock2 | 3.900 B | 3.900 B | 0 B |
| Margen de SaveBlock2 | 68 B | 68 B | 0 B |

Se conservan los tamaños y offsets del guardado. ABI **82/82**, constantes **26/26** y exclusión de Arceus **18/18**. Tras Guardar y Continuar en el mostrador, las generaciones 23 y 24 conservan v16/AMND, **14/14 sectores por slot**, checksum regional correcto, cartera y banco. La generación 24 conserva el BP obtenido en el combate.

| Artefacto | SHA-256 |
|---|---|
| ROM | `ef69a0debfbacd0b85a05a5e746529b9deb64fe703d58b5ce79ccab927c96312` |
| ELF | `473a2394792f526ed59af5dd595b2d10554ee983960bbf148e49772e7f189b2e` |
| Mapa de enlace | `b61f6e610048a3d7709e394c61ea337452dc381ebb773cf3e4a3b1b0671f5a47` |
