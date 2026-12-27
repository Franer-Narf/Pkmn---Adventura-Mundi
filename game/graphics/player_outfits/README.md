# Regional player looks

Subtask 9.4 (RF-14, RF-35, V32-03). The player picks a fixed look for
their gender: Hoenn (Brendan/May), Johto (Ethan/Lyra) or Kanto (Red/Leaf). A boy also
has Night («censurado» in black), and a girl has Summer («censurada» in white) and Winter («censurada» in a
black trench coat). There
are no colours, separate garments or modular hair. The full report is
[`docs/personal-edition/PHASE9_4.md`](../../../docs/personal-edition/PHASE9_4.md).

| Look | Sheets used by the game |
|---|---|
| Hoenn | `graphics/object_events/pics/people/{brendan,may}` and `TRAINER_PIC_BRENDAN/MAY` |
| Johto | `johto/{brendan,may}`: Ethan (`brendan`) and Lyra (`may`) from Pokémon Heart & Soul |
| Kanto | FRLG `people/{red,leaf}` for walking, running, Mach Bike and fishing; `kanto/{brendan,may}` for the poses FRLG never drew; `TRAINER_PIC_RED/LEAF` |
| Night («censurado» in black) | `franer`: Ethan redrawn all in black with brown hair and a beard: every sheet, `ow.pal`, `trainer.pal` and `trainer_back.pal` |
| Summer («censurada» in white) | The folder of the white outfit: May redrawn in white, with her overworld palette |
| Winter («censurada» in black) | The `_coat` folder: every sheet, `ow.pal` and `trainer.pal` |

The directory names `brendan` and `may` mean "male" and "female" slots.

The black and white clothes are described in
[`docs/personal-edition/ROPA.md`](../../../docs/personal-edition/ROPA.md).

## Derived sheets

`tools/player_outfits/build_regional.py` (run from `game/`) regenerates:

- `kanto/*/{acro_bike,surfing,field_move,watering,decorating}.png` from Red/Leaf.
- `johto/*/{acro_bike,watering,decorating}.png` from Ethan/Lyra. HnS shipped Ethan's
  Acro Bike tricks blank, Lyra's as May's, and both watering/decorating sheets as Brendan/May.

Every derived frame starts from the character's own pixels. Emerald's Brendan/May
sheets only decide where a frame sits and supply the watering can and carried
decoration. The script asserts that every sheet has the Emerald
layout. Running it twice gives identical files.

`tools/player_outfits/build_dive.py` builds `underwater.png` and `underwater.pal` for all nine looks
(Hoenn's are in `hoenn/{brendan,may}`) from their surfing sheets and overworld palettes, on the
dark shape Emerald dives on.

`tools/player_outfits/build_black_bike.py` builds `black_bike.png` for all nine looks from their Acro
Bike sheets: only the bike's pixels move, to the dark colours of the same palette.

Kanto overworld sheets use
`gObjectEventPal_PlayerFrlg`. Johto uses `johto/*/ow.pal`, `trainer.pal` and
`trainer_back.pal`.
