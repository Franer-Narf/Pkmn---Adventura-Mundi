# Diálogos de las revanchas y menú de combate (v2.1)

Pedido por Franer el 25 de diciembre de 2026, después de jugar la v2.0 hasta Petra: «el buscarevancha funciona perfectamente, pero las revanchas no tienen diálogo, o no lo carga con los entrenadores» y «en el menú de combate, quiero quitar las exclamaciones de "Lucha"».

## Qué pasaba

Los textos de revancha estaban en el juego y traducidos. El Buscarrevanchas empezaba el combate sin leerlos: preparaba al rival y dejaba vacías la frase de antes del combate y la de derrota. Pasaba con todos los entrenadores de las tres regiones.

## Qué hace ahora

Al hablar con un entrenador que ha aceptado, suena su música, dice su frase y empieza el combate. Al perder dice su frase de derrota. Cada uno usa, por este orden:

1. **Su diálogo de revancha**, si lo tiene: 310 entrenadores, entre ellos los líderes de Hoenn.
2. **El del primer combate**, si no hay otro. Es el caso de la mayoría de los entrenadores de ruta.
3. **Una frase nueva**, si los suyos no valen antes de la Liga, porque entregan la medalla, se presentan o felicitan por el título: los ocho líderes de Johto, siete de los ocho de Kanto, Alana, Lorelei y Bruno y Aura en sus primeros combates. Sabrina ya tenía una que vale siempre.

Los ocho líderes de Kanto presumían de haber ganado justo cuando perdían la revancha («¡Ja! ¡Te ha arrastrado la corriente!»). Ahora reconocen la derrota, también en la revancha de después de la Liga.

En el menú de combate pone «LUCHA». La ROM inglesa conserva «FIGHT!».

## Dónde está

- `src/vs_seeker.c`: `PrepareVsSeekerRematch()` prepara al rival y `LoadRematchSpeech()` carga sus frases. `EventScript_VsSeekerRematch` las muestra antes de empezar el combate.
- `tools/gen_vs_seeker_trainers.py` genera `data/scripts/vs_seeker_trainers.inc`: los combates indirectos con sus frases y la lista de diálogos de revancha. Falla si un entrenador se queda sin frase. Hay que repetirlo si cambian los scripts de entrenadores.
- `data/text/trainers.inc`: las frases nuevas, `VSSeeker_Text_*`.

El guardado no cambia.

## Comprobaciones

| Prueba | Resultado |
|---|---|
| `VsSeekerRematch` en la ROM española, con comprobaciones nuevas de las dos frases: `hoenn`, `kanto`, `last`, `cave`, `johto`, `gym`, `lorelei`, `koga`, `double` y `rival` | 201 de 201 |
| El mismo recorrido en la inglesa: `fresh` y `hoenn` | 2 de 2 y 30 de 30 |
| `MatchCallRematch`, `LeaderRematchRegions`, `BattleYesNoFrames` y `SmokeBoot`, en la inglesa | 8, 43, 228 y 10, todas pasan |
| Partida de la v2.0 con seis Pokémon, medalla de Petra y Calvin derrotado: continuar en la v2.1 y pedir la revancha | Conserva nombre, dinero, equipo, sitio y progreso, y Calvin habla |
| `validate-host.py`, `check.py` y `widths.py` | 44 de 44, PASS y PASS |

No pasan enteros cuatro casos dirigidos, que no están en la lista obligatoria:

- `story`: Máximo dice su frase, pero el equipo de la prueba se queda sin PP antes de vencerle. En la v2.0 pasa lo mismo, porque Máximo es ahora un Ultra Élite. Su frase de derrota no se ha visto en el emulador.
- `koga`, en la ROM inglesa: el rival gana al jugador automático. En la española pasa entero.
- `charge`: la partida de prueba no había visitado Johto, y la escena de bienvenida de Pueblo Primavera corta el paseo. En la v2.0 falla igual.
- `pending`: el recorrido se queda en Pueblo Paleta y no vuelve a la Ruta 3. En la v2.0 falla igual.

La lista completa en español se ha repetido después con la v2.1: [resultado](REVISION_ESPANOL.md#resultado-de-los-recorridos).

## Entrega de la v2.1

Compilada con la [dificultad nueva](DIFICULTAD.md) (`cdd24d1a`). `adventuramundi-es-play.gba`: SHA-256 `dd1734d505c21d98503c9e19b23c5cb929acc32e47acb2c16593db14a8b68c04`.

| Prueba | Resultado |
|---|---|
| Los diez casos de `VsSeekerRematch` de la tabla de arriba, en la ROM española de pruebas | 201 de 201 |
| `PlayRomNoDebugMenus` y `VsSeekerRematch` `gym`, en la ROM para jugar | 10 de 10 y 18 de 18 |
| Partida de la v2.0, en las dos: continuar, guardar en la v2.1 y volver a continuar | Conserva nombre, dinero, equipo, sitio y progreso |
| Revancha de Calvin con esa partida, en las dos | Habla y lleva tres Pokémon, uno suyo y dos añadidos |
