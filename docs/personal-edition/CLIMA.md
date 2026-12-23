# Clima en Hoenn y Kanto

Franer, jugando en Hoenn: «todavía no he visto ningún día lloviendo o con nieve».

## La causa

El clima estaba implementado, pero solo cambiaba en los mapas sin clima propio. Casi todos los mapas exteriores de Hoenn y Kanto declaran `WEATHER_SUNNY`, que es el cielo despejado normal, y contaba como clima propio. En la práctica solo podía llover o nevar en Johto, en las Zonas Safari y en unos pocos mapas más.

`IsAdventuraDynamicWeatherMap()` (`src/field_weather_effect.c`) admite ahora también esos mapas. Con cielo normal siguen en `WEATHER_SUNNY`.

## Cuándo cambia

Las probabilidades son las ya aprobadas. Se sortea una vez para cada día y otra para cada noche del juego, por región:

| | Normal | Sol intenso | Lluvia | Nieve |
|---|---|---|---|---|
| Día, 20 min | 60 % | 15 % | 15 % | 10 % |
| Noche, 10 min | 70 % | No sale | 20 % | 10 % |

El sorteo depende solo del número de día, así que es igual en todas las partidas. El primer día es siempre normal, a petición de Franer, para que toda partida nueva empiece con sol. En Hoenn siguen nieve, lluvia, normal, normal y lluvia. En los combates al aire libre, la lluvia, el sol intenso y la nieve, como granizo, cuentan desde el primer turno.

Conservan su propio clima el desierto (Ruta 111), la ceniza (Ruta 113), las Rutas 119, 120 y 123, Arrecípolis, el Monte Pírico, el Desfiladero, el Pilar Celeste y la Torre Hojalata. El clima de los legendarios y el de los guiones siguen teniendo prioridad.

## Sitio para los personajes y los menús

El juego admite 64 sprites a la vez y se detiene si necesita otro y no queda sitio. Con lluvia, la Ruta 116 llega a 60 y al abrir el menú Start faltaba un icono. Ahora, si no queda sitio, desaparece una gota o un copo (`ReclaimWeatherSprite()`), como ya ocurría con las ondas del agua.

## Comprobaciones

| Comprobación | Resultado |
|---|---|
| `WeatherHoennKanto.lua`, nuevo | 26/26. Sin `ReclaimWeatherSprite()` se pierde un icono del menú |
| Los 111 mapas de Hoenn y Kanto con cielo normal de serie, en días de cielo normal, lluvia, nieve y sol intenso, prueba aparte | El clima esperado en todos. Como mucho, 60 de 64 sprites |
| `test/sprite_exhaustion.c`, con un caso nuevo para la lluvia y la nieve | 7/7 |
| `test/validate-host.py` | 44/44 |
| Los 420 recorridos obligatorios en la ROM española | Pasan los 420, repartidos entre las compilaciones de este trabajo. Los de luz y clima, sobre la última |
| 15 recorridos de luz y clima en la ROM inglesa | 12 pasan. `AdventuraVisualCycle`, `AdventuraTimeCycle` y `DexNavFogGrass` fallan igual en la ROM inglesa anterior y pasan en la española |

Los recorridos `AdventuraWeather*` que usaban el primer día usan ahora otro con el mismo clima.

Cuatro recorridos contaban con cielo despejado en Hoenn y ahora fijan un día así: `BagKeepsLight`, `RainPaletteSlots`, `DexNavFogGrass` y `FollowerInteractions`. En `BirchBagFullParty` y `SafariActionMenu`, un Pokémon salvaje que sale al azar interrumpía el recorrido, y ahora no aparecen durante esos tramos.

## Sin comprobar

- No se ha jugado una campaña entera con el clima nuevo. Con los sorteos aprobados, los combates al aire libre del segundo día de Hoenn tienen granizo.
