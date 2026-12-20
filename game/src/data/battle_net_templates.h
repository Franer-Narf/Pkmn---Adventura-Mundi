// Fixed singles rosters for the type/size combinations that need more teams.
// Each member retains the moves, held item, nature and EVs of its existing set.
#define SET(name) FRONTIER_MON_##name
#define TEAM(trainer, ...) {TRAINER_##trainer, ARRAY_COUNT(((const u16[]){__VA_ARGS__})), {__VA_ARGS__}}

static const struct BattleNetTemplate sBattleNetTemplates[] =
{
    // Ground and Rock: four-member rosters.
    TEAM(DUSTY_1, SET(WHISCASH_3), SET(CLAYDOL_2), SET(MAROWAK_1), SET(DONPHAN_2)),
    TEAM(FOSTER, SET(CRADILY_1), SET(ARMALDO_3), SET(AERODACTYL_2), SET(GOLEM_2)),

    // Ghost: status, trapping or mixed coverage.
    TEAM(PATRICIA, SET(MISDREAVUS_4), SET(GENGAR_3), SET(DUSCLOPS_1)),
    TEAM(TAMMY, SET(BANETTE_1), SET(MISDREAVUS_3), SET(HAUNTER_1)),
    TEAM(LEAH, SET(MISDREAVUS_1), SET(BANETTE_2), SET(DUSCLOPS_2), SET(GENGAR_4)),

    // Steel: distinct short rosters, a trio alongside Steven's and a quartet.
    TEAM(VITO, SET(SKARMORY_2), SET(METAGROSS_1)),
    TEAM(PARKER, SET(MAWILE), SET(MAGNETON_2)),
    TEAM(LEROY, SET(MAGNETON_2), SET(FORRETRESS_1), SET(STEELIX_1)),
    TEAM(WENDY, SET(SKARMORY_3), SET(MAWILE), SET(METAGROSS_2), SET(STEELIX_2)),

    TEAM(EDWARD, SET(XATU_1), SET(GARDEVOIR_2), SET(HYPNO_1), SET(ALAKAZAM_2)),

    // Ice: complementary physical and special attackers.
    TEAM(SHELBY_1, SET(GLALIE_1), SET(LAPRAS_2), SET(SNEASEL_2)),
    TEAM(MOLLIE, SET(WALREIN_2), SET(JYNX_3), SET(PILOSWINE_2)),

    // Dragon: two different rosters at each original size.
    TEAM(NICOLAS_1, SET(DRATINI), SET(VIBRAVA)),
    TEAM(AARON, SET(DRAGONAIR_1), SET(BAGON)),
    TEAM(NICOLAS_1, SET(ALTARIA_2), SET(FLYGON_3), SET(KINGDRA_2)),
    TEAM(AARON, SET(DRAGONITE_2), SET(SHELGON_2), SET(SALAMENCE_1)),
    TEAM(OWEN, SET(KINGDRA_2), SET(ALTARIA_2), SET(FLYGON_4), SET(SALAMENCE_3)),
    TEAM(DIANNE, SET(DRAGONITE_2), SET(KINGDRA_1), SET(ALTARIA_4), SET(SALAMENCE_2)),

    // Dark: three-member choices and a four-member roster.
    TEAM(MARCEL, SET(UMBREON_3), SET(HOUNDOOM_2), SET(SHARPEDO_1)),
    TEAM(PATRICIA, SET(SHIFTRY_2), SET(CRAWDAUNT_2), SET(ABSOL_2)),
    TEAM(FELIX, SET(HOUNDOOM_3), SET(SHARPEDO_2), SET(MIGHTYENA_2), SET(UMBREON_2)),

    TEAM(ROSE_1, SET(TOGETIC_2), SET(CLEFABLE_4), SET(GRANBULL_1), SET(AZUMARILL_1)),
};

#undef TEAM
#undef SET
