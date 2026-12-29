// The road through Sinnoh, one step at a time.
static void Story(u16 value, const char *id)
{
    SetVar(VAR_SINNOH_STORY, value);
    Expect(REGION_SINNOH, id);
}

static void TestSinnoh(void)
{
    static const u16 sLakes[] = { FLAG_SINNOH_LAKE_VALOR_DONE, FLAG_SINNOH_LAKE_VERITY_DONE, FLAG_SINNOH_LAKE_ACUITY_DONE };

    Reset();
    SetFlag(FLAG_HOENN_CHAMPION);
    Expect(REGION_SINNOH, "sinnoh.ready");
    SetVar(VAR_SINNOH_ACCESS, SINNOH_ACCESS_ISLAND);
    Expect(REGION_SINNOH, "sinnoh.island");
    SetVar(VAR_SINNOH_ACCESS, SINNOH_ACCESS_OPEN);
    Expect(REGION_SINNOH, "sinnoh.sandgem");
    active = REGION_SINNOH;
    Assert(StoryProgress_DefaultRegion() == REGION_SINNOH, "the journal opens in Sinnoh there");

    Story(11, "sinnoh.starter");
    Story(12, "sinnoh.jubilife");
    Story(16, "sinnoh.oreburgh");
    Story(17, "sinnoh.mine");
    Story(18, "sinnoh.roark");
    SetBadge(REGION_SINNOH, SINNOH_ROARK);
    Story(20, "sinnoh.floaroma");
    Story(21, "sinnoh.works-key");
    SetFlag(FLAG_SINNOH_KEY_WORKS_KEY);
    Story(21, "sinnoh.windworks");
    Story(22, "sinnoh.eterna-forest");
    Story(23, "sinnoh.eterna-forest");
    Story(26, "sinnoh.gardenia");
    SetBadge(REGION_SINNOH, SINNOH_GARDENIA);
    Story(27, "sinnoh.eterna-building");

    Story(28, "sinnoh.coronet");
    SetFlag(FLAG_SINNOH_MET_CYRUS_CORONET);
    Expect(REGION_SINNOH, "sinnoh.fantina");
    SetBadge(REGION_SINNOH, SINNOH_FANTINA);
    Expect(REGION_SINNOH, "sinnoh.maylene");
    SetBadge(REGION_SINNOH, SINNOH_MAYLENE);
    Expect(REGION_SINNOH, "sinnoh.warehouse");
    SetFlag(FLAG_SINNOH_VEIL_WAREHOUSE_DONE);
    Expect(REGION_SINNOH, "sinnoh.wake");
    SetBadge(REGION_SINNOH, SINNOH_WAKE);
    Expect(REGION_SINNOH, "sinnoh.great-marsh");
    SetFlag(FLAG_SINNOH_PAST_BOMB_DONE);
    Expect(REGION_SINNOH, "sinnoh.valor-chase");
    SetFlag(FLAG_SINNOH_RECEIVED_SECRET_POTION);
    Expect(REGION_SINNOH, "sinnoh.celestic");
    SetFlag(FLAG_SINNOH_PSYDUCK_GONE);
    Expect(REGION_SINNOH, "sinnoh.canalave");
    SetFlag(FLAG_SINNOH_CANAL_BARRY_DONE);
    Expect(REGION_SINNOH, "sinnoh.byron");
    SetBadge(REGION_SINNOH, SINNOH_BYRON);
    Expect(REGION_SINNOH, "sinnoh.library");
    ClearFlag(FLAG_SINNOH_PAST_BOMB_DONE); // Barry sends the player back for the clue.
    Expect(REGION_SINNOH, "sinnoh.great-marsh");
    ClearFlag(FLAG_SINNOH_BADGE(SINNOH_FANTINA)); // The meeting asks only for the clues and Byron's Badge.
    SetFlag(FLAG_SINNOH_PAST_BOMB_DONE);
    Expect(REGION_SINNOH, "sinnoh.library");
    SetBadge(REGION_SINNOH, SINNOH_FANTINA);

    ExpectOptional(REGION_SINNOH, NULL);
    for (unsigned done = 0; done < 8; done++) // The lakes, in any order.
    {
        for (unsigned i = 0; i < ARRAY_COUNT(sLakes); i++)
            flags[sLakes[i]] = done >> i & 1;
        Story(31, !(done & 1) ? "sinnoh.lake-valor" : !(done & 2) ? "sinnoh.lake-verity" : !(done & 4) ? "sinnoh.lake-acuity" : "sinnoh.hq-key");
        ExpectOptional(REGION_SINNOH, "sinnoh.candice");
    }
    SetFlag(FLAG_SINNOH_KEY_GALACTIC_KEY);
    Story(31, "sinnoh.hq");
    Story(32, "sinnoh.antenna");

    Story(33, "sinnoh.candice");
    ExpectOptional(REGION_SINNOH, NULL);
    SetBadge(REGION_SINNOH, SINNOH_CANDICE);
    Expect(REGION_SINNOH, "sinnoh.lighthouse");
    SetFlag(FLAG_SINNOH_MET_VOLKNER);
    Expect(REGION_SINNOH, "sinnoh.volkner");
    SetBadge(REGION_SINNOH, SINNOH_VOLKNER);
    Expect(REGION_SINNOH, "sinnoh.league-barry");
    SetFlag(FLAG_SINNOH_LEAGUE_BARRY_DONE);
    Expect(REGION_SINNOH, "sinnoh.victory-road");
    SetVar(VAR_SINNOH_ELITE_4_STATE, 1); // Without saying goodbye to Marley.
    Expect(REGION_SINNOH, "sinnoh.elite-four");
    SetVar(VAR_SINNOH_ELITE_4_STATE, 0);
    SetFlag(FLAG_SINNOH_MARLEY_ESCORTED);
    Expect(REGION_SINNOH, "sinnoh.elite-four");
    SetVar(VAR_SINNOH_ELITE_4_STATE, 4);
    Expect(REGION_SINNOH, "sinnoh.cynthia");
    SetVar(VAR_SINNOH_ELITE_4_STATE, 0);

    SetFlag(FLAG_SINNOH_CHAMPION);
    for (u16 story = 34; story <= 41; story++)
    {
        static const char *const sIds[] = { "sinnoh.party", "sinnoh.stark-mountain", "sinnoh.stark-inside", "sinnoh.stark-heaters", "sinnoh.stark-juan" };
        struct StoryProgress p;

        Story(story, story < 39 ? sIds[story - 34] : "sinnoh.complete");
        StoryProgress_Resolve(REGION_SINNOH, &p);
        Assert(p.status == STORY_COMPLETE && p.badges == 8 && p.onward == (story < 39), "the mountain is still ahead of the Champion");
    }
}
