# 8.1 — Battle Net procedural

RF-16, V32-11 y O-01. Base estable `49d9697b` (`adventura-7.9-stable`). La ampliación parte del candidato `86c4da3e` (`adventura-8.1-battle-net-WIP`), que incorporó equipos completos a Nivel 50 y Little Cup. La autorización posterior completa los huecos de los formatos por tipo y excluye legendarios y singulares de todos los adversarios procedurales.

## Modalidades y fuentes

| Modalidad | Selección y reglas conservadas |
|---|---|
| Simulador por Tipo | Sortea el tamaño de dos a cuatro y selecciona un equipo completo del tipo elegido y de ese tamaño. Mantiene el escalado del 85–115 %, 1 BP por victoria y la posibilidad de fragmento. |
| Racha de Torre | Sortea tipo y tamaño en cada ronda. Cada victoria vale 1 BP y completar las siete rondas añade 5 BP. |
| Monotipo | Utiliza un trío completo del tipo elegido a nivel abierto. Conserva la restricción de tipo del jugador y los 2 BP por victoria. |
| Nivel 50 | Trío rival a nivel 50 y límite de nivel 50 para el jugador. Conserva la selección del candidato previo. |
| Little Cup | Trío rival a nivel 5 de especies de etapa inicial que todavía evolucionan. Conserva la selección y restricciones del candidato previo. |
| Simulación de líderes y revanchas | Mantienen equipos, IA, desbloqueos y recompensas originales. |

La auditoría inicial identificó huecos en Dragón para Simulador por Tipo y Racha de Torre y en Fantasma, Hielo, Dragón y Siniestro para Monotipo. Al separar los equipos de dos, tres y cuatro se encontraron otros huecos de tamaño en Acero, Tierra, Roca, Psíquico y Hada. Se cubren las **54 combinaciones de tipo y tamaño**. Dragón tiene dos plantillas para cada uno de sus tres tamaños. Fantasma, Hielo, Dragón y Siniestro tienen al menos dos tríos compatibles.

El selector utiliza equipos fijos de `gTrainers`, equipos de insignia de los Ases del Frente Batalla y el equipo fijo de Máximo de `battle_partners.party`. Los 316 repertorios de la Torre contienen de 5 a 100 posibles integrantes. Los de las tiendas tienen de 5 a 14. Esos repertorios individuales quedan fuera del sorteo de equipos enteros. Las **22 plantillas nuevas** de `battle_net_templates.h` fijan de antemano el orden de los sets existentes de `gBattleFrontierMons` y la referencia al perfil del rival. Reutilizan movimientos, objetos, naturalezas, EV, nombres, clases y sprites. Se incluyen solo en formatos por tipo. El cargador aplica la adaptación ordinaria de movimientos del motor al nivel obtenido.

El filtro comprueba el equipo completo antes del sorteo. Si un miembro tiene una especie inválida, inhabilitada, legendaria, singular o vetada por el Frente Batalla, el equipo entero queda fuera. La comprobación de los datos enlazados identifica seis equipos fijos de Ases excluidos por legendarios y valida los movimientos de las plantillas nuevas contra los repertorios actuales. Esta política se limita al selector procedural. Latios puede seguir entrando en Monotipo Dragón como miembro del equipo del jugador.

## Validación

El verificador de equipos recorre los datos enlazados, verifica la legalidad de las 22 plantillas y comprueba los 54 pares. Las pruebas de mGBA usan las interfaces originales y una copia de una partida propia de 7.9. La preparación de la partida fija el equipo y acorta el combate mediante PS instrumentales. La selección de oponentes, el escalado, los desenlaces, la experiencia, los premios y el guardado pasan por el juego.

| Casos de la ROM final | Resultado |
|---|---:|
| Simulador Dragón con dos, tres y cuatro miembros (semillas 1, 2 y 3), victoria y techo a nivel 100 | 12/12 |
| Monotipo Fantasma, Hielo, Siniestro y Acero, incluyendo derrota y retorno sin premio | 16/16 |
| Monotipo Dragón con Latios del jugador, victoria y abono de 2 BP | 5/5 |
| Racha de siete rondas con primer rival Dragón (semilla 39), 7 BP y 5 BP de bonificación | 10/10 |
| Nivel 50 con un equipo de campaña y uno del Frente Batalla, repetición y Guardar/Continuar | 16/16 |
| Little Cup, dos ejecuciones reproducibles con la semilla 91 y rechazo de especie evolucionada | 14/14 |
| Regresión de escalado, Simulación de líderes y Frente Batalla | 70/70 |
| Viajes por Hoenn, Johto y Kanto y Guardar/Continuar | 19/19 |
| **Total en mGBA** | **162/162 en 16 casos** |

La sonda ABI verifica 82/82 valores y 26/26 constantes. La exclusión de Arceus pasa 18/18. Dos generaciones de guardado de las pruebas conservan v16/AMND, 14/14 sectores por slot, checksum regional, cartera y banco.

## Recursos

| Recurso | 7.9 | 8.1 | Variación |
|---|---:|---:|---:|
| ROM enlazada | 23.184.448 B | 23.185.560 B | +1.112 B |
| EWRAM | 239.492 B | 239.492 B | 0 B |
| IWRAM | 28.204 B | 28.228 B | +24 B |
| SaveBlock2 | 3.900 B | 3.900 B | 0 B |
| Margen de SaveBlock2 | 68 B | 68 B | 0 B |

Las 22 plantillas ocupan 264 B de referencias en ROM. El cambio usa memoria volátil y conserva el tamaño físico del guardado y todos sus offsets.

| Artefacto | SHA-256 |
|---|---|
| ROM | `d5d0ac7eaccb93ad063395f7f857aad30d13579311ab29be6929e12bc8e39533` |
| ELF | `e73c7a3ace7a2aced18fc0b83e2c14aba1cbee5ac73a33d31f493cbf81f0ce24` |
| Mapa de enlace | `bddebf1d0e60f208fe0f3d44413f33d447dd94034ab8557ee0d9ef59b39a0946` |

### Reproducción

Desde `game/`, con el compilador ARM y mGBA headless activados. Se usa la copia propia de la etapa `travel` de 7.9, SHA-256 `502d98214e00f6811da65b15e325a6158460b7715d8fcd2fb29fee36a14beb87`. [Procedimiento de 7.9](PHASE7_CLOSE.md)

```sh
make modern -j8
python3 test/overworld/VerifyBattleNetTemplates.py
python3 test/overworld/SavePatch.py --probe
python3 test/overworld/SavePatch.py --check -v
python3 tools/verify_arceus_exclusion.py
python3 test/overworld/NativeRunner.py bundle --rom pokemonworld.gba --elf pokemonworld.elf --out .cache/bnet-8.1
python3 test/overworld/NativeRunner.py run test/overworld/lua/BattleNetProcedural.lua \
  pokemonworld.gba .cache/phase7-9-final/travel.raw.sav --bundle .cache/bnet-8.1 \
  --case-name dragon-four --env PW_BNET_ROOM=scale100 --env PW_BNET_TYPE=dragon \
  --env PW_BNET_SEED=3 --env PW_BNET_EXPECT_SIZE=4
sha256sum pokemonworld.gba pokemonworld.elf pokemonworld.map
```

Los logs, las partidas instrumentales y los artefactos permanecen en la caché local. Las capturas de mGBA se conservan en `/workspace/shared/Adventura-8.1/`.
