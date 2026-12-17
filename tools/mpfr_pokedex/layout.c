// My Perfect Fire Red Pokedex exporter: struct offsets/sizes for export.py (compiled with -S, never linked).
#include "global.h"
#include "pokemon.h"
#include "item.h"
#include "move.h"
#include "data.h"
#include "constants/abilities.h"
#include "constants/tms_hms.h"
#define O(s,f) const int off_##s##_##f = offsetof(struct s, f);
#define S(s) const int size_##s = sizeof(struct s);
O(SpeciesInfo, baseHP) O(SpeciesInfo, types) O(SpeciesInfo, abilities) O(SpeciesInfo, speciesName)
O(SpeciesInfo, height) O(SpeciesInfo, levelUpLearnset) O(SpeciesInfo, evolutions) O(SpeciesInfo, formSpeciesIdTable)
O(SpeciesInfo, catchRate) O(SpeciesInfo, eggGroups) O(SpeciesInfo, genderRatio) O(SpeciesInfo, itemCommon) O(SpeciesInfo, itemRare) O(SpeciesInfo, categoryName) O(SpeciesInfo, description)
O(SpeciesInfo, frontPic) O(SpeciesInfo, palette)
S(SpeciesInfo)
const int size_Type = sizeof(enum Type);
const int size_Ability = sizeof(enum Ability);
const int size_Item = sizeof(enum Item);
const int size_EggGroup = sizeof(enum EggGroup);
O(Evolution, method) O(Evolution, param) O(Evolution, targetSpecies) O(Evolution, params) S(Evolution)
const int size_Species = sizeof(enum Species);
O(LevelUpMove, move) O(LevelUpMove, level) S(LevelUpMove)
O(MoveInfo, name) S(MoveInfo)
O(AbilityInfo, name) O(AbilityInfo, description) S(AbilityInfo)
O(ItemInfo, name) O(ItemInfo, price) O(ItemInfo, description) O(ItemInfo, iconPic) O(ItemInfo, iconPalette) S(ItemInfo)
O(TypeInfo, name) O(TypeInfo, paletteTMHM) S(TypeInfo)
#define TMV(x) MOVE_##x,
const int tmhm_moves[] = { FOREACH_TMHM(TMV) };
