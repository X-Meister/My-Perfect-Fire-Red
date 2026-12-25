# Paradox Kanto (My Perfect Fire Red): change list

A FireRed hack built on pokeemerald-expansion 1.18 (`make firered RELEASE=1`).
This file lists what the hack changes compared to vanilla FireRed, grouped by area,
with the files to read for details. Decision numbers (D1-D81) refer to the planning
files kept outside the repo (`firered-hack/confirmed/` in the project files).
Commit messages carry the full history; start from "Stage 1: Gen 6 mechanics baseline".

Last updated: 2026-12-24 (patch build-2026-12-21i: legendary abilities + Mega Mewtwo X cave battle; before that build-2026-12-21h: rematch teams. Before that, build-2026-12-21a: note 54 Champions-style tutor screen. Before that, build-2026-12-20b (PR 22) + build-2026-12-20a (PR 21, hidden items review, notes 39/47/58/59): playtest notes 44/45/55: Day Cares take Pokemon from the PC, Trainer Guide list + details panel, blue PC tutor sprite. Before that, build-2026-12-16k: trainer moves added back to learnsets, Jessie Seviper Coil. Before that, build-2026-12-16h: Mega Stone plan, Volcanic Core power-up, Drought Typhlosion, 21-EV vitamins. Before that, build-2026-12-16g: item review and item spots. Before that, build-2026-12-16f: Draft 4 final wild plan, trainer pass, 4 follow-up fixes, upstairs move tutors and the final 100-TM list, the last two Feint Attack swaps, plus static Wailord, Wyrdeer and Elm's Togepi egg).

## Base rules and mechanics

| Change | Where |
|---|---|
| Gen 9 battle mechanics (GEN_LATEST), Mega Evolution incl. Z-A Megas, Primal Reversion; no Z-Moves, Dynamax or Tera | `include/config/` |
| Pokemon pool: Gen 1-3, their Gen 4/6 cross-evolutions and babies, all regional forms and evolutions, Paradox forms of Gen 1-3 species; Cynthia's Gen 4 families and some Gen 8/9 cross-evos for the Battle Tower | `include/config/species_enabled.h` |
| One balanced (Legacy-level) difficulty | |
| No trade evolutions (Kadabra/Haunter Lv42, Machoke/Graveler Lv38, trade items become use items) | species info |
| No day/night; time-based evolutions changed (Espeon = Sun Stone, Umbreon = Moon Stone); 14 evolution items sold at Celadon 4F plus one free copy each in themed spots | species info, `data/maps/CeladonCity_DepartmentStore_4F_Frlg` |
| Babies use their evolution's learnsets | species info |
| 5% wild hidden abilities; Gen 6+ breeding inheritance | `src/wild_encounter.c` |
| Trainer IVs by section (0/10/20/31), smart AI for Aces, leaders, E4, rematches | `src/data/trainers_frlg.party` |
| Rocket Ball (Light Ball for every Meowth form), Volcanic Core (Typhlosion SpA x1.5, Spe x1.2) | `src/data/items.h` |
| Premier Ball catch rate 1.25x (D64) | `src/battle_script_commands.c` |
| Shiny odds 1/4096 (D49); Shiny Charm from Oak in the professors scene after the first Hall of Fame, in place of the National Dex upgrade (D48; saves already past that scene get it from Oak in his lab or the Pokemon Mansion) | `include/constants/pokemon.h`, Oak's Lab script |
| Stone/item evolutions keep the previous form's level-up moves at the same levels; duplicates keep the earliest level (D53; 53 learnsets) | `tools/mpfr_item_evo_learnsets.py`, `src/data/pokemon/level_up_learnsets/gen_9.h` |
| Stantler learns Psyshield Bash at 32 and evolves into Wyrdeer when it levels up knowing it (D37) | `gen_9.h`, `gen_2_families.h` |

## Quality of life

- Pokedex (plan of Dec 11): National Dex from the start (older saves upgrade at any nurse or on entering Oak's Lab); HGSS-style dex pages restyled Legacy-style (move order Level-up, TM/HM by number, Tutor, Egg; numeric catch rate, friendship, hatch steps; KANTO text and tiles). After the first Hall of Fame, Oak, Elm and Birch meet you outside your house once and point you to Celio on One Island. `src/pokedex_plus_hgss.c`, `data/scripts/mpfr_national_dex.inc`, `data/maps/PalletTown_Frlg/scripts.inc`.

- HM-free field moves: badge + any party Pokemon that could learn the move.
- Running Shoes from Mom at the start. Lucky Egg from Daisy (D62); Exp. Share (key-item on/off toggle) from the Route 15 gate aide at 50 species (D63).
- Town Map lives in the DexNav screen (SELECT), with Fly from the map.
- SELECT holds 4 registered key items (D55): Register asks for slot 1-4; with one item SELECT uses it, with more SELECT opens a list (A uses, B closes). Slot 1 is the old registered item, so old saves keep it. `src/mpfr_select_menu.c`.
- Route 5 Day Care: when you pick up a Pokemon that gained levels, the man offers a free move relearn (D52). `data/scripts/day_care_frlg.inc`.
- Gym guides add a type tip page for each leader (D56; Celadon has no guide). `data/scripts/mpfr_gym_tips.inc`.
- Items go to the PC when the bag is full; fast nurse heal; faster text; no battle intro slide; bike at top speed; always-bite fishing.
- Summary-screen move relearner (level-up, egg, TM, tutor), unlocked by Oak's Aide in the Celadon Pokemon Center after 40 species caught.
- IV/EV pages, reusable TMs, TM01-TM100 (TM pocket in SaveBlock3 with old-save migration), Gen 9 TM swaps, modernized move tutors (Hex tutor in Lavender for Hisuian Typhlosion).
- Teachy TV is a portable PC (Box Link). Itemfinder removed: hidden items are visible item balls that respawn every 2000 steps.
- Escape Rope is a permanent key item from the hiker in the Route 4 Pokemon Center; removed from shops and item balls (D71).
- Nature Mints at Celadon 5F; Ability Capsule/Patch at Indigo Plateau postgame; Hyper Trainer in One Island PC; Infinite Repel and Exp. Candies from the postgame aide.
- Followers on (classic ball throw kept).
- Game Corner: HGSS-style flip-panel game replaces slots; prizes include Dratini, Bagon, Larvitar, Beldum, Porygon.
- Rods Yellow Legacy-style: Old Rod in Viridian Mart, Good Rod in Vermilion.

## Poke Radar (D66) and hidden Pokemon (D75)

- Oak gives the Poke Radar with the Poke Balls (old saves get it on load). The DexNav screen stays as a map/info page; its search is off.
- After 50 steps of charge, using the radar shakes one patch per ring (1-4 tiles). Stepping on a patch starts a battle; winning reshakes and continues the chain. Farther patches are likelier to keep the chained species.
- Chain bonuses: hidden-list odds 10% + 2% per link (max 40%), perfect IVs = chain / 5 (max 3), extra shiny rolls = chain / 2 (max 20). Another battle or walking 6+ tiles away ends the chain.
- Every place with wild Pokemon has 3 hidden Pokemon, land or water (Draft 4 lists: `tools/mpfr_wild_draft4/spec.py`); hidden-only Pokemon have their hidden ability.
- Code: bottom of `src/dexnav.c` (`MpfrRadar*`); hidden lists in `src/data/wild_encounters.json` (`hidden_mons`, encounter_rate 1 = water list).

## Starters, rival, story

- Elm and Birch are in Oak's Lab; Oak's question picks the Kanto, Johto or Hoenn trio. Starters (player and rival) are shiny with 3 perfect IVs.
- Rival has nine full team progressions (per starter); Johto/Hoenn versions use separate trainer IDs picked in code.
- Story (world-merging, tremors, Paradox reveal): `data/scripts/mpfr_story.inc`, `src/mpfr_statics.c`. Vermilion port: Great Tusk and Iron Treads story battles, "Donphan theory".
- Jessie & James arc: double battles at Mt. Moon B2F (Meowth stands with them, D69), Rocket Hideout, Pokemon Tower, Silph Co.; postgame Viridian Gym side story and rematch. `data/scripts/mpfr_jessie_james.inc`, `src/mpfr_jj_gym.c`.
- Weather trio quest, mythical events, 24 postgame statics (legendaries + Paradoxes, 3 perfect IVs), roaming Johto dogs and Latis, postgame starters (all three stages, after the Hall of Fame, 5% per line): grass lines in Pattern Bush, water lines surfing Water Path, fire lines (plus Hisuian Typhlosion) in Mt. Ember Ruby Path 1F-B3F (playtest 4).
- Professor superbosses (Oak, Elm, Birch) after a Champion rematch; Professor Rowan final boss in Cerulean Cave.
- Sinnoh sprites (Dec 14): Cynthia's and Rowan's overworld sprites are FireRed-size (16x32) Sinnoh sprites from LiderMorti00/Sinnoh-pokeemerald-expansion; Cynthia's battle sprite is her Diamond/Pearl sprite from sinnoh-remakes/pokeemerald-platinum. Rowan's battle sprite is still the DP intro placeholder.

## Paradox weather (D77, D78)

- From the Boulder Badge (playtest session 3; was the first Hall of Fame) until both Paradox Donphans (Great Tusk, Iron Treads) are defeated or caught. Then it ends for good.
- Rotating weather, rerolled region-wide every 500 steps: Route 10 thunder 50 / rain 25 / clear 25; Routes 12-13 rain 50 / downpour 20 / clear 30; Route 20 downpour 40 / rain 30 / clear 30; Route 3 snow 50 / clear 50.
- While the weather is up, weather-only Pokemon take 20% of the table: Route 3 Snorunt / Alolan Sandshrew / Swinub; Route 10 (thunder) Electrike / Mareep; Routes 12-13 Lotad / Wingull; Route 20 (downpour, surfing) Mantine / Pelipper.
- Permanent weather: harsh sun on Kindle Road, Mt. Ember outside, Cinnabar; snow on Four Island; sandstorm on Route 23 and Sevault Canyon + Entrance. Overworld weather carries into battle.
- Code: `src/mpfr_weather.c`; map weather in each `map.json`.

## Trainer Guide (D70)

- The Fame Checker is now the Trainer Guide (key item, usable from the field or SELECT).
- Leaders & Rival: gym leaders, Elite Four (rematch teams once champion) and the rival, once met or beaten. Shows main type, team with current levels (badge scaling included for leaders) and the types that counter them.
- Beaten Trainers: every beaten story trainer by place, with Pokemon and levels (ROM levels).
- Playtest note 45 (Dec 20): the people and trainer lists are Pokedex-style scrolling lists (8 rows, up/down); a panel on the right shows the highlighted entry's class, name, type, team with levels, prize money and the EXP the current lead would get. Pressing A still shows the full text (counters for leaders). `DYN_MULTICHOICE_CB_MPFR_GUIDE` in `src/script_menu.c` drives the panel.
- Code: `src/mpfr_trainer_guide.c`, `data/scripts/mpfr_trainer_guide.inc`. Place table `src/data/mpfr_trainer_guide.h` is generated by `tools/mpfr_trainer_guide.py`; rerun after adding or moving trainers.

## Trainers, gyms, League

| Change | Where |
|---|---|
| All route/dungeon trainers redrafted by section (Section 1 + Draft 1 swaps D80) | `src/data/trainers_frlg.party` |
| Gym leaders and 41 gym trainers rebuilt (themed teams, items, strategy moves) | same |
| Yellow Legacy-style badge scaling for Surge, Erika, Koga, Sabrina, Blaine (level shift or slot team) | `src/badge_scaled_trainers.c`, `src/data/badge_scaled_trainers.h` |
| Gym leader rematches after Champion: competitive double battles | `data/scripts/mpfr_gym_rematch.inc` |
| Elite Four and Champion: competitive first-run teams; rematch teams (singles) | `src/data/trainers_frlg.party` |
| Giovanni's Gym ace is Mega Kangaskhan (D51) | `src/data/trainers_frlg.party` |
| Battle Tower replaces Trainer Tower on Seven Island: set pool, Normal/Super tiers, Battle Legends (Blue, Red, Cynthia), Multis with 12 preset partners | `src/mpfr_battle_tower.c`, `firered-hack/tower/tower_pool.txt` (project files) |

## Wild Pokemon, items and places

- LGPE-style placement: every Gen 1-3 Pokemon catchable; babies early, evolutions later; section-by-section tables (D1-D81). `src/data/wild_encounters.json`.
- Feebas on every Old Rod (evolves Lv20). Mt. Moon: choose 1 of 4 fossils; fossils rest on the floor (D74); Route 4 scientist revives one at Lv5 and leaves for Cinnabar (D68).
- Nincada salesman in the Route 4 Pokemon Center (D7).
- Regional evolutions in themed places: Alolan Raichu/Exeggutor on Cinnabar, Alolan Marowak in Pokemon Tower, Galarian Weezing in Pokemon Mansion, Galarian Mr. Mime when Mime Jr. knowing Mimic levels up in a snowy place (Seafoam, Four Island, Icefall Cave, or snow weather) (D79), Hisuian Typhlosion = Quilava knowing Hex at Lv36.
- Galarica Cuff and Wreath: Fuchsia fishing brother gift and Celadon 4F shop (D79). Mega Stones in themed spots plus a postgame salesman (`data/scripts/mpfr_mega_stones.inc`).
- In-game trades give postgame-only Pokemon (`src/data/trade.h`).
- Fighting Dojo: Hitmonlee, Hitmonchan and Hitmontop stand on the floor; take one and the others leave (D46).
- Galarian birds moved: Articuno in Seafoam B4F, Zapdos in the Power Plant, Moltres on Mt. Ember's summit, each after catching its Kanto form (D47). `src/mpfr_statics.c`.
- Safari Zone (D39, D44): no step limit, only Safari Balls; bait keeps the Pokemon from fleeing for a few turns, rocks raise the catch rate (and stop fleeing while it is still eating), rare Pokemon (catch rate 45 or lower) flee more. `src/battle_safari.c`, `src/safari_zone.c`.
- Viridian Forest north gate youngster talks about shaking grass (D57).
- Snubbull/Granbull learn Fire/Ice/Thunder Fang by level (D63).

## Draft 4 wild plan (Dec 15, final)

Jesus's map-by-map review of Dec 15, applied with `tools/mpfr_wild_draft4/` (`spec.py` = the plan, `apply_draft4.py` = one-shot script; do not rerun on later builds). FireRed and LeafGreen entries match.

- Surf: 19 of the 20 reviewed tables changed (Route 4 kept), plus Safari North Surf and rods (Clamperl, Luvdisc, Relicanth, Chinchou, Lanturn).
- Grass and caves: 47 tables, Route 1 to Cerulean Cave. Rule now: weak Pokemon early, repeats allowed, neighbouring routes share 1-2 species at most. Later homes: Nidorans Route 9, Slakoth Route 8, Doduo Routes 16-18.
- Altering Cave is a postgame cave at Lv40-48 (all 9 variants share one table). Cerulean Cave is Lv58-68 (grass, Rock Smash, Radar).
- Poke Radar: every list redone, 3 per map (2 early finds with a useful hidden ability + 1 strong Pokemon). Water-only maps now have 3. Safari Center and Route 21 lists are now land lists.
- Shares that do not fit the 12 fixed grass slots: Route 4 (Ekans 20, Sandshrew 20, Cacnea 4, Phanpy 1), Route 25 (Azurill 20, Chingling 5), Route 5 (Happiny 20, Zigzagoon 9, Growlithe 1), Route 6 (Electrike 20, Houndour 9, Vulpix 1), Route 11 (Farfetch'd 20, Pineco 5).
- Levels: the plan's band per table; evolved Pokemon start at their evolution level (or the upper half of the band for item/friendship evolutions).

## Trainer pass (Dec 15)

Every trainer checked against the Draft 4 wild tables; 86 edits in `src/data/trainers_frlg.party`, listed in `tools/mpfr_trainer_pass/ops.py` (`apply_ops.py` is the one-shot script; do not rerun).

- Rules: trainers use Pokemon from their area or any earlier route; water trainers may use Pokemon from the water of passed areas; Rocket grunts keep the Rocket pool; any learnable move is fine (level-up, TM, egg, tutor).
- Sections 1-7: species swaps where the old Pokemon is no longer catchable by then (Nidorans, Machop, Voltorb, Dodrio, Xatu and others), with new lesson moves. Cocoons stay only on Greg and James (Route 3).
- Feint Attack (not learnable) replaced on 16 Pokemon; Assist replaced on Susie's Delcatty.
- Dec 16: the last two Feint Attacks are gone too (Silph Grunt 31's Sneasel has Knock Off, Breeder Bethany's Sableye has Shadow Sneak).
- Move fixes: Lt. Surge (Electro Ball), Erika (Weather Ball), Blaine (Wild Charge), Giovanni in the Hideout (Crunch), rival at Pokemon Tower (Sucker Punch; Lairon Lv22 is now Aron on all three Kanto teams).

## Follow-up fixes (Dec 16)

- Typhlosion and Hisuian Typhlosion: Eruption is also a Lv1 (relearner) move; Lv60 stays. `gen_9.h`.
- Waterfall (HM07) item ball moved from Icefall Cave 1F to Seafoam Islands B4F, beside Articuno (same flag, so saves that already took it get no second copy).
- Route 4 fossil aide no longer revives Old Amber (fossils only). `data/maps/Route4_Frlg/scripts.inc`.
- Route 11 east gate trade: Nidorino for Galarian Slowpoke (was Paldean Wooper). `src/data/trade.h`.

## Draft 2 playtest, session 3 (Dec 14)

- Pokemon Center 2F hang fixed: vars FRLG defines as 0 (e.g. VAR_CABLE_CLUB_STATE) now read as 0 instead of trapping (`src/event_data.c`).
- Center move tutor stands beside the nurse behind the counter, Emerald Pokemon Breeder sprite (`OBJ_EVENT_GFX_WOMAN_2`).
- Pewter garden: two rows of 6 berry trees on Emerald soft soil (new tiles in the Pewter tileset, palette 7), flower rows between; picked spots can't be replanted and regrow the same berry every 4000 steps. 12 trees because 16 goes over the 16 on-screen object limit.
- Follower stays one tile behind at the faster walk/run/bike speeds (`FollowablePlayerMovement_Step`).
- TM text: TMs are reusable; badge HM text says a Pokemon only has to be able to learn the move.
- Tremors scale like Magnitude: Oak's Lab 1, each gym leader after their TM speech (Brock 2 ... Giovanni 9, own line), first Champion win 9, Vermilion port 10; story tremors use badges + 1 (`MpfrSetTremorMagnitude`).
- Lunatone/Solrock moved from Mt. Moon to Rock Tunnel (Lv14-16, replacing a Mawile and an Onix slot); Mt. Moon slots went to Cleffa, Aron, Bonsly; Super Nerd Jovan now uses Clefairy + Aron (Jesus picked).

## Level-up movesets and TM list (Dec 14 review)

- Level-up learnsets changed for 341 learnsets from Jesus's 29 review Docs (evolved forms mostly use the first stage's levels; big moves pulled before the Elite Four; signature moves on evolving). Op lists and script in `tools/mpfr_learnset_review/`.
- Moves taken off level-up (doubles-only moves and anything else removed) are kept as Lv1 entries, so the Move Reminder still teaches them. Snubbull/Granbull lose Growl completely.
- TM list: still 100 TMs in the same places; 17 swaps: TM01 Giga Impact, TM03 Roar (Misty), TM07 Body Press, TM46 Foul Play, TM48 Power Gem, TM52 Haze, TM54 Poltergeist, TM55 Yawn, TM56 Trailblaze, TM57 Snarl, TM60 Roost, TM61 Bug Buzz, TM62 Defog, TM73 Flare Blitz, TM74 Charm, TM75 Avalanche, TM92 Moonblast (`include/constants/tms_hms.h`, `src/data/items.h`). Compatibility comes from `all_learnables.json` (every game, every method).
- The 17 removed TM moves are now Move Reminder (tutor) moves for every Pokemon that could learn them (`extraTutors` in `src/data/pokemon/special_movesets.json`).
- Evolutions: Hisuian Voltorb Lv30 (was Leaf Stone); Magby, Elekid and Smoochum by friendship (were Lv30); Slugma Lv27 (was 38).
- Trainer moves (Dec 16, Jesus chose "add them back"): 8 moves that trainers use below the new learn level got a Lv1 Move Reminder entry again, keeping the reviewed level too: Exeggutor Leaf Storm, Alolan Exeggutor Wood Hammer, Swellow Brave Bird, Fearow Drill Run, Obstagoon Cross Chop, Alolan Sandslash Icicle Crash, Venomoth Quiver Dance, Blastoise Shell Smash (`tools/mpfr_learnset_review/30_trainer_moves.txt`).
- Jessie's Seviper at Silph: Haze (no longer learnable after the Dec 16 TM changes) -> Coil.

## Base stats pass (Dec 14 review)

- New base stats for 110 species entries from Jesus's 28 review sets (birds, early bugs, starters and grass, Electric/Fire/Dark/Poison, fighters/psychics/fairies/normals, Water/Rock/Ground/Ghost, Flareon). Regional forms change where the review says "both forms" (Geodude line, Marowak) or lists them (Raticate, Ninetales, Meowth, Persian, Dugtrio, Sandslash); all four Castform forms change. Values are plain numbers in `src/data/pokemon/species_info/gen_*_families.h`.
- Megas stay exactly 100 above their base forms (Pidgeot, Beedrill, Meganium, Manectric, Absol, Absol Z, Sharpedo, Mawile, Sableye, Banette).
- Abilities: Magma Armor also cuts Water damage to 1/8 (Emerald Legacy) and is Magcargo-only; Slugma = Flame Body / Flame Body / Weak Armor; Camerupt = Flame Body / Solid Rock / Anger Point; Tropius = Chlorophyll / Thick Fat / Harvest (`src/battle_util.c`, `src/data/abilities.h`).
- Ledian is a physical puncher: Iron Fist / Iron Fist / Early Bird (hidden). Ledian and Ledyba: Comet Punch for Swift, Lunge for Struggle Bug, Ice/Thunder/Fire Punch for Bug Buzz, Dual Wingbeat for Air Slash, Leech Life added; Ledian learns Power-Up Punch on evolving. Replaced moves stay as Lv1 Move Reminder entries.

## Upstairs move tutors and final TM list (Dec 16 plan)

- Pokemon Center 2F, all Kanto/Sevii Centers: the left desk (was Wireless Club) is the UTILITY TUTOR (status moves) and the middle desk (was Union Room) is the COMBAT TUTOR (damaging moves), open after the first Hall of Fame (`FLAG_SYS_GAME_CLEAR`). Before that both say the service is undergoing maintenance. Direct Corner is unchanged. Teala's Wireless Club first-visit tutorial is off. `data/scripts/mpfr_upstairs_tutors.inc`.
- Tutor list per Pokemon = every move it can learn in any official game (`all_learnables.json`), minus moves the modern games dropped (not usable in Sword/Shield, Scarlet/Violet or Legends Z-A: Return, Frustration, Hidden Power, Secret Power, Pursuit... list in `mpfrUpstairsExcluded`, `special_movesets.json`), minus the 100 TM moves and the HM moves, minus its own level-up moves (Jesus, Dec 16). Uses the move relearner screen; data generated into `src/data/pokemon/mpfr_upstairs_learnsets.h`; logic in `src/move_relearner.c`.
- Price per move, paid once, then free for every Pokemon: status 2,000; under 60 power 1,000; 60-89 3,000; 90+ 5,000; no set power 3,000. Paid moves are one bit per move at the end of SaveBlock3 (older saves start with none paid).
- Relearner list cap raised from 60 to 300 (Mew's 100 TMs + HMs overflowed 60); the summary-screen relearner keeps its own lists, so these moves stay locked mid-game.
- TM list (Doc's final 100, same 100 places): TM05 Swagger, TM09 Payback, TM32 Double Team, TM46 Thief, TM49 Torment, TM52 False Swipe, TM53 Fling, TM54 Flame Charge, TM55 Attract, TM56 Safeguard, TM57 Psych Up, TM58 Hidden Power, TM62 Steel Wing, TM64 Dream Eater, TM80 Return, TM81 Frustration, TM83 Psychic Fangs, TM84 Explosion (Koga's gym trainer), TM96 Icicle Crash, TM98 Hail, TM99 Dual Wingbeat. The 21 cut TM moves are at the upstairs tutors.

## Draft 2 playtest, session 4 (Dec 17)

- Summary screen shows IVs as numbers 0-31 (`P_SUMMARY_SCREEN_IV_EV_VALUES`).
- Sparkling item spots don't block anyone; stepping onto one picks the item up (`MpfrTryPickUpSparkle`).
- Pewter garden: one top row of 8 trees on soft soil, 4 each side of the berry NPC (Cheri, Chesto, Pecha, Rawst | Aspear, Oran, Persim, Sitrus); bottom row flowers again. Older saves are replanted on entering Pewter.
- Idea logged, not built: bike upgrades with Fly/Surf (Jesus will design).

## Fixes

- Teleport froze on FRLG (Mr. Briney reset script on a null var) (D65).
- Save corruption when save blocks move; non-TM items in the TM pocket repaired on load; old saves loading a wrong layout.
- AI never Dynamaxes or Terastallizes.

## Wailord, Wyrdeer, Elm's egg (Dec 16)

- Static Wailord Lv40 on Route 19 at (4,46): open water at the south end where the route turns west toward Route 20 and Seafoam. Main story, one time. Gone after any battle with it, including running away or blacking out. Flag `FLAG_MPFR_HIDE_WAILORD` (0x7F8), script `Route19_EventScript_Wailord`.
- Wyrdeer Lv40-50 takes Fearow's 20% grass slot at Sevault Canyon Entrance (FireRed and LeafGreen tables).
- Professor Elm's aide stands in the Pewter City Pokemon Center at (11,5) and gives one Togepi egg after the Boulder Badge. Flag `FLAG_MPFR_GOT_ELM_EGG` (0x7F9). The Water Labyrinth Togepi egg is unchanged, so two Togepi eggs exist.

## Item review and item spots (Dec 16)

| Change | Where |
|---|---|
| "Cut" items keep their data but leave every map, shop, gift and wild held slot: X items, Dire Hit, Guard Spec., Yellow Flute (Game Corner), Heart Scale (Tanoby sparkles give Nuggets), Town Map (One Island gift), Max Revive balls (now Max Honey) | item scripts, shops |
| 27 one-time item balls swapped to held battle items (Shell Bell, Life Orb, Choice Specs, Focus Sash...); labels keep old names | `data/scripts/item_ball_scripts_frlg.inc` |
| 20 returning spots changed (Nuggets, Bottle Caps, Exp. Candies, Max Honey) | `data/scripts/mpfr_hidden_items.inc` |
| Returning spots show an animated sparkle instead of a ball (OBJ_EVENT_GFX_MPFR_ITEM_SPARKLE, 169 objects) | `graphics/object_events/pics/misc/mpfr_item_sparkle.png`, 76 map.json |
| 19 new item balls (FLAG_0x300-0x312) and 3 Max Honey sparkles (0x313-0x315) | `data/scripts/mpfr_item_plan.inc`, map.json |
| Gifts (FLAG_0x316-0x320): Luck + Odd Incense (Day Care man), Room Service (Celadon Hotel), Toxic Orb (Fuchsia gym guide, 5 badges), Punching Glove (Karate Master), Mirror Herb (Copycat), Utility Umbrella (Cinnabar), Black + White Flute (Vermilion, 3 badges + HM01), Oval/Catching/Exp. Charm (Oak's aides, postgame), Soul Dew (Birch, Champion room) | `data/scripts/mpfr_item_plan.inc` |
| Celadon 5F: Power items on the X-item list, Fresh-Start Mochi after the Champion, herb seller NPC (Energy Powder/Root, Heal Powder, Revival Herb) | `CeladonCity_DepartmentStore_5F_Frlg` |
| Game Corner: Fairy Feather 1,000 coins, Loaded Dice 3,000 coins (replace Yellow Flute) | prize room, `src/data/script_menu.h` |
| Indigo Plateau mart sells Max Revive; Mega Stone seller adds Booster Energy (10,000) once the Paradox story opens | Indigo PC, `data/scripts/mpfr_mega_stones.inc`, `src/data/items.h` |
| Wild Luvdisc hold Rare Candy 50%; every Meowth form may hold a Rocket Ball (5%) | species info |
| Diglett's Cave (all 3 maps): permanent sandstorm | map.json |

## Mega Stones, Volcanic Core, vitamins (Dec 16)

| Change | Where |
|---|---|
| 27 seller-only stones became show-a-Pokemon gifts from NPCs near where each Pokemon lives (FLAG_0x321-0x33A) | `data/scripts/mpfr_mega_stones.inc`, 24 map.json (Scizorite: Safari Zone gate info attendant) |
| Indigo Mega Stone seller (postgame) sells only the starter, pseudo-legendary and legendary stones, Absolite Z and Volcanic Core, one of each; SOLD OUT once bought (FLAG_0x33B-0x34B); Booster Energy added after the Paradox story opens | `mpfr_mega_stones.inc`, `src/shop.c` |
| Volcanic Core: press the Mega button; "Typhlosion is powering up!", Mega flash animation, battle-only forms SPECIES_TYPHLOSION_POWERED (78/64/128/149/85/130, Fluffy) and SPECIES_TYPHLOSION_HISUI_POWERED (73/84/78/149/125/125, Ice Scales), same sprites; uses the battle's one Mega. Old always-on 1.5x SpA / 1.2x Spe removed | `include/constants/species.h`, `gen_2_families.h`, form tables, `src/battle_util.c`, `data/battle_scripts_1.s` |
| Johto and Hisuian Typhlosion hidden ability = Drought (Cyndaquil/Quilava keep Flash Fire) | `gen_2_families.h` |
| Vitamins give 21 EVs (252 cap, 10,000 each) | `src/data/pokemon/item_effects.h` |

## Not done yet

- D73 title screen art (waits on artwork); ROM title is PARADOXKANTO (D72).
- D76 (Draft 2): hidden-ability-by-chance rework.
- Professor Rowan battle sprite: Jesus is making a custom one (current `prof_rowan_mpfr.png` is a placeholder).

## Playtest 4 (Dec 17)

- Spinarak evolves at Lv21 (Emerald Legacy).
- Rocket Ball (black ball, red R) and Volcanic Core (molten rock core) have their own item icons (drafts; Jesus may redraw). `graphics/items/icons/rocket_ball.png`, `volcanic_core.png`.
- Postgame starter lines moved/expanded as above (`src/mpfr_statics.c`, MpfrMaybeStarterEncounter); Sevault Canyon Entrance no longer has starters, Pattern Bush no longer has Cyndaquil.

## Playtest notes 44/45/55 (Dec 20)

- Route 5 and Four Island Day Cares take a Pokemon from the PC boxes or the party (box screen, like Gen 9); the "need at least two" rule is gone. `data/scripts/day_care_frlg.inc`, `data/maps/FourIsland_PokemonDayCare_Frlg/scripts.inc`, `src/daycare.c` (PutMonInRoute5Daycare handles PC_MON_CHOSEN).
- Trainer Guide: scrolling list + details panel (see Trainer Guide section).
- PC tutor NPC (Pokemon Center 1F, 19 Centers) uses Jesus's blue recolor of the Mystery Gift deliveryman, with its own palette: `OBJ_EVENT_GFX_MPFR_PC_TUTOR`, `graphics/object_events/pics/people/mpfr_pc_tutor.png`, palette tag 0x117A. The Mystery Gift man is unchanged.
- Note 54 (tutor screen redesign like Pokemon Champions) is logged only; waits for Jesus's drawings.

## Hidden items review + notes 39, 47, 58, 59 (Dec 20)

- Hidden items review (Doc https://claude.ai/artifact/HtAAnto3K2Rd7QgvMwtVun, "Your picks"): 35 returning sparkles changed in `data/scripts/mpfr_hidden_items.inc` (labels keep old item names). The 14 non-status berry spots become resist berries, Exp. Candies, Rare Candies or the never-sold Lansat/Starf/Enigma/Salac/Liechi; Oran/Sitrus spots per the doc; field cure items become their berry (Antidote->Pecha, Paralyze Heal->Cheri, Awakening->Chesto, Burn Heal->Rawst, Ice Heal->Aspear).
- Item balls (`item_ball_scripts_frlg.inc`): Viridian Forest Antidote -> Pecha Berry, Route 11 Awakening -> Chesto Berry; note 47 Rare Candy rule (S before 3rd badge, M up to 5th, Rare after): Mt. Moon 1F -> Exp. Candy S, Rocket Hideout B3F / Pokemon Tower 6F / Fuchsia Warden's House -> Exp. Candy M. Marts still sell cure items.
- Note 39: berry seller tiers no longer sell Razz, Bluk, Nanab, Wepear, Pinap, Cornn, Magost, Rabuta, Nomel, Spelon, Pamtre, Watmel, Durin, Belue (item data kept).
- Note 58: `B_BADGE_BOOST` = GEN_3 (FRLG badge stat boosts). New games ask NORMAL or HARD during Oak's intro, right after boy/girl. Old saves = NORMAL.
- HARD mode = Nuzlocke, enforced by the game (src/mpfr_nuzlocke.c, FLAG_MPFR_HARD_MODE 0x34C) until the Hall of Fame (FLAG_SYS_GAME_CLEAR), after which everything plays as NORMAL:
  - Fainted party Pokémon are moved to the last PC box (named FALLEN) when the battle ends; that box can't be withdrawn from, moved, released or deposited into until you are Champion. Revives have no effect and show SOLD OUT in marts. A message lists who fell.
  - First encounter per area: only the first wild Pokémon met in each map section (grass/water/cave/Safari) can be caught, tracked in SaveBlock3 `mpfrNuzEncounterUsed`. Dupes clause: an encounter whose family you already own (Pokédex caught) doesn't count and can't be caught. Shiny clause: shinies are always catchable. Blocked balls are not consumed. Static/scripted/roamer battles never count.
  - Nickname screen always opens after a catch. Battle style forced to SET. No badge stat boosts. Bag items in battle: Poké Balls only (held items work).
  - Level cap = ace of the next Gym Leader (badge-scaled ladder 14/21/26/32/38/43/47/50), 66 after 8 badges; `B_EXP_CAP_TYPE` EXP_CAP_HARD + `B_RARE_CANDY_CAP` (no cap outside HARD).
  - Whiteout = run over: FLAG_MPFR_RUN_OVER (0x34D) is set, a message says so, and the game continues under NORMAL rules. Losing to the early rival is exempt.
  - Autosave after every battle (silent, via MPFR_EventScript_NuzlockeAfterBattle once the player regains control).
- Note 59: former trade evolutions also evolve by trade again (held item where the original needed one), beside their new methods: Alakazam, Machamp, Golem (both), Gengar, Politoed, Slowking, Steelix, Scizor, Kingdra, Porygon2, Porygon-Z, Rhyperior, Electivire, Magmortar, Dusknoir, Huntail, Gorebyss, Milotic.
- Day Care eggs always get the Masuda Method bonus (5 extra shiny rolls per egg, stacking with the Shiny Charm) since there is no online trading (Jesus 2026-12-20). Wild and gift odds unchanged. `MpfrApplyMasudaRolls` in src/daycare.c.
- Playtest note 62 (Jesus 2026-12-20): the 46 hidden-item sparkles that had been shifted onto a walkable tile are back on the exact tile of the original FireRed hidden item (trash cans, rocks, desks, walls), reached by facing them and pressing A. Items under Snorlax (Routes 12/16), Mr. Fuji (Tower 7F) and Giovanni (Viridian Gym) become reachable when they leave, and the Route 10 Super Potion sits behind its Cut tree, all as in the original. The other 123 sparkles already matched; the 3 Max Honey sparkles are MPFR additions and stay.
- Playtest note 63 (Jesus 2026-12-20): the badge-unlocked balls (Friend, Moon, Quick, Level, Lure, Dusk, Dream, Heavy, Fast, Love) are listed at the end of every mart's buy list instead of right after the mart's own balls.
- Playtest note 68 (Jesus 2026-12-20): bike upgrades. New key items HOVER BIKE (`ITEM_HOVER_BIKE`) and WATER BIKE (`ITEM_WATER_BIKE`), used like the Bicycle; the Cerulean bike shop owner swaps them in (Main Story Line thread: Hover at the Thunder Badge, Water at the Soul Badge; flags 0x34F/0x350). Riding rules (`src/mpfr_bike.c`) come from whichever bike is in the bag: Hover Bike = no wild battles in grass, ledges crossable from both sides; Water Bike = all of that plus riding onto surfable water (not waterfalls or currents) and back to land, water encounters still happen, and you can't get off on water. Cut trees, boulders, rocks, buildings and NPCs still block. Bag icons = PokéSprite Rotom Bike (msikma) fitted to 24x24. Player sprites are Jesus's: hover_bike_red.png / hover_bike_green.png on the Hover Bike (no pedaling frames, glow swaps sides) and water_bike_red.png / water_bike_green.png on the Water Bike (regular pedaling frames). Water Bike shore prompt (Jesus 2026-12-21): with the Water Bike in the bag, facing water on foot asks "Ride the WATER BIKE?" instead of the Surf prompt (`MPFR_EventScript_RideWaterBike`, special `MpfrMountWaterBike`); it rides at bike speed (twice Surf) and water encounters still happen. Hedges and fences (Jesus 2026-12-21 "tag hedges and fences"): 144 low fence/hedge/bush metatiles across the general tileset and 13 town tilesets carry the new behavior `MB_MPFR_HOVER_FENCE` (list + stamping script in `tools/mpfr_hover_fence/`; attributes files are generated from it). An upgraded bike floats over them and can't be dismounted on one. Crossings that would skip a story blocker are refused by `sMpfrNoHoverRects` in `src/mpfr_bike.c` (mirrored in `tools/mpfr_hover_fence/no_hover.json`): Vermilion and Celadon Gym grounds (Cut trees), all of Route 2 and Route 16 (Cut trees, Snorlax), Route 12 by the Snorlax, the Route 10 Power Plant bank (Surf), and the fences along Saffron's four edges plus the Saffron-facing ends of Routes 5-8 (gate guards). Known small openings left as is: Cerulean's burgled-house back yard, Fuchsia's fenced house garden, the Route 24 strip east of Nugget Bridge, the Safari Zone's inner fences, Route 13/14/15/25 fence mazes (the intended shortcuts).
- Playtest note 68 (Jesus 2026-12-20): bike upgrades. New key items HOVER BIKE (`ITEM_HOVER_BIKE`) and WATER BIKE (`ITEM_WATER_BIKE`), used like the Bicycle; the Cerulean bike shop owner swaps them in (Main Story Line thread: Hover at the Thunder Badge, Water at the Soul Badge; flags 0x34F/0x350). Riding rules (`src/mpfr_bike.c`) come from whichever bike is in the bag: Hover Bike = no wild battles in grass, ledges crossable from both sides; Water Bike = all of that plus riding onto surfable water (not waterfalls or currents) and back to land, water encounters still happen, and you can't get off on water. Cut trees, boulders, rocks, buildings and NPCs still block. Bag icons = PokéSprite Rotom Bike (msikma) fitted to 24x24. Player sprites are Jesus's: hover_bike_red.png / hover_bike_green.png on the Hover Bike (no pedaling frames, glow swaps sides) and water_bike_red.png / water_bike_green.png on the Water Bike (regular pedaling frames). Surf as a field move is unchanged for now (open: whether the Water Bike should replace it). Low hedges/fences are still solid (open: no metatile behavior tells them from walls).

## Playtest note 54: tutor screen (Dec 21)

- One tutor screen for the Pokemon Center 1F tutor and the 2F utility/combat tutors, laid out from Jesus's mockup (`graphics/mpfr_tutor_menu/`, generated by `tools/mpfr_tutor_menu/make_gfx.py` from the 240x160 art): title bar, money, sort box (SELECT cycles Name / Type / Power), 5 white move rows with the move's type icon, scroll track with a thumb, stat boxes (category, power, accuracy), description box (PP + re-wrapped effect text), price button (first lesson, or FREE once paid), hint button. FireRed's arrow cursor and scroll arrows. Code: `src/mpfr_tutor_menu.c` (list, panels, pay-once rule); learning/replacing reuses `LearnMove` from `src/chooseboxmon.c`.
- 1F tutor now picks the Pokemon through the box screen like the 2F tutors, pays money instead of Mushrooms (Jesus: cheaper than the 2F tutors): ¥500 for the 0-badge moves, ¥1,000 at 1 badge, ¥1,500 at 3, ¥2,000 at 5, ¥3,000 at 7, Draco Meteor ¥5,000 after the Champion; pay once, then free for every Pokemon (same FLAG_TUTOR_* paid flags as before, so earlier payments carry over). Locked moves stay hidden until the badge is earned (Jesus).
- Dropped from the mockup's inspiration on Jesus's call: Filters, Range, Forget Move, VP. `src/mpfr_pc_tutor.c` and the old 1F dynmultichoice menu are gone.

## Vs. Seeker rematch teams, 30% prize money, Jesus's trainer (Dec 23)

- All 221 Vs. Seeker trainers (`REMATCH_MPFR_*`) now have rematch teams by badge step from Jesus's reviewed draft: 2 badges (Lv21), 4 badges (Lv33), 6 badges (Lv44), after the Hall of Fame (Lv61); Sevii trainers have one Lv73 post-game team. 461 teams in `src/data/mpfr_rematch_teams.party` (generated by `tools/mpfr_rematch/gen_rematch_teams.py` from `tools/mpfr_rematch/rematch_draft.json`); species, levels, moves, held items, abilities and AI flags as reviewed. A step a trainer does not have repeats the team before it, and the Vs. Seeker offers no rematch while that would still be the first-fight team. IVs by step: 10 / 20 / 20 / 31.
- The trainer keeps one id: the party and AI flags are swapped in at battle start (`src/mpfr_rematch.c`, same mechanism as the Viridian Gym side story). FireRed's leftover `_2`/`_3`/`_4` rematch ids in `gRematchTable` now all point at the first id.
- Vs. Seeker fix: `GetRematchTrainerIdVSSeeker` counted Emerald flags (always 0 in FRLG) and read `trainerIds[-1]` on the first step. Progress now comes from `FLAG_BADGE02_GET` / `FLAG_BADGE04_GET` / `FLAG_BADGE06_GET` / `FLAG_SYS_GAME_CLEAR`.
- Prize money: +30% for any trainer whose party holds a Mega Stone (Volcanic Core included) or a Paradox species, checked on the party actually fought, plus the 38 harder rematch steps on Jesus's list (`tools/mpfr_rematch/money_bonus_list.md`). Rematch prize money uses the swapped-in team's last level.
- Gia & Jes (Route 12) first fight is the reviewed six-mon double battle (Plusle, Minun, Volbeat, Illumise, Seviper, Zangoose; IVs 10, no items).
- Jesus's own trainer stands at the Indigo Plateau entrance (`TRAINER_MPFR_JESUS`, class `{PKMN} TRAINER`, money class 25, Red's overworld and battle sprites as placeholders): Lv54-56 team before the Elite Four, defeat line as written; after the Champion he offers the Lv82-86 rematch (`TRAINER_MPFR_JESUS_REMATCH`) once per Hall of Fame entry (`FLAG_MPFR_JESUS_REMATCH_DONE` 0x352, cleared on every Hall of Fame entry). Trainer ids 695-696, `TRAINERS_COUNT_FRLG` 697.

## CI: FireRed/LeafGreen only, strict warnings clean (Dec 25)

- Every PR's CI had failed since the Vs. Seeker flag landed: the Emerald jobs (build-emerald, release, test) compiled the hack for Emerald, and the hack is FireRed-only (FLAG_MPFR_*/VAR_MPFR_* live in the FRLG flag and var headers, rivalName and the reclaimed Secret Base area are FRLG save layout). `.github/workflows/build.yml` now runs build-firered, build-leafgreen and a release job that builds `make firered RELEASE=1` (the shipped ROM); the Emerald build, Emerald release and the Emerald-only mgba test job are gone, and the gate job needs only the three.
- The CI builds with `UNUSED_ERROR=1 DEPRECATED_ERROR=1`, so the hack's own code stopped using the deprecated `gPlayerParty`/`gPlayerPartyCount` (now `gParties[B_TRAINER_PLAYER]` / `gPartiesCount[B_TRAINER_PLAYER]` in `src/mpfr_blaine_device.c`, `src/mpfr_statics.c`, `src/mpfr_trainer_guide.c`, `src/dexnav.c`) and an unused empty function in `src/mpfr_tutor_menu.c` was removed. No gameplay change.

## Legendary abilities + Mega Mewtwo X cave battle (Dec 24)

- Jesus's legendary ability review (first / second / hidden): Articuno Pressure/Filter/Adaptability with base stats 90/65/100/115/125/85 (HP/Atk/Def/SpA/SpD/Spe); Zapdos Pressure/Static/Transistor; Moltres Pressure/Flame Body/Sheer Force; Galarian Articuno Competitive/Natural Cure/Tinted Lens; Galarian Zapdos Defiant/Scrappy/Reckless; Galarian Moltres Berserk/Cursed Body/Grim Neigh; Raikou Pressure/Volt Absorb/Galvanize; Entei Pressure/Flash Fire/Strong Jaw; Suicune Pressure/Water Absorb/Swift Swim; Regirock Clear Body/Sturdy/Iron Fist; Regice Clear Body/Thick Fat/Analytic; Registeel Clear Body/Heatproof/Stamina; Lugia Pressure/Water Absorb/Multiscale; Ho-Oh Pressure/Flash Fire/Regenerator; Mewtwo Pressure/Mold Breaker/Tough Claws (Mega X Steadfast and Mega Y Insomnia unchanged); Mew Synchronize/Trace/Protean; Deoxys (all forms) Pressure/Shed Skin/Protean. Latias, Latios, Kyogre, Groudon, Rayquaza, Celebi and Jirachi unchanged (`src/data/pokemon/species_info/gen_1_families.h`, `gen_2_families.h`, `gen_3_families.h`; the `P_UPDATED_ABILITIES` branches for Zapdos and the beasts are gone, the new sets apply at every setting).
- Trainer sets that used a removed ability: Oak's superboss Mewtwo Unnerve -> Pressure, Elm's superboss Raikou Inner Focus -> Volt Absorb (`src/data/trainers_frlg.party`), Battle Tower Entei Inner Focus -> Flash Fire (`src/data/mpfr_tower_mons.h`). No other trainer, tower or rematch set used a removed ability.
- Cerulean Cave Mewtwo (B1F): still a wild Lv70 battle, but it holds a Mewtwonite X and Mega Evolves into Mega Mewtwo X on its first turn, with Bulk Up, Zen Headbutt, Drain Punch and Ice Punch (special `MpfrSetupMewtwoBattle`, `src/mpfr_statics.c`). The fight uses the expansion's smart wild AI: `WE_SMART_WILD_AI_FLAG` is now special flag 0x4008 (EWRAM, never saved, cleared on every map load and again right after the battle), set only by this special. Wild Mega Evolution prints "The wild Mewtwo's Mewtwonite X is reacting to the cave's energy!" (`BattleScript_MpfrWildMegaEvolution`) instead of the trainer-and-Mega-Ring line. A caught wild Pokémon never keeps a Mega Stone (`Cmd_givecaughtmon`, `src/battle_script_commands.c`), so the caught Mewtwo is a normal Mewtwo with no held item; the Mewtwonite X and Y item balls behind it are unchanged.

## Playtest notes 65, 67, 70: Vs. Seeker, fishing, Gen 4 bag (Dec 21)

- Note 65: the Vs. Seeker works now (`I_VS_SEEKER_CHARGING` = `FLAG_MPFR_VS_SEEKER_CHARGING`, 0x351). It charges over 100 steps like FireRed's and needs no badges. Every Kanto trainer with a rematch script (221, `data/scripts/trainers_frlg.inc`) is in `gRematchTable` (`src/battle_setup.c`, generated), using FireRed's own stronger `_2`/`_3`/`_4` rematch teams where they exist (85 trainers) and the first team again for the rest. Rematch states are `u16 mpfr.trainerRematches[300]` in SaveBlock1's reclaimed Secret Base area (FireRed never uses Secret Bases), so old saves load unchanged.
- Note 67: fishing is Gen 1 style (`I_FISHING_MINIGAME GEN_1`): "Oh! A bite!" goes straight into the battle, no reel-in press.
- Note 70: the bag has Platinum's eight pockets in Platinum's order: ITEMS, MEDICINE, POKé BALLS, TMs & HMs, BERRIES, MEGA STONES (where Platinum has Mail; Mail is in ITEMS), BATTLE ITEMS, KEY ITEMS. 196 items moved out of ITEMS: Platinum's own pocket for the items it has (`pret/pokeplatinum` data); for the rest, medicine = field healing/vitamin/candy/feather/mint/Ability Capsule/Patch use (the regional treats count as medicine), battle items = X items, Dire Hit, Guard Spec., Poké Doll, Fluffy Tail, Poké Toy, Blue/Red/Yellow Flute, mega stones = everything with the Mega Stone hold effect incl. Absolite Z and the Volcanic Core. Sizes: Items 100, Medicine 40, Balls 30, TMs 110, Berries 68 (one per kind), Mega Stones 50, Battle Items 30, Key Items 40. Storage: Items/Key/Balls/Berries in the reclaimed Secret Base area, Medicine/Mega/Battle in SaveBlock3; the old SaveBlock1 pockets are migrated on load (same path as the TM pocket), and any item sitting in the wrong pocket is re-sorted. Long pocket names use the narrow font. Pocket tab art is still the old bag sprite for every pocket (Jesus draws the icons); the pocket dots at the top show eight.
- Note 75 (Dec 21, build 21f): loading an older save filled ITEMS with "Fist Plate x999" rows. `ClearSecretBases()` had left 7 bytes of 0xFF in every other Secret Base slot, and that area is now the bag/rematch storage; the bytes decoded as item 255 (Fist Plate) slots and as bogus "wants a rematch" entries. First load on the new bag now wipes the reclaimed area before migrating (SaveBlock3 `mpfrBagMagic` marks it done); a save already written by 21f keeps its items and only loses the Fist Plate slots, invalid slots and pending rematch states. The bag also draws all eight pocket dots now (the tilemap only had five).
