# Features

**Pokémon Adventura Mundi** puts Kanto, Johto and Hoenn on one Game Boy Advance cartridge. It is built on
[pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) 1.16.4. This page
lists what is in the game. Sources for ported work are in [CREDITS.md](CREDITS.md), build steps
are in [INSTALL.md](INSTALL.md), and every Pokémon and item is in [POKEDEX.md](POKEDEX.md).

## Contents

- [At a glance](#at-a-glance)
- [The three campaigns](#the-three-campaigns)
- [World Transit hub](#world-transit-hub)
- [Travelling between regions](#travelling-between-regions)
- [Shared and per-region progress](#shared-and-per-region-progress)
- [Story screen](#story-screen)
- [Pokémon](#pokémon)
- [Rematches](#rematches)
- [Battle Net](#battle-net)
- [Signature items and Shards](#signature-items-and-shards)
- [World Championship](#world-championship)
- [Team Rocket ambushes](#team-rocket-ambushes)
- [Facilities and side activities](#facilities-and-side-activities)
- [Field moves and riding](#field-moves-and-riding)
- [Exploration](#exploration)
- [Battles](#battles)
- [Options](#options)
- [Menus and presentation](#menus-and-presentation)
- [Player customization](#player-customization)
- [Convenience](#convenience)
- [Not in this game](#not-in-this-game)
- [For developers](#for-developers)

## At a glance

| | |
|---|---|
| Regions | Kanto, Johto and Hoenn, plus the Sevii Islands and the World Transit hub |
| Badges | 24, eight per region |
| Leagues | Three Elite Fours and Champions, each with a Hall of Fame |
| Pokémon | 479 obtainable (the 386 from Generations 1 to 3 and the 93 of Generation 4 that are not legendary or mythical) |
| Maps | 1,166 (Hoenn 501, Kanto and Sevii 399, Johto 252, Regio 12, hub 2) |
| Save format | 16 |

## The three campaigns

Each region is a full story with eight gyms, an Elite Four, a Champion and a Hall of Fame. You
can play them in any order and switch between them mid-story.

- **Kanto.** The FireRed campaign with its original trainer parties, the Route 23 badge gates and
  the Sevii Islands (One to Seven Island, with the Lostelle, Meteorite, Ruby and Sapphire chains).
  The rival is GARY, who is also the Champion.
- **Johto.** 249 ported maps with their own scripts, trainers and wild tables, a Johto town map
  with Fly points, and portraits for the gym leaders and League. The rival is GARY again and the
  Champion is Lance. The post-game has Red on Mt. Silver, roaming Entei and Raikou, a static
  Suicune, the GS Ball and Celebi chain, the Ruins of Alph, the Bug-Catching Contest, Ho-Oh in the
  Tin Tower and Lugia in the Whirl Islands.
- **Hoenn.** The Emerald campaign. The rival is May or Brendan and the Champion is Wallace.

The end credits are removed. After a Hall of Fame the game saves and returns to the title screen.

## World Transit hub

A new game starts with one Professor Oak intro (gender, name and outfit) and then places you in
the hub. The Charm Curator offers an optional tour.

| Service | What it does |
|---|---|
| Departure gates | Kanto, Johto, Hoenn and the Battle Frontier. The Frontier gate opens after any one championship. |
| Nurse and PC | Heals the party and opens Pokémon storage. |
| Front desk | Twelve ball types (Great to Premier, no plain Poké Balls), Full Restore, Max Potion, Max Revive, Full Heal, Max Repel and a free Town Map. |
| TM vendor | 16 TMs, including Earthquake, Ice Beam, Thunderbolt, Flamethrower, Psychic and Shadow Ball. |
| Training vendor | Vitamins, PP Up, PP Max, and the six Power items for EV training. |
| Battle Depot | Six evolution stones, Everstone, Linking Cord and held items such as Leftovers, the Choice items and Life Orb. |
| World Tour board | Your badge total out of 24, split by region. |
| Wardrobe | Change your look for free. |
| Battle Net | A wall terminal, and stairs to the flagship floor after any one championship. |

Four staff members give rewards:

| Who | Reward |
|---|---|
| Charm Curator | Hub Pass and Pokévial on first contact. Then by total badges: 4 Catching Charm, 8 Exp. Charm, 12 Oval Charm, 16 Shiny Charm, 24 EV/IV Changer. |
| Harbor Master | Eon Ticket after one championship, Old Sea Map after two, Mystic Ticket after all three. |
| Dex researcher | PP Max at 150 caught, a Master Ball at 300, and 10 Rare Candies for a complete Pokédex. |

The **EV/IV Changer** is a reusable key item that sets a party Pokémon's EVs and IVs.

## Travelling between regions

- **First visit.** Your party is stored in the PC and you play that region's own opening,
  including its choice of three starters.
- **Later visits.** The gate offers **Use regional team** or **Keep current party**. Each region
  remembers the party you last left it with. The team is the same Pokémon, not copies, so training
  carries over. The gate previews missing members and asks before a partial recall.
- **Where you arrive.** Choose **Resume at Center** (the last Pokémon Center you entered there) or
  **Standard arrival**. Standard arrival is your bedroom, or after that region's first badge its
  access point: Vermilion City, the Goldenrod Magnet Train station (once you are past Ilex Forest)
  or Slateport Harbor (once you have reached Slateport).
- **Hub Pass.** A key item that warps you to the hub from the Bag. Every gate makes sure you carry
  it. It does not work in the Safari Zone, League rooms, the Bug-Catching Contest, Frontier
  challenges or underwater.
- **In-world exits.** The Vermilion pier, the Goldenrod Magnet Train, Slateport Harbor and the
  Battle Frontier shuttle also return you to the hub.
- **S.S. Aqua.** The Johto Champion sails from Olivine to Vermilion with the S.S. Ticket, keeping
  the party on board. The return trip is free. After the first crossing the Olivine board also
  sails to the Battle Frontier, Southern Island, Birth Island and Faraway Island with the right
  ticket.

Travel never heals the party, and the hub is never a white-out point.

## Shared and per-region progress

| Shared | Per region |
|---|---|
| Money, Bag, TMs and HMs | Badges |
| PC boxes and party Pokémon | Story flags |
| One National Pokédex | Trainer defeats |
| Options and the clock | Remembered team and return point |

- Field moves follow the badges of the region you are standing in.
- Every Pokémon obeys until you win your first badge, in any region. From then on obedience follows
  friendship, not levels or how many badges you have. A Pokémon with 100 or more always obeys; below
  that, it disobeys 1% of the time for every point missing, so half the time at 50, where most start,
  and always at 0.
- Key items and HMs are not handed out twice. Later givers skip an item you already own.
- The trainer card has three badge pages. L and R flip between Hoenn, Kanto and Johto.

## Story screen

**Story** in the Start menu shows each region's status, badges, current objective, where to go
and the last milestone you reached. It tracks 164 objectives (Kanto 46, Johto 64, Hoenn 51, plus a
not-started entry for each) and has extra pages for the Lostelle, GS Ball and New Mauville errands.
Press A to show the destination on the map. Details are in
[docs/story-progress](docs/story-progress/README.md).

## Pokémon

- **Roster.** Generations 1 to 3, and Generation 4 without its legendary and mythical Pokémon. The other 308 Gen 4 to 9 families are
  compiled out, and `make validate` fails if anything obtainable references one. Mega Evolutions, regional
  forms, the Fairy type and every later move and item are left out too.
- **Generation 4 relatives.** 29 members of Gen 1 to 3 lines, such as Weavile, Magnezone, Leafeon,
  Togekiss and Gallade. [POKEDEX.md](POKEDEX.md) has the full list.
- **The rest of Generation 4.** 26 more families, such as Shinx, Riolu and Snover, live in the wild of Hoenn, Johto and
  Kanto, in places that suit their type. The [Generation 4 report](../docs/personal-edition/CUARTA_GENERACION.md#los-que-faltaban-v23)
  lists them. They count for the National Pokédex only.
- **Regio.** Beldum and Dragon types rotate between the meadow and the caverns. The meadow is empty on
  Sundays. There are also encounters underwater.
  Touching the kitchen of its chalet has a one in ten chance of waking a wild Rotom.
  Your own boat sails for free to the harbours you have visited, and so does surfing out between the
  buoys. Regio is a Fly destination after the first visit.
- **Ice Path.** Its five floors have wild Pokémon again, with Snover, Snorunt, Delibird and Sneasel among them. Only one
  is in sight at a time.
- **Learnsets.** Every Pokémon learns its HeartGold and SoulSilver level-up moves.
- **Catchable starters.** Each region's three starters appear on its first route (Route 1, Route
  29 and Route 101) at about 10% each.
- **Both choices.** You can take both Mt. Moon fossils and both Saffron Dojo Pokémon.
- **Costume Pokémon.** Seven one-off costume forms (three Pikachu, two Squirtle, an Eevee and a
  Totodile) come from short errands in Kanto and Johto. Each knows a themed move, and a Special
  Pokémon screen tracks the set.
- **Legendaries.** The static and roaming legendaries of all three regions are in, including the
  ticket islands (Southern Island, Faraway Island, Navel Rock and Birth Island).

### Evolution changes

- **No trading needed.** Use a **Linking Cord** on Kadabra, Machoke, Graveler and Haunter. Metal
  Coat, King's Rock, Dragon Scale, Up-Grade, Deep Sea Tooth and Deep Sea Scale are used from the
  Bag like a stone.
- **Level alternatives.** Friendship, move and partner evolutions also happen at a set level, for
  example Golbat at 32, Chansey at 40 and Piloswine at 45.
- **Eevee** evolves by stone only: Thunder, Water, Fire, Sun (Espeon), Moon (Umbreon), Leaf and Ice (Glaceon).
- **Held-item evolutions** (Gligar, Sneasel, Happiny) work at any time of day.
- **Magneton and Nosepass** evolve with a Thunder Stone, or by levelling up in New Mauville.

## Rematches

- **Gym leaders.** Once you are a region's Champion, all eight leaders offer rematches with their
  existing post-League teams.
- **Leagues.** The Elite Four and Champions retain their regional rematch teams. Steven retains
  his post-League team.
- **Hoenn Match Call.** Leaders still phone for rematches, and the champion rematch answers them.
- **Kanto VS Seeker.** 85 trainer groups, with teams that step up at 3, 5 and 7 badges and again
  after the League. It recharges in 100 steps.

## Battle Net

Simulated battles that pay full EXP. Your party is restored afterwards, a loss does not white you
out, and no prize money changes hands.

| Mode | Where | Pays |
|---|---|---|
| Scaling Type Trainer: two to four Pokémon of a type you pick, scaled to your party's highest level | Any terminal | 1 BP and a 30% chance of a Shard |
| Leader Sim: replays a gym leader's rematch team, unlocked by that region's championship | Any terminal | 2 BP |
| Tower Streak: seven sims in a row | Flagship floor | 1 BP a win, 5 more for clearing all seven |
| Lv. 50, Monotype and Little Cup rooms: three-Pokémon sims with a party rule | Flagship floor | 2 BP a win |

- **Terminals.** 50 Pokémon Center lobbies across the three regions, the Sevii Islands, the League
  lobbies, the Battle Frontier and the hub have a wall terminal next to the PC. The old Center
  second floors are sealed.
- **Flagship floor.** Upstairs in the hub after any one championship: the Director, the prize
  vendor, the BP clerk, the streak attendant and a records board.

## Signature items and Shards

- The Battle Net **Director** gives ten Red Shards and one free item of your choice: Leftovers, Life
  Orb, Choice Band, Choice Specs, Choice Scarf, Focus Sash or Expert Belt.
- **Signature items.** The first HARD win over each of 28 leaders and League members gives one held item
  that suits their team, such as a type plate, a weather rock or a Toxic Orb. The Kanto Champion rematch gives a
  Master Ball and a Lucky Egg.
- **Shards.** HARD leader wins pay one Shard and League wins pay two, every time. The BP clerk
  sells Shards for 4 BP each, and a few are hidden in the world.
- **Vendor.** Ten prizes for Shards: Lucky Egg and Soul Dew at 35; PP Max, Rare Candy, Sacred Ash,
  Leftovers, Scope Lens, Bright Powder, Focus Band and Shed Shell at 20.

## World Championship

After all three championships, the registrar in the Battle Dome lobby runs a fixed 15-trainer
bracket: Red, Blue, Lance, Steven, Wallace, eight Elite Four members, Sabrina and Team Rocket. Red
is always the other finalist. Each win pays one **PP Max** and the normal Battle Points.
If the Bag is full the prizes wait with the registrar.

## Team Rocket ambushes

Jessie and James ambush you five times: Mt. Moon, the Rocket Hideout, Slowpoke Well, the Goldenrod
Radio Tower and Route 118. Each is a one-time battle against both of them at once.

## Facilities and side activities

- **Battle Frontier.** All seven facilities, reached from the hub gate or by ferry.
- **Trainer Hill**, open after the Hoenn League.
- **Safari Zones** in Kanto, Johto and Hoenn. When time or Safari Balls run out you can pay ¥500
  to continue.
- **Bug-Catching Contest** in the National Park.
- **Pokémon Contests** in Lilycove, with Pokéblocks and berry blending. A Pokémon never gets too full to eat another
  Pokéblock.
- **Pokéathlon**, in a tent west of Johto's Route 35. Hurdle Dash is run with one Pokémon and Relay Run with three,
  against two rival teams. You compete once a day for ¥3000 and prizes up to ¥30000, and train for free. Races raise
  friendship, and contest conditions raise each species' stars. Upstairs you can bet on a race and watch it.
  [Report](../docs/personal-edition/POKEATHLON.md), in Spanish.
- **Game Corners** in Mauville, Celadon and Goldenrod, with prize Pokémon in the last two.
- **Day Cares**, move tutors, and move relearners in Fallarbor, Blackthorn and Two Island.

## Field moves and riding

- **No teaching needed.** A party Pokémon that can learn a field move uses it without knowing it.
  The badge requirement still applies.
- **Badges by region.** Each region gates field moves on its own badges. Fly needs the third Kanto
  badge, the fifth Johto badge or the sixth Hoenn badge.
- **HM moves can be forgotten** like any other move.
- **Cut trees and smashed rocks stay cleared** after you leave the map.
- **Whirlpool** works by walking into a whirlpool after the seventh Johto badge. Any party Pokémon
  that can Surf can cross it.
- **Surfing** shows your own Pokémon carrying you.
- **Fly.** Use the field move to travel to destinations already available on the regional map.
- **Pokévial.** A key item that fully heals the party twice per charge. Any Pokémon Center nurse
  refills it.

## Exploration

- **Follower Pokémon.** A party member walks behind you. **Follow** in the party menu picks which
  one, and the choice survives reordering the party.
- **Visible wild Pokémon** roam the grass, caves and water next to ordinary random encounters.
- **Ambient Pokémon.** More than 800 non-battling Pokémon are placed across the towns and routes.
- **DexNav.** Given with each region's Pokédex. The hidden-Pokémon search unlocks at your first
  Hall of Fame, and every land encounter table has hidden encounters.
- **Day and night** change the lighting, town windows and battle backgrounds. Wild tables are the
  same at every hour.
- **Autosave** (off by default) saves shortly after you change maps, at most once every 10 minutes.
- **Chain fishing**, a Repel prompt when one runs out, and item descriptions on pickup.
- **Running indoors.**
- **Poison and burns in the field.** Poison takes 1 HP every 4 steps and a burn 1 HP every 8, and both can make a
  Pokémon faint.
- Kanto keeps its dungeon preview screens.

## Battles

- **Black/White-style interface** with type-effectiveness hints, move descriptions on L and the
  last-used ball on R.
- **Backgrounds** match the location and the time of day.
- **Weather indicator.** A tab at the top of the screen shows the active battle weather while
  you choose an action.
- **Quiet level-ups.** No mid-battle level-up box. One "Your team grew stronger!" summary after
  the battle lists every level gained.
- **Automatic EXP sharing.** Eligible participants earn 100% of base EXP and eligible bench
  members earn 75%, before individual adjustments.
- **Trainer levels** follow the two highest levels in your party, fainted Pokémon included: three quarters of the
  highest plus a quarter of the second. Each trainer makes one roll for the whole team, with up to two levels of
  difference per Pokémon: 35% of trainers use 95% to 105%, 35% use 106% to 110%, 25% use 90% to 94% and 5% use 85%
  to 89%.
- **Rivals, Team Magma, Aqua and Rocket, gym leaders, the Elite Four and Champions** use 95% to 110%, three times out of
  four above 105%, and their ace is at 113%. Fixed-level formats such as Lv. 50 keep their rules.
- **Trainer teams.** Trainer Pokémon evolve and get moves that suit their level, and most trainers add one to four
  Pokémon to their written team. The [difficulty report](../docs/personal-edition/DIFICULTAD.md), in Spanish, has the
  exceptions.
- **Exp. Share** remains a collectible held item.
- **Shiny Charm** adds two extra shiny rolls.

## Options

| Option | Choices | Default |
|---|---|---|
| Text Speed | Slow, Mid, Fast, Instant | Mid |
| Battle Style | Shift, Set | Shift |
| Button Mode | Normal, LR, L=A | Normal |
| Frame | 20 window frames | 1 |
| Auto Run | Off, On | Off |
| Autosave | Off, On | Off |
| Run Shortcut | Off, Cursor, Instant | Cursor |
| Nicknames | On, Off | On |
| Exp Rate | 0.5x, 1x, 1.5x, 2x | 1x |
| Catch Rate | 0.5x, 1x, 1.5x, 2x | 1x |
| Encounter Rate | 0.5x, 1x, 1.5x, 2x | 1x |
| Money Loss | 0.5x, 1x, 1.5x, 2x | 1x |

Exp Rate multiplies a base of 10% of the calculated experience from wild Pokémon, 20% from ordinary trainers
and 30% from gym leaders, Leagues, rivals and story bosses.
Encounter Rate covers ordinary walking and surfing encounters. Money Loss scales what you pay
after a defeat.

## Menus and presentation

- **Fixed backgrounds.** The main menu, Options, Story, move relearner, Bag, party, summary and PC share a still
  graph-paper grid in white and light grey, with amber instead of red. PC boxes have names but no wallpapers.
- **Start menu.** An icon menu with up to six entries on screen. Press SELECT to rearrange it.
- **Party, Bag, summary and PC** in the Sword/Shield style. The party menu reaches the PC, and the
  summary shows nature colours, IV grades and EVs, and can rename a Pokémon or relearn moves.
- **Pokédex** in the HGSS style, with seen and caught counts for the current region and a total,
  plus stats, evolution and area pages.
- **Key-item wheel.** Register up to four key items to SELECT, one per direction.
- **Pop-ups and message boxes.** Gen 8 style map names and speaker name boxes.
- **Title screen and main menu** with Adventura Mundi artwork and a shared panel style across the
  main menu, Options and the move relearner.
- **Town lighting.** Windows glow at night in towns and cities, and ponds ripple in the rain.

## Player customization

A girl chooses between five looks (Hoenn, Johto, Kanto, Summer and Winter) and a boy between four
(Hoenn, Johto, Kanto and Night). The look shows in the overworld, in battle and on the trainer card.
Pick it in the intro and change it at the wardrobes in Littleroot Town, the hub and the chalet.

## Convenience

- **Reusable TMs.**
- **Power items** for EV training at the hub, Celadon, Goldenrod and Lilycove, and berries at the Goldenrod Flower Shop.
- **Evolution items** on one shelf at the Celadon and Lilycove department stores and in Mahogany.
- **Move relearner** in the summary screen, including TM moves.
- **Tutors and in-game trades** can pick a Pokémon from the PC.
- **PC boxes** can sort items, page with L and R, and set a default box.
- **Bag** holds 60 item stacks and 99 key items.
- **Chansey attendants** in Pokémon Centers.
- **One clock** for all three regions.

## Not in this game

| Missing | Why |
|---|---|
| Gen 4 legendary and mythical Pokémon, every Pokémon from Generation 5 on, Mega Evolutions and regional forms | Compiled out. |
| Fairy type, and moves and items from Generation 5 on | No Pokémon, trainer or shop uses them. The Linking Cord, Prism Scale and Ice Stone stay, because offline evolutions need them. |
| Primal Reversion, Z-Moves, Dynamax, Terastallization | Dynamax and Tera are compiled out. The orbs and Z-Crystals are not placed. |
| Link play: trading, link battles, Union Room, record mixing, Mystery Gift, wireless minigames | Removed. Pokémon Center second floors are sealed. |
| Sevii Trainer Tower, Mossdeep Game Corner, Two Island game corner | Closed. |
| Sound and Battle Scene options | Fixed to stereo with animations on. |
| NPC partner followers, berry mutations and mulch, Defog and Rock Climb in the field | Turned off in `include/config/`. |

The field-move tool items (Cut Tool to Dive Tool) are supported by the engine but no one in the
game gives them out.

## For developers

- **Build.** `make modern` with devkitARM. The build is modern-toolchain only. `make RELEASE=1`
  strips the debug menu.
- **Debug menu.** Hold R and press START in the overworld.
- **Config.** Feature toggles are in `include/config/`.

| Command | Covers |
|---|---|
| `make validate` | 45 host-side checks with no build: the Gen 1 to 3 rule, evolution routes, map events, warps, scripts, text width and more. |
| `make check` | The battle-engine test suite. |
| `python3 test/verify.py smoke` or `full` | Builds, then runs startup, travel, save and gameplay checks. |
| `test/overworld/run-all.sh` | The Lua overworld suites on a patched headless mGBA. |
| `test/overworld/johto-playthrough/run.py --campaign world` | A full three-region playthrough on one save. |

Everything not described here is inherited from pokeemerald-expansion: the modern battle engine
with the physical and special split and later-generation abilities,
and its testing tools.
