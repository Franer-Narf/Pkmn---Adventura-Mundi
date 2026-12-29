#ifndef GUARD_CONSTANTS_SINNOH_PENDING_H
#define GUARD_CONSTANTS_SINNOH_PENDING_H

// Lo que los mapas de Sinnoh nombran y todavía no está en el juego. Cada línea lo cambia por algo
// que sí está. tools/sinnoh/check_ids.py --release falla mientras quede una en uso.

// Música: falta el permiso de sus autores (docs/personal-edition/sinnoh/permisos.md).
#define MUS_DPP_TWINLEAF       MUS_LITTLEROOT
#define MUS_DPP_SANDGEM        MUS_OLDALE
#define MUS_DPP_JUBILIFE       MUS_RUSTBORO
#define MUS_DPP_OREBURGH       MUS_FALLARBOR
#define MUS_DPP_FLOAROMA       MUS_VERDANTURF
#define MUS_DPP_ETERNA         MUS_PETALBURG
#define MUS_DPP_HEARTHOME      MUS_SLATEPORT
#define MUS_DPP_PASTORIA       MUS_DEWFORD
#define MUS_DPP_VEILSTONE      MUS_LILYCOVE
#define MUS_DPP_CANALAVE       MUS_SLATEPORT
#define MUS_DPP_SNOWPOINT      MUS_FORTREE
#define MUS_DPP_SUNYSHORE      MUS_LILYCOVE
#define MUS_DPP_LEAGUE_OUTSIDE MUS_EVER_GRANDE
#define MUS_DPP_ROUTE201       MUS_ROUTE101
#define MUS_DPP_ROUTE203       MUS_ROUTE104
#define MUS_DPP_ROUTE205       MUS_ROUTE110
#define MUS_DPP_ROUTE206       MUS_ROUTE110
#define MUS_DPP_ROUTE209       MUS_ROUTE119
#define MUS_DPP_ROUTE210       MUS_ROUTE113
#define MUS_DPP_ROUTE213       MUS_ROUTE104
#define MUS_DPP_ROUTE216       MUS_ROUTE120
#define MUS_DPP_ROUTE225       MUS_ROUTE120
#define MUS_DPP_ROUTE228       MUS_DESERT
#define MUS_DPP_BATTLE_HALL    MUS_B_FRONTIER
#define MUS_DPP_LAKE           MUS_PETALBURG_WOODS
#define MUS_DPP_ETERNA_FOREST  MUS_PETALBURG_WOODS
#define MUS_DPP_MT_CORONET     MUS_CAVE_OF_ORIGIN
#define MUS_DPP_OLD_CHATEAU    MUS_MT_PYRE
#define MUS_DPP_VICTORY_ROAD   MUS_VICTORY_ROAD
#define MUS_DPP_POKECENTER     MUS_POKE_CENTER
#define MUS_DPP_GALACTIC_HQ    MUS_AQUA_MAGMA_HIDEOUT
#define MUS_DPP_LEAGUE_INSIDE  MUS_EVER_GRANDE

// Tiempo: la ventisca y la nevada fuerte de la base son otro sistema de nieve.
#define WEATHER_SNOW_HEAVY WEATHER_SNOW
#define WEATHER_BLIZZARD   WEATHER_SNOW

#endif // GUARD_CONSTANTS_SINNOH_PENDING_H
