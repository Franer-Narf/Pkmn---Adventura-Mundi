// Funciones que llaman los guiones de Sinnoh, a partir de las de LiderMorti
// (sinnoh-pokeemerald-expansion, 762efac5). Cada zona trae las suyas; las que faltan salen como
// «@ PENDIENTE special» en el guion del mapa.
#include "global.h"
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
        SPECIES_BURMY, SPECIES_BURMY, SPECIES_COMBEE, SPECIES_COMBEE, SPECIES_COMBEE,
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
