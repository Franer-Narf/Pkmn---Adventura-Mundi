// Funciones que llaman los guiones de Sinnoh, a partir de las de LiderMorti
// (sinnoh-pokeemerald-expansion, 762efac5). Cada zona trae las suyas; las que faltan salen como
// «@ PENDIENTE special» en el guion del mapa.
#include "global.h"
#include "battle.h"
#include "overworld.h"
#include "play_time.h"
#include "pokedex.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "region_map.h"
#include "rtc.h"
#include "wild_encounter.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/pokedex.h"
#include "constants/vars.h"
#include "event_data.h"
#include "field_specials.h"
#include "party_menu.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "sinnoh_specials.h"
#include "string_util.h"
#include "wild_scaling.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/region_vars.h"
#include "constants/sinnoh_ids.h"
#include "constants/species.h"

// VAR_0x8004 = especie. VAR_RESULT: si está en el equipo.
void SinnohPartyHasSpecies(void)
{
    gSpecialVar_Result = CheckPartyHasSpecies(gSpecialVar_0x8004);
}

// En el orden en que los numeran los aparatos de Ciudad Vetusta. El 0 es el Rotom normal.
static const struct
{
    u16 species;
    u16 move;
} sRotomForms[] =
{
    {SPECIES_ROTOM, MOVE_THUNDER_SHOCK},
    {SPECIES_ROTOM_HEAT, MOVE_OVERHEAT},
    {SPECIES_ROTOM_WASH, MOVE_HYDRO_PUMP},
    {SPECIES_ROTOM_FROST, MOVE_BLIZZARD},
    {SPECIES_ROTOM_FAN, MOVE_AIR_SLASH},
    {SPECIES_ROTOM_MOW, MOVE_LEAF_STORM},
};

// Primer Rotom del equipo, o NULL. `form` recibe su posición en sRotomForms.
static struct Pokemon *FindPartyRotom(u32 *form)
{
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

        for (*form = 0; *form < ARRAY_COUNT(sRotomForms); (*form)++)
        {
            if (sRotomForms[*form].species == species)
                return mon;
        }
    }
    return NULL;
}

void SinnohPartyHasRotom(void)
{
    u32 form;

    gSpecialVar_Result = FindPartyRotom(&form) != NULL;
}

// VAR_0x8004 = forma nueva. VAR_RESULT = 0 si no hay Rotom, 1 si cambia y 2 si ya era así.
// El movimiento de la forma anterior deja su sitio al de la nueva. Si no lo tiene, el nuevo va a un
// hueco libre, y sin huecos no se aprende: ningún movimiento se pierde sin avisar.
void SinnohRotomAppliance(void)
{
    u32 target = gSpecialVar_0x8004, form;
    struct Pokemon *mon = FindPartyRotom(&form);

    gSpecialVar_Result = 0;
    if (mon == NULL || target >= ARRAY_COUNT(sRotomForms))
        return;
    if (form == target)
    {
        gSpecialVar_Result = 2;
        return;
    }

    u32 species = sRotomForms[target].species, slot;
    SetMonData(mon, MON_DATA_SPECIES, &species);
    CalculateMonStats(mon);

    if (!MonKnowsMove(mon, sRotomForms[target].move))
    {
        for (slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            if (GetMonData(mon, MON_DATA_MOVE1 + slot) == sRotomForms[form].move)
                break;
        }
        for (u32 i = 0; slot == MAX_MON_MOVES && i < MAX_MON_MOVES; i++)
        {
            if (GetMonData(mon, MON_DATA_MOVE1 + i) == MOVE_NONE)
                slot = i;
        }
        if (slot < MAX_MON_MOVES)
            SetMonMoveSlot(mon, sRotomForms[target].move, slot);
    }
    gSpecialVar_Result = 1;
}

// VAR_0x8004: 0 solo los fósiles de Sinnoh, 1 todos. VAR_RESULT = objeto.
void SinnohRandomFossil(void)
{
    static const u16 sFossils[] =
    {
        ITEM_SKULL_FOSSIL, ITEM_ARMOR_FOSSIL, // Sinnoh
        ITEM_HELIX_FOSSIL, ITEM_DOME_FOSSIL, ITEM_OLD_AMBER, ITEM_ROOT_FOSSIL, ITEM_CLAW_FOSSIL,
    };

    gSpecialVar_Result = sFossils[RandomUniform(RNG_NONE, 0, gSpecialVar_0x8004 ? ARRAY_COUNT(sFossils) - 1 : 1)];
}

// Árboles de miel. Solo puede haber uno untado: VAR_SINNOH_HONEY_TREE dice cuál, y el Pokémon llega al día siguiente.
void SinnohHoneySlather(void)
{
    VarSet(VAR_SINNOH_HONEY_DAY, VarGet(VAR_DAYS));
}

void SinnohHoneyReady(void)
{
    gSpecialVar_Result = VarGet(VAR_DAYS) != VarGet(VAR_SINNOH_HONEY_DAY);
}

// Prepara el combate, con el nivel de cualquier otro salvaje, y deja el nombre del Pokémon en STR_VAR_1.
void SinnohHoneyTreeMon(void)
{
    // Cada especie sale tantas veces como aparece, y Munchlax, una de cada cien.
    static const u16 sHoneyMons[] =
    {
        SPECIES_WURMPLE, SPECIES_WURMPLE, SPECIES_SILCOON, SPECIES_CASCOON,
        SPECIES_BURMY, SPECIES_BURMY, SPECIES_COMBEE, SPECIES_COMBEE, SPECIES_CHERUBI,
        SPECIES_AIPOM, SPECIES_AIPOM, SPECIES_HERACROSS,
    };
    enum Species species = sHoneyMons[RandomUniform(RNG_NONE, 0, ARRAY_COUNT(sHoneyMons) - 1)];

    if (RandomUniform(RNG_NONE, 0, 99) == 0)
        species = SPECIES_MUNCHLAX;

    u32 reference = GetWildLevelReference();
    u32 level = reference == 0 ? RandomUniform(RNG_NONE, 5, 15) : RollScaledWildLevel(species, reference);

    CreateScriptedWildMon(species, level, ITEM_NONE);
    StringCopy(gStringVar1, GetSpeciesName(species));
}

// LiderMorti00, sinnoh-pokeemerald-expansion 762efac5, sinnoh_specials.c
// y mass_outbreak.c. El calendario es el de Adventura Mundi.
#include "data/sinnoh_land.h"

static const u16 sAmitySpecies[] = {
    SPECIES_PIKACHU, SPECIES_CLEFAIRY, SPECIES_PSYDUCK, SPECIES_TOGEPI, SPECIES_SHROOMISH, SPECIES_SKITTY,
    SPECIES_TORCHIC, SPECIES_PACHIRISU, SPECIES_DRIFLOON, SPECIES_BUNEARY, SPECIES_HAPPINY, SPECIES_JIGGLYPUFF,
    SPECIES_TURTWIG, SPECIES_GROTLE, SPECIES_TORTERRA, SPECIES_CHIMCHAR, SPECIES_MONFERNO, SPECIES_INFERNAPE,
    SPECIES_PIPLUP, SPECIES_PRINPLUP, SPECIES_EMPOLEON,
};
void SinnohLeadMonIsCute(void)
{
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_IS_EGG) || GetMonData(mon, MON_DATA_HP) == 0)
            continue;
        u16 species = GetMonData(mon, MON_DATA_SPECIES);
        for (u32 j = 0; j < ARRAY_COUNT(sAmitySpecies); j++)
            if (sAmitySpecies[j] == species)
                gSpecialVar_Result = TRUE;
        return;
    }
}

// Solo se sortean especies vistas de la Pokédex regional.
void SinnohNewsPressPick(void)
{
    u16 seen[SINNOH_DEX_COUNT];
    u32 count = 0;
    for (u32 i = 1; i <= SINNOH_DEX_COUNT; i++)
    {
        enum NationalDexOrder nat = SinnohToNationalOrder(i);
        if (GetSetPokedexFlag(nat, FLAG_GET_SEEN))
            seen[count++] = NationalPokedexNumToSpecies(nat);
    }
    gSpecialVar_0x8004 = count ? seen[(AdventuraTime_GetDay() * 7 + 3) % count] : SPECIES_BIDOOF;
}

static const u16 sTrophyGardenMons[] = {
    SPECIES_PIKACHU, SPECIES_CLEFAIRY, SPECIES_JIGGLYPUFF, SPECIES_MEOWTH, SPECIES_CHANSEY, SPECIES_DITTO,
    SPECIES_EEVEE, SPECIES_PORYGON, SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_AZURILL,
    SPECIES_PLUSLE, SPECIES_MINUN, SPECIES_CASTFORM, SPECIES_WYNAUT,
};

static const u16 sMarshMons[] = {
    SPECIES_BIBAREL, SPECIES_QUAGSIRE, SPECIES_WOOPER, SPECIES_SKORUPI, SPECIES_CARNIVINE, SPECIES_CROAGUNK,
    SPECIES_YANMA, SPECIES_TANGELA, SPECIES_GULPIN, SPECIES_KECLEON, SPECIES_SHROOMISH, SPECIES_ARBOK,
    SPECIES_EXEGGCUTE, SPECIES_TOXICROAK, SPECIES_DRAPION, SPECIES_STARAVIA, SPECIES_ROSELIA, SPECIES_MARILL,
};

static const struct
{
    u16 map;
    u16 species;
} sSinnohSwarms[] =
{
    { MAP_ROUTE201, SPECIES_DODUO },
    { MAP_ROUTE202, SPECIES_ZIGZAGOON },
    { MAP_ROUTE203, SPECIES_CUBONE },
    { MAP_ROUTE206, SPECIES_LARVITAR },
    { MAP_ROUTE207, SPECIES_PHANPY },
    { MAP_ROUTE208, SPECIES_DUNSPARCE },
    { MAP_ROUTE209, SPECIES_SNUBBULL },
    { MAP_ROUTE214, SPECIES_SPOINK },
    { MAP_ROUTE215, SPECIES_DROWZEE },
    { MAP_ROUTE217, SPECIES_DELIBIRD },
    { MAP_ROUTE218, SPECIES_VOLTORB },
    { MAP_ROUTE221, SPECIES_FARFETCHD },
    { MAP_ROUTE222, SPECIES_SKITTY },
    { MAP_ROUTE224, SPECIES_NATU },
    { MAP_ROUTE225, SPECIES_MAKUHITA },
    { MAP_ROUTE226, SPECIES_KRABBY },
    { MAP_ROUTE227, SPECIES_SPINDA },
    { MAP_ROUTE228, SPECIES_BELDUM },
    { MAP_ROUTE229, SPECIES_PINSIR },
    { MAP_ROUTE230, SPECIES_CORSOLA },
    { MAP_VALLEY_WINDWORKS, SPECIES_ELECTRIKE },
    { MAP_ETERNA_FOREST, SPECIES_SLAKOTH },
};

// El anuncio y los encuentros consultan la misma selección, sin usar el
// registro de brotes de las otras regiones ni ampliar el guardado.
static u32 SwarmIndex(void)
{
    return AdventuraTime_GetDay() % ARRAY_COUNT(sSinnohSwarms);
}

void SinnohDailyOutbreak(void)
{
    u32 i = SwarmIndex();
    u16 map = sSinnohSwarms[i].map;
    const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
    StringCopy(gStringVar1, GetSpeciesName(sSinnohSwarms[i].species));
    GetMapName(gStringVar2, header->regionMapSectionId, 0);
}

static u16 GardenSpecies(void)
{
    return sTrophyGardenMons[AdventuraTime_GetDay() % ARRAY_COUNT(sTrophyGardenMons)];
}

void SinnohTrophyGardenPick(void)
{
    FlagSet(FLAG_SINNOH_DAILY_TROPHY);
    StringCopy(gStringVar1, GetSpeciesName(GardenSpecies()));
}

static u16 MarshSpecies(u32 slot)
{
    return sMarshMons[(AdventuraTime_GetDay() * 5 + slot) % ARRAY_COUNT(sMarshMons)];
}

void SinnohMarshBinoculars(void)
{
    StringCopy(gStringVar1, GetSpeciesName(MarshSpecies(Random() % 3)));
}

const struct WildPokemonInfo *SinnohLandMons(u16 map, const struct WildPokemonInfo *info)
{
    static EWRAM_DATA struct WildPokemon slots[NUM_LAND_MONS_ENCOUNTER_SLOTS];
    static EWRAM_DATA struct WildPokemonInfo local;
    enum TimeOfDay time = GetTimeOfDay();

    // The lakefront shares Route 217's ordinary grass and time changes.
    u16 timeMap = map == MAP_ACUITY_LAKEFRONT ? MAP_ROUTE217 : map;
    local.encounterRate = info->encounterRate;
    local.wildPokemon = slots;
    memcpy(slots, info->wildPokemon, sizeof(slots));
    if (time != TIME_MORNING)
    {
        for (u32 i = 0; i < ARRAY_COUNT(sSinnohLandTimes); i++)
        {
            if (sSinnohLandTimes[i].map == timeMap)
            {
                const u16 *pair = time == TIME_NIGHT ? sSinnohLandTimes[i].night : sSinnohLandTimes[i].day;
                slots[2].species = pair[0];
                slots[3].species = pair[1];
                break;
            }
        }
    }

    if (map == MAP_GREAT_MARSH)
    {
        for (u32 i = 0; i < 3; i++)
            slots[5 + i].species = MarshSpecies(i);
    }
    else if (map == MAP_TROPHY_GARDEN && FlagGet(FLAG_SINNOH_DAILY_TROPHY))
    {
        // Los huecos 0 y 6 suman el 25 % de la tabla terrestre.
        slots[0].species = slots[6].species = GardenSpecies();
    }
    else
    {
        u32 i = SwarmIndex();
        if (map == sSinnohSwarms[i].map && FlagGet(FLAG_SYS_NATIONAL_DEX))
        {
            // 20 + 20 + 10, sin pisar los relevos horarios.
            slots[0].species = slots[1].species = slots[4].species = sSinnohSwarms[i].species;
        }
    }
    return &local;
}

void SinnohDayOfWeek(void)
{
    gSpecialVar_Result = GetDayOfWeek();
}

void SinnohPartyMaxRibbons(void)
{
    u32 best = 0;
    for (u32 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        u32 n = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_RIBBON_COUNT);
        if (!GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG) && n > best)
            best = n;
    }
    gSpecialVar_Result = best;
}

// Tratamiento del spa del Sindicato Cinta: amistad del primer Pokémon (+30), nombre en STR_VAR_1.
void SinnohSpaTreatment(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    if (!gPartiesCount[B_TRAINER_PLAYER] || GetMonData(mon, MON_DATA_IS_EGG))
        return;
    u32 f = GetMonData(mon, MON_DATA_FRIENDSHIP) + 30;
    if (f > 255)
        f = 255;
    SetMonData(mon, MON_DATA_FRIENDSHIP, &f);
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
}

// VAR_RESULT = número de formas distintas de Unown que tienes (equipo y cajas).
static u32 UnownLetterOf(u32 species, u32 personality)
{
    if (species == SPECIES_UNOWN)
        return GetUnownLetterByPersonality(personality);
    if (species >= SPECIES_UNOWN_B && species <= SPECIES_UNOWN_QUESTION)
        return species - SPECIES_UNOWN_B + 1;
    return 0xFF;
}

u16 SinnohUnownFormsCount(void)
{
    u32 seen = 0, i, box, pos, n = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 sp = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        u32 l = UnownLetterOf(sp, GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_PERSONALITY));
        if (l < 32) seen |= 1u << l;
    }
    for (box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            u32 sp = GetBoxMonDataAt(box, pos, MON_DATA_SPECIES);
            if (sp == SPECIES_NONE)
                continue;
            {
                u32 l = UnownLetterOf(sp, GetBoxMonDataAt(box, pos, MON_DATA_PERSONALITY));
                if (l < 32) seen |= 1u << l;
            }
        }
    }
    for (i = 0; i < 32; i++)
        if (seen & (1u << i)) n++;
    return n;
}

u16 SinnohCountAllMons(void)
{
    return CountPartyMons() + CountAllStorageMons();
}

// Se llama después de las comprobaciones de visibilidad; oculta a los que no tocan hoy.
static const u16 sBattlegroundLeaderFlags[] = {
    FLAG_SINNOH_HIDE_BG_ROARK, FLAG_SINNOH_HIDE_BG_GARDENIA, FLAG_SINNOH_HIDE_BG_WAKE, FLAG_SINNOH_HIDE_BG_MAYLENE,
    FLAG_SINNOH_HIDE_BG_FANTINA, FLAG_SINNOH_HIDE_BG_CANDICE, FLAG_SINNOH_HIDE_BG_BYRON, FLAG_SINNOH_HIDE_BG_VOLKNER,
};
static const u16 sBattlegroundOtherFlags[] = {
    FLAG_SINNOH_HIDE_BG_CHERYL, FLAG_SINNOH_HIDE_BG_RILEY, FLAG_SINNOH_HIDE_BG_MARLEY, FLAG_SINNOH_HIDE_BG_BUCK, FLAG_SINNOH_HIDE_BG_MIRA,
};

void SinnohBattlegroundSelect(void)
{
    u32 seed = ((u32)AdventuraTime_GetDay() + 1) * 2654435761u;
    u32 i, n, picked = 0, eligible[ARRAY_COUNT(sBattlegroundOtherFlags)];

    // Requisitos de los entrenadores que no son líderes
    if (!FlagGet(FLAG_SINNOH_HIDE_FOREST_CHERYL))
        FlagSet(FLAG_SINNOH_HIDE_BG_CHERYL);
    if (!FlagGet(FLAG_SINNOH_RECEIVED_RIOLU_EGG))
        FlagSet(FLAG_SINNOH_HIDE_BG_RILEY);
    if (!FlagGet(FLAG_SINNOH_MARLEY_ESCORTED))
        FlagSet(FLAG_SINNOH_HIDE_BG_MARLEY);
    if (!FlagGet(FLAG_SINNOH_BG_BUCK_LEFT))
        FlagSet(FLAG_SINNOH_HIDE_BG_BUCK);
    if (!FlagGet(FLAG_SINNOH_MIRA_ESCORTED))
        FlagSet(FLAG_SINNOH_HIDE_BG_MIRA);

    // Tres líderes distintos
    for (i = 0; i < 3; i++)
    {
        u32 k;
        seed = seed * 1103515245u + 12345u;
        k = (seed >> 16) % ARRAY_COUNT(sBattlegroundLeaderFlags);
        while (picked & (1u << k))
            k = (k + 1) % ARRAY_COUNT(sBattlegroundLeaderFlags);
        picked |= 1u << k;
    }
    for (i = 0; i < ARRAY_COUNT(sBattlegroundLeaderFlags); i++)
    {
        if (!(picked & (1u << i)))
            FlagSet(sBattlegroundLeaderFlags[i]);
    }

    // Un entrenador más entre los que se pueden ver
    for (i = 0, n = 0; i < ARRAY_COUNT(sBattlegroundOtherFlags); i++)
    {
        if (!FlagGet(sBattlegroundOtherFlags[i]))
            eligible[n++] = i;
    }
    if (n != 0)
    {
        seed = seed * 1103515245u + 12345u;
        picked = eligible[(seed >> 16) % n];
        for (i = 0; i < ARRAY_COUNT(sBattlegroundOtherFlags); i++)
        {
            if (i != picked)
                FlagSet(sBattlegroundOtherFlags[i]);
        }
    }
}

// Campo de Batalla: juego de frases del día (0 o 1) en VAR_TEMP_4, como el mensaje aleatorio diario de Platino.
void SinnohBattlegroundMsgSet(void)
{
    VarSet(VAR_TEMP_4, (((u32)AdventuraTime_GetDay() + 7) * 2654435761u >> 20) & 1);
}

// Reto de las 5 doncellas (Mansión Pokémon)
// VAR_RESULT = turnos objetivo del día (5-9) y STR_VAR_1 con el número.
void SinnohMaidTarget(void)
{
    u32 t = 5 + (((u32)AdventuraTime_GetDay() + 3) * 2654435761u >> 28) % 5;
    gSpecialVar_Result = t;
    ConvertIntToDecimalStringN(gStringVar1, t, STR_CONV_MODE_LEFT_ALIGN, 2);
}

// Suma a VAR_0x8005 los turnos del último combate y pone el total en STR_VAR_2.
void SinnohAddBattleTurns(void)
{
    gSpecialVar_0x8005 += gBattleResults.battleTurnCounter;
    ConvertIntToDecimalStringN(gStringVar2, gSpecialVar_0x8005, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Restaurante del Lago Valor: cada día se sientan cinco de las nueve parejas.
static const u16 sRestaurantGfx[][2] = {
    {OBJ_EVENT_GFX_SINNOH_ARTIST, OBJ_EVENT_GFX_SINNOH_BEAUTY},
    {OBJ_EVENT_GFX_SINNOH_RICH_BOY, OBJ_EVENT_GFX_SINNOH_LADY},
    {OBJ_EVENT_GFX_SINNOH_GENTLEMAN, OBJ_EVENT_GFX_SINNOH_SOCIALITE},
    {OBJ_EVENT_GFX_SINNOH_COLLECTOR, OBJ_EVENT_GFX_SINNOH_AROMA_LADY},
    {OBJ_EVENT_GFX_SCHOOL_KID_M, OBJ_EVENT_GFX_SINNOH_POKEFAN_F},
    {OBJ_EVENT_GFX_EXPERT_M, OBJ_EVENT_GFX_SINNOH_LASS},
    {OBJ_EVENT_GFX_CAMERAMAN, OBJ_EVENT_GFX_REPORTER_F},
    {OBJ_EVENT_GFX_SINNOH_RICH_BOY, OBJ_EVENT_GFX_SINNOH_BEAUTY},
    {OBJ_EVENT_GFX_SINNOH_SCIENTIST_M, OBJ_EVENT_GFX_SINNOH_BREEDER_F},
};

static void RestaurantPick(u8 *out)
{
    u32 seed = ((u32)AdventuraTime_GetDay() + 7) * 2654435761u, picked = 0, i;
    for (i = 0; i < 5; i++)
    {
        u32 k;
        seed = seed * 1103515245u + 12345u;
        k = (seed >> 16) % ARRAY_COUNT(sRestaurantGfx);
        while (picked & (1u << k))
            k = (k + 1) % ARRAY_COUNT(sRestaurantGfx);
        picked |= 1u << k;
        out[i] = k;
    }
}

void SinnohRestaurantSetup(void)
{
    u8 tables[5];
    u32 i;
    RestaurantPick(tables);
    for (i = 0; i < 5; i++)
    {
        VarSet(VAR_OBJ_GFX_ID_0 + 2 * i, sRestaurantGfx[tables[i]][0]);
        VarSet(VAR_OBJ_GFX_ID_0 + 2 * i + 1, sRestaurantGfx[tables[i]][1]);
    }
}

// VAR_RESULT = pareja sentada en la mesa VAR_0x8004
void SinnohRestaurantCouple(void)
{
    u8 tables[5];
    RestaurantPick(tables);
    gSpecialVar_Result = tables[gSpecialVar_0x8004 % 5];
}

// VAR_RESULT = variante de las frases de hoy (0-2)
void SinnohRestaurantVariant(void)
{
    gSpecialVar_Result = (u32)AdventuraTime_GetDay() % 3;
}
