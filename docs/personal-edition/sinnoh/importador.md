# Traer mapas de Sinnoh

Las siete zonas están traídas desde el 28 de diciembre de 2026: 367 mapas. Fuera quedan los del apartado 6.1 y las dos variantes con poca agua de los lagos Veraz y Agudeza, a las que la base no lleva desde ningún sitio.

El programa está en `game/tools/sinnoh/`. Lee la base de LiderMorti00 en `762efac5`, que hay que tener clonada aparte y no se modifica. Se ejecuta desde `game/`.

```sh
python3 tools/sinnoh/import_zone.py --base RUTA --zone inicio --dry-run   # Qué falta para poder traerla
python3 tools/sinnoh/import_zone.py --base RUTA --zone inicio             # La trae
python3 tools/sinnoh/import_zone.py --base RUTA --refresh                 # Repite gráficos, enlaces y listas
python3 tools/sinnoh/check_ids.py                                         # Identificadores compartidos
python3 tools/sinnoh/recorrido.py                                         # Camino para la prueba del emulador
```

## Qué hace

| Archivo | Trabajo |
| --- | --- |
| `zonas.json` | Mapas de cada zona y el grupo en el que van. Los grupos son pocos porque el juego admite 127 |
| `ids.py`, `ids.json` | Nombre y número propios de cada marca, variable, entrenador y árbol. Escribe `include/constants/sinnoh_ids.h`. Un entrenador recibe número al llegar su zona |
| `guion.py` | Quita la historia del Equipo Galaxia: personajes, escenas, preparativos y todo guion o texto al que ya no llega nadie. Los esbirros que combaten pasan a ser del Team Rocket, salvo en los lagos |
| `recursos.py` | Tilesets, puertas, personajes, lugares, equipos de entrenadores y hierba cortada. Los tilesets llevan nombre propio (`gTileset_Sinnoh…`), porque los de la base se llaman como los de Hoenn y son distintos |
| `textos.py` | Pone los textos de `textos/`: el inglés en el guion y el español en `localization/es/sinnoh.tsv`. Los `quitar` quedan en «…» y los `guion` esperan a CL-7. Lo cambiado a mano se respeta |
| `paseantes.py` | Acorta el paseo de quien en la base choca con una pared y se queda ahí para siempre. Eran 15, uno de ellos cerrando la Ruta 217 |
| `import_zone.py` | Une todo. Lo que lleva a un mapa que aún no está queda cerrado y apuntado en `importado.json`, y se abre solo al traerlo |
| `check_ids.py` | Falla si Sinnoh y otra región comparten un identificador o una puerta. Con `--release` también falla si queda algo provisional |
| `recorrido.py` | Calcula un camino por todos los mapas traídos. `SinnohWalk.lua` lo anda en el emulador. Donde no se llega andando da un «SALTO» y sigue, y avisa de los sitios «SIN SALIDA» |

## Al traer una zona

1. Añadir sus mapas a `zonas.json`, sin los 16 del apartado 6.1.
2. Pasar `--dry-run` y resolver lo que falte.
3. Traerla. Lo que salga como «REVISAR» es alguien que se queda y nombra a un personaje quitado: se corrige a mano en el guion.
4. Pasar `check_ids.py`, `recorrido.py`, la compilación, `test/validate-host.py` y `SinnohWalk.lua`.
5. No usar `--force` en un mapa ya editado, porque lo vuelve a escribir entero.

## Lo que queda provisional

`include/constants/sinnoh_pending.h` cambia por algo del juego lo que todavía no está: la música, a falta de permiso, los objetos sin sustituto (CX-22) y los compañeros de combate (CL-7).

## Errores de la base que se corrigen

- Dos puertas de Pueblo Hojaverde llevan a Ciudad Canal y a Ciudad Puntaneva. Son atajos de pruebas. Ahora entran en sus casas.
- El laboratorio de Pueblo Arena es el de Abedul, en Hoenn. Queda cerrado hasta tener mapa propio (CL-7).
- `IcebergRuins` y `MtCoronet_1F_North_Room2` no se corresponden: se sale por una puerta distinta de la de entrada. Se mira en CX-9.
- Varios nombres en inglés mal escritos, como «SUNNYSHORE CITY» o «FIGHT ARE».
- La boca de la cueva de la Ruta 204 no dejaba pasar (`OPEN_FIXES`). La entrada al Monte Corona desde la Ruta 207 tenía un cambio de altura sin escalera (`LEVEL_FIXES`).
- A tres gimnasios se entraba al lado del felpudo (`WARP_FIXES`). Una niña cerraba la salida del museo de Ciudad Pirita y una guardia ocupaba la casilla en la que deja la Cuerda Huida delante del Templo Puntaneva (`PLACE_FIXES`).
- El gimnasio de Ciudad Corazón solo se abría desde la sala de concursos, que no se trae (`SCRIPT_FIXES`).
- Cuatro mapas de costa tenían un borde de árboles en el mar (`BORDER_FIXES`). El punto de recuperación de la Zona de Recreo estaba en la puerta de otra casa (`HEAL_FIXES`).
- Un tileset, el de Ciudad Puntaneva, tenía una casilla con un comportamiento que no existe.

## Marcas en los guiones

- `@ PENDIENTE special`: función de la base que falta (CX-24).
- `@ PENDIENTE CL-7`: línea que nombra a alguien de la historia quitada.
- `@ PENDIENTE CX-14`: escena de una especie que aún no está activa: Darkrai, Cresselia, Regigigas y Heatran.
