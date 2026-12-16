#include "global.h"
#include "test/battle.h"

// My Perfect Fire Red: Volcanic Core works like a Mega Evolution without a new sprite.

SINGLE_BATTLE_TEST("Volcanic Core: Typhlosion powers up and gains Fluffy")
{
    GIVEN {
        PLAYER(SPECIES_TYPHLOSION) { Item(ITEM_VOLCANIC_CORE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        MESSAGE("Typhlosion is powering up!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TYPHLOSION_POWERED);
        EXPECT_EQ(player->ability, ABILITY_FLUFFY);
    }
}

SINGLE_BATTLE_TEST("Volcanic Core: Hisuian Typhlosion powers up and gains Ice Scales")
{
    GIVEN {
        PLAYER(SPECIES_TYPHLOSION_HISUI) { Item(ITEM_VOLCANIC_CORE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        MESSAGE("Typhlosion is powering up!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_TYPHLOSION_HISUI_POWERED);
        EXPECT_EQ(player->ability, ABILITY_ICE_SCALES);
    }
}

SINGLE_BATTLE_TEST("Volcanic Core: counts as the battle's one Mega")
{
    GIVEN {
        PLAYER(SPECIES_TYPHLOSION) { Item(ITEM_VOLCANIC_CORE); }
        PLAYER(SPECIES_VENUSAUR) { Item(ITEM_VENUSAURITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_VENUSAUR);
    }
}
