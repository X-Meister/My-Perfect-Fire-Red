# Paradox Kanto Pokédex page

Regenerates the public Pokédex web page (species stats, abilities, evolutions,
level-up moves, locations, and item sources without hidden items).

    make firered RELEASE=1 -j$(nproc)          # needs pokefirered-release.elf/.gba
    python3 tools/mpfr_pokedex/export.py       # writes tools/mpfr_pokedex/page/data.json

`page/index.html` loads `data.json`, `mons.png` (front sprites, 64px cells, 24 per row) and `items.png` (item icons, 24px cells); publish all four together. Sprites come from the PNG/palette files the ROM build uses (TM/HM discs coloured by move type).

How it reads the data:
- Stats, abilities, evolutions, learnsets, item names: read from the built ROM, with
  struct offsets taken from `layout.c` compiled by arm-none-eabi-gcc.
- Wild/Radar/fishing: `src/data/wild_encounters.json` (FireRed tables).
- Statics/paradox: `src/mpfr_statics.c`; roamers: `src/roamer.c`; trades: `src/data/trade.h`;
  gifts/statics/fossils/prizes: map scripts. Starters are a short hand list in export.py.
- Items: item-ball objects, `pokemart` lists (badge/postgame conditions from the goto_if
  lines), badge balls from `src/shop_criteria.c`, `giveitem` gifts, wild held items.
  Hidden items and the returning sparkle spots are left out on purpose.
