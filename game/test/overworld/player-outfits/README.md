# Regional player looks: tests

Subtask 9.4 replaced the 24-combination wardrobe (four styles × six colours) with
three fixed looks per gender: Hoenn, Johto and Kanto. A boy also has «censurado», and a
girl has «censurada» in white and «censurada» in black with a trench coat. Results and hashes are in
[`docs/personal-edition/PHASE9_4.md`](../../../../docs/personal-edition/PHASE9_4.md).

| Suite | What it checks |
|---|---|
| `lua/PlayerAppearance.lua` (`PW_GENDER` 0/1, `PW_LOOK` 0 Hoenn, 1 Johto, 2 Kanto, 3 «censurado» or «censurada» in white, 4 «censurada» in black) | Real intro selection, field and battle sprites, chalet wardrobe preview/cancel/apply, Hub wardrobe, Pallet Town, Save and Continue |
| `lua/AppearanceLegacy.lua` (`PW_RAW`, optional `PW_EXPECT`) | Continue from an own save holding an old `VAR_PLAYER_PALETTE` value and check the normalised look without rewriting the value |
| `MakeAppearanceFixtures.py OUT [SOURCE]` | Builds the legacy, female and older-slot-recovery fixtures from `phase1-1-fixtures/own-v16-story.raw.sav` |

`OutfitPickerStress`, `HubWardrobeSprite`, `OutfitTransitionMash`,
`PromptSafetyEvIv` and `NewGameOverSave` were written for the old picker or boot
straight into the Hub. They are obsolete and are not evidence for 9.4.
