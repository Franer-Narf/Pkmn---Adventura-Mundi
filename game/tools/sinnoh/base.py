"""Lectura de la base de Sinnoh y reglas comunes de los programas de esta carpeta.

La base es sinnoh-pokeemerald-expansion, de LiderMorti, en el commit BASE_COMMIT. Solo se lee.
"""
import copy
import json
import re
import subprocess
from pathlib import Path

BASE_COMMIT = "762efac5"
GAME = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
IDS = HERE / "ids.json"
ZONES = HERE / "zonas.json"

SINNOH_GROUPS = 22  # Los primeros grupos de la base. Los demás son de Hoenn y Kanto.

# Mapas que no entran: los de los excluidos y los que solo sirven para la explosión (guía, 6.1).
EXCLUDED_MAPS = {
    "HallOfOrigin", "SpearPillar", "SendoffSpring", "SpringPath", "LakeValor_Drained",
    "LakeVerity_Cavern", "LakeValor_Cavern", "LakeAcuity_Cavern",
}
EXCLUDED_PREFIXES = ("TurnbackCave",)
# El juego no tiene segunda planta en ningún Centro Pokémon.
EXCLUDED_SUFFIXES = ("PokemonCenter_2F", "PokemonCenter_F2")

# Puertas que en la base llevan a donde no deben. Las dos de Pueblo Hojaverde son atajos de pruebas:
# desde las casas se sale a ellas, pero al entrar mandan a otra ciudad.
WARP_FIXES = {
    ("TwinleafTown", 2): ("MAP_TWINLEAF_TOWN_HAOUSE1", "0"),
    ("TwinleafTown", 3): ("MAP_TWINLEAF_TOWN_HOUSE2", "0"),
    # A estos gimnasios se entraba al lado del felpudo.
    ("OreburghCity", 6): ("MAP_OREBURGH_CITY_GYM", "1"),
    ("EternaCity", 2): ("MAP_ETERNA_CITY_GYM", "1"),
    ("CanalaveCity", 1): ("MAP_CANALAVE_CITY_GYM", "1"),
}

# Objetos clave de la base que aquí son una marca, con el texto que los nombra (data/scripts/sinnoh.inc).
KEY_ITEMS = {
    "ITEM_COUPON_1": "Coupon", "ITEM_COUPON_2": "Coupon", "ITEM_COUPON_3": "Coupon",
    "ITEM_LUNAR_WING": "LunarWing", "ITEM_OLD_CHARM": "OldCharm", "ITEM_SUITE_KEY": "SuiteKey",
    "ITEM_GALACTIC_KEY": "GalacticKey", "ITEM_WORKS_KEY": "WorksKey",
}
# Objetos que también se consiguen en las otras regiones y de los que solo hay uno en la mochila.
ONE_COPY = re.compile(r"ITEM_(?:HM\w+|(?:OLD|GOOD|SUPER)_ROD|WAILMER_PAIL|BICYCLE)")
# Especies que el juego aún no tiene activas y el bloque que las trae. Su escena queda comentada.
PENDING_SPECIES = {f"SPECIES_{s}": "CX-14" for s in ("DARKRAI", "CRESSELIA", "REGIGIGAS", "HEATRAN")}
# Lo que solo usa el código y por eso no aparece en ningún mapa.
CODE_TOKENS = ["VAR_SN_HONEY_DAY", "FLAG_SN_HIDE_MANAPHY", "FLAG_SN_DONE_MANAPHY", "VAR_SN_ACCESS", "VAR_SN_CENTER",
               "FLAG_SN_HIDE_FRONTIER_BARRY", "FLAG_SN_TOWER_BARRY_FOUGHT", "FLAG_SN_HIDE_ISLAND_HOST",
               "FLAG_SN_HIDE_ISLAND_VISITORS", "FLAG_SN_ISLAND_HOST_MET", "FLAG_SN_PORT_CANALAVE", "FLAG_SN_PORT_SNOWPOINT",
               "FLAG_SN_HIDE_ISLAND_BARRY", "FLAG_SN_HIDE_LAB_TEAM", "FLAG_SN_HIDE_LAB_ROWAN", "FLAG_SN_HIDE_LAB_BALLS",
               "FLAG_SN_MET_ASSISTANTS", "FLAG_SN_HIDE_JUBILIFE_BARRY", "FLAG_SN_HIDE_JUBILIFE_ALLIES", "FLAG_SN_JUBILIFE_SCENE_SEEN",
               # Segundo acto.
               "FLAG_SN_ROUTE203_BARRY_DONE", "FLAG_SN_HIDE_FLOAROMA_GIRL", "FLAG_SN_HIDE_WINDWORKS_ARCHIE",
               "FLAG_SN_HIDE_FOREST_CHERYL_AHEAD", "FLAG_SN_HIDE_ETERNA_MAXIE",
               "TRAINER_BARRY_HEARTHOME_CHIMCHAR", "TRAINER_BARRY_HEARTHOME_PIPLUP", "TRAINER_BARRY_HEARTHOME_TURTWIG",
               "TRAINER_BARRY_CANALAVE_CHIMCHAR", "TRAINER_BARRY_CANALAVE_PIPLUP", "TRAINER_BARRY_CANALAVE_TURTWIG",
               "TRAINER_ROCKET_MANU", "TRAINER_ROCKET_MARIA", "TRAINER_ROCKET_SARA", "TRAINER_ROCKET_CELIA",
               "TRAINER_ROCKET_JUAN",
               "FLAG_SN_HIDE_HEARTHOME_BARRY", "FLAG_SN_HEARTHOME_BARRY_DONE", "FLAG_SN_HIDE_WAREHOUSE_TEAM",
               "FLAG_SN_VEIL_GUARDS_DONE", "FLAG_SN_CANAL_BARRY_DONE",
               # Tercer acto.
               "FLAG_SN_HIDE_LIBRARY_TEAM", "FLAG_SN_HIDE_LIBRARY_BARRY", "FLAG_SN_HIDE_VALOR_TEAM",
               "FLAG_SN_LAKE_VALOR_DONE", "FLAG_SN_HIDE_VERITY_TEAM", "FLAG_SN_LAKE_VERITY_DONE",
               "FLAG_SN_HIDE_ACUITY_TEAM", "FLAG_SN_HIDE_ACUITY_MAXIE", "FLAG_SN_LAKE_ACUITY_DONE",
               "FLAG_SN_HIDE_HQ_KEY_PAIR", "FLAG_SN_HIDE_HQ_ALLIES", "FLAG_SN_HIDE_HQ_LOOKER",
               "FLAG_SN_HIDE_HQ_SPEECH", "FLAG_SN_HQ_SPEECH_DONE", "FLAG_SN_HIDE_HQ_JUAN", "FLAG_SN_HIDE_HQ_CELIA",
               "FLAG_SN_HIDE_HQ_OSCAR", "FLAG_SN_HIDE_ANTENNA_TEAM", "FLAG_SN_HIDE_ANTENNA_ALLIES", "FLAG_SN_HQ_MASTER_BALL",
               "TRAINER_ROCKET_VALOR_1", "TRAINER_ROCKET_VALOR_2", "TRAINER_ROCKET_VALOR_3",
               "TRAINER_ROCKET_JUAN_LAKE", "TRAINER_ROCKET_VERITY_1", "TRAINER_ROCKET_VERITY_2",
               "TRAINER_ROCKET_VERITY_3", "TRAINER_ROCKET_VERITY_4", "TRAINER_ROCKET_SARA_LAKE",
               "TRAINER_ROCKET_JUAN_HQ", "TRAINER_ROCKET_CELIA_HQ", "TRAINER_ROCKET_OSCAR",
               # La Liga y la Montaña Dura.
               "FLAG_SN_HIDE_LEAGUE_BARRY", "FLAG_SN_LEAGUE_BARRY_DONE", "FLAG_SN_MARLEY_HEALED", "FLAG_SN_HIDE_HOF_ROWAN",
               "FLAG_SN_HIDE_FA_PARTY", "FLAG_SN_HIDE_FA_NEIGHBORS", "FLAG_SN_HIDE_STARK_TEAM", "FLAG_SN_HIDE_STARK_SPOUSE",
               "FLAG_SN_HIDE_STARK_ROCKETS", "FLAG_SN_HIDE_STARK_LOOKER",
               "TRAINER_BARRY_LEAGUE_CHIMCHAR", "TRAINER_BARRY_LEAGUE_PIPLUP", "TRAINER_BARRY_LEAGUE_TURTWIG",
               "TRAINER_CYNTHIA", "TRAINER_CYNTHIA_REMATCH", "TRAINER_ROCKET_STARK_1", "TRAINER_ROCKET_STARK_2",
               "TRAINER_ROCKET_SCIENTIST_1", "TRAINER_ROCKET_SCIENTIST_2", "TRAINER_ROCKET_JUAN_STARK", "TRAINER_ROCKET_STARK_3",
               # Las batallas por las instalaciones y la revancha semanal.
               "VAR_SN_SITE_DAY", "VAR_SN_SITE_OWNERS", "VAR_SN_SITE_ACTIVE", "VAR_SN_SITE_SIDES", "VAR_SN_SITE_PHASE",
               "VAR_SN_SITE_SCENE", "VAR_SN_SITE_PARTNER", "VAR_SN_SITE_HEALS", "VAR_SN_BARRY_WEEK", "VAR_SN_SITE_CALL",
               "FLAG_SN_HIDE_SITE_BOSS", "FLAG_SN_HIDE_SITE_MEMBERS", "FLAG_SN_HIDE_SITE_LEADER_1",
               "FLAG_SN_HIDE_SITE_LEADER_2", "FLAG_SN_HIDE_SITE_SPOUSE", "FLAG_SN_HIDE_SITE_INFORMANT",
               "FLAG_SN_HIDE_HQ_ROCKETS", "FLAG_SN_HIDE_WEEKLY_BARRY",
               "TRAINER_ROCKET_SITE_1", "TRAINER_ROCKET_SITE_2", "TRAINER_ROCKET_SITE_3", "TRAINER_ROCKET_SARA_SITE",
               "TRAINER_ROCKET_CELIA_SITE", "TRAINER_ROCKET_OSCAR_SITE",
               # Quinoa en Isla Hierro.
               "FLAG_SN_IRON_RILEY_TEAM", "TRAINER_ROCKET_IRON_1", "TRAINER_ROCKET_IRON_2",
               # Lugares visitados, para el Vuelo (src/sinnoh_fly.c).
               "FLAG_SN_VISITED_TWINLEAF_TOWN", "FLAG_SN_VISITED_SANDGEM_TOWN", "FLAG_SN_VISITED_JUBILIFE_CITY", "FLAG_SN_VISITED_OREBURGH_CITY",
               "FLAG_SN_VISITED_FLOAROMA_TOWN", "FLAG_SN_VISITED_ETERNA_CITY", "FLAG_SN_VISITED_HEARTHOME_CITY", "FLAG_SN_VISITED_SOLACEON_TOWN",
               "FLAG_SN_VISITED_VEILSTONE_CITY", "FLAG_SN_VISITED_PASTORIA_CITY", "FLAG_SN_VISITED_CELESTIC_TOWN", "FLAG_SN_VISITED_CANALAVE_CITY",
               "FLAG_SN_VISITED_SNOWPOINT_CITY", "FLAG_SN_VISITED_SUNYSHORE_CITY", "FLAG_SN_VISITED_POKEMON_LEAGUE", "FLAG_SN_VISITED_FIGHT_AREA",
               "FLAG_SN_VISITED_SURVIVAL_AREA", "FLAG_SN_VISITED_RESORT_AREA"]
# Personajes de la historia: sus escenas no se importan, así que ningún mapa los pide.
CODE_PEOPLE = [f"OBJ_EVENT_GFX_SINNOH_{p}" for p in ("BARRY", "ROWAN", "LUCAS", "DAWN", "CYNTHIA", "LOOKER")]

# Objetos del suelo que en la base están donde no se puede llegar, y la casilla más cercana a la que sí,
# con su altura.
PLACE_FIXES = {
    ("EternaForest", 70, 1): (64, 8, 3), ("OldChateau_DiningRoom", 2, 0): (2, 1, 3), ("Route220", 20, 24): (21, 23, 1),
    ("Route207", 46, 21): (43, 21, 3), ("Route207", 49, 13): (50, 13, 4),
    # Esta niña cierra el único paso desde la escalera del museo a la salida.
    ("OreburghCity_MiningMuseum", 7, 7): (6, 6, 3),
    # Y esta guardia está justo donde se aparece al salir del Templo Puntaneva con una Cuerda Huida.
    ("SnowpointCity", 17, 8): (18, 8, 3),
}
# Bordes de diseño que en la base salen mal, y de qué diseño se toma el bueno: el del cuarto 2 del Viejo
# Caserón usa casillas que no existen, y los otros ponen árboles en medio del mar.
BORDER_FIXES = {
    "LAYOUT_OLD_CHATEAU_SIDE_ROOM_2": "LAYOUT_OLD_CHATEAU_SIDE_ROOM_1", "LAYOUT_ROUTE218": "LAYOUT_ROUTE220",
    "LAYOUT_FIGHT_AREA": "LAYOUT_ROUTE220", "LAYOUT_ROUTE212_SOUTH": "LAYOUT_ROUTE220", "LAYOUT_ROUTE226": "LAYOUT_ROUTE220",
}
# Trozos de guion que en la base esperan a algo que aquí no existe.
SCRIPT_FIXES = {
    # El bloqueo del gimnasio se quitaba al hablar con Fantina en la sala de concursos, que no se trae.
    "HearthomeCity": [("\tgoto_if_set FLAG_SINNOH_MET_FANTINA, HearthomeCity_EventScript_SNVis_GYM_BLOCK_End\n",
                       "\tgoto HearthomeCity_EventScript_SNVis_GYM_BLOCK_End\n")],
}
# Dónde se despierta quien pierde, si en la base es la puerta de otra casa.
HEAL_FIXES = {"HEAL_LOCATION_RESORT_AREA": (4, 18)}

# Casillas que en la base no dejan pasar y son la boca de una cueva: diseño -> x, y.
OPEN_FIXES = {"LAYOUT_ROUTE204": [(19, 24)]}

# Casillas que en la base tienen otra altura que la de al lado y cortan el paso en suelo llano:
# diseño -> x, y, altura (0 une las dos).
LEVEL_FIXES = {
    "LAYOUT_ROUTE207": [(x, 10, 0) for x in range(48, 54)],  # la entrada al Monte Corona
}

TOKEN = re.compile(r"\b(?:FLAG|VAR|TRAINER|BERRY_TREE)_\w+")
STRING_OR_COMMENT = re.compile(r'"(?:\\.|[^"\\])*"|@[^\n]*')

# Marcas y variables que Sinnoh comparte a propósito: las temporales, las del motor y las que ya
# están puestas en cualquier partida que llega a Sinnoh.
SHARED_FLAGS = {
    "FLAG_SYS_CTRL_OBJ_DELETE", "FLAG_SYS_SAFARI_MODE", "FLAG_SYS_POKEMON_GET",
    "FLAG_SYS_POKENAV_GET", "FLAG_SYS_NATIONAL_DEX", "FLAG_SYS_B_DASH", "FLAG_SYS_PC_LANETTE",
    "FLAG_ADDED_MATCH_CALL_TO_POKENAV", "FLAG_DAILY_PICKED_LOTO_TICKET",
    "FLAG_HIDE_COMPANION",  # Los ayudantes de los profesores salen en todas las regiones.
}
SHARED_VARS = {
    "VAR_RESULT", "VAR_LAST_TALKED", "VAR_FACING", "VAR_ICE_STEP_COUNT",
    "VAR_POKELOT_PRIZE_ITEM", "VAR_POKELOT_PRIZE_PLACE",
    "VAR_TEMP_TRANSFERRED_SPECIES",  # es VAR_TEMP_1
}
SHARED_PATTERNS = re.compile(
    r"(?:FLAG_TEMP_\w+|VAR_TEMP_\w|VAR_0x80\w\w|VAR_OBJ_GFX_ID_\w|TRAINER_TYPE_\w+|TRAINER_NONE)$")


def is_shared(name):
    return name in SHARED_FLAGS or name in SHARED_VARS or bool(SHARED_PATTERNS.match(name))


def is_excluded(name):
    return (name in EXCLUDED_MAPS or name.startswith(EXCLUDED_PREFIXES)
            or name.endswith(EXCLUDED_SUFFIXES))


def load_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def dump_json(path, data):
    Path(path).write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")


class Base:
    """La base, tal cual o, con `clean`, sin su historia (guion.py)."""

    def __init__(self, root, clean=False):
        self.clean, self.review = None, {}
        self.root = Path(root)
        head = subprocess.run(["git", "-C", str(root), "rev-parse", "HEAD"],
                              capture_output=True, text=True, check=True).stdout
        if not head.startswith(BASE_COMMIT):
            raise SystemExit(f"La base debe estar en {BASE_COMMIT} y está en {head[:8]}")
        groups = load_json(self.root / "data/maps/map_groups.json")
        self.all_maps = [m for g in groups["group_order"][:SINNOH_GROUPS] for m in groups[g]]
        self.maps = [m for m in self.all_maps if not is_excluded(m)]
        self.layouts = {l["id"]: l for l in
                        load_json(self.root / "data/layouts/layouts.json")["layouts"] if l}
        self.map_by_id = {self.map_json(m)["id"]: m for m in self.all_maps}
        if clean:
            import guion
            self.clean, self.review = guion.strip({m: (self.map_json(m), self.scripts(m)) for m in self.maps})

    def read(self, path):
        return (self.root / path).read_text(encoding="utf-8")

    def map_json(self, name):
        if self.clean and name in self.clean:
            return copy.deepcopy(self.clean[name][0])
        data = load_json(self.root / "data/maps" / name / "map.json")
        for (owner, number), (target, warp) in WARP_FIXES.items():
            if owner == name:
                data["warp_events"][number].update(dest_map=target, dest_warp_id=warp)
        for event in (data.get("object_events") or []) + (data.get("bg_events") or []):
            if (name, event["x"], event["y"]) in PLACE_FIXES:
                event["x"], event["y"], event["elevation"] = PLACE_FIXES[name, event["x"], event["y"]]
        return data

    def scripts(self, name):
        if self.clean and name in self.clean:
            return self.clean[name][1]
        return self.read(f"data/maps/{name}/scripts.inc")

    def tokens(self, name):
        """Marcas, variables, entrenadores y árboles de un mapa, en orden de aparición."""
        text = json.dumps(self.map_json(name))
        text += STRING_OR_COMMENT.sub("", self.scripts(name))
        return list(dict.fromkeys(TOKEN.findall(text)))
