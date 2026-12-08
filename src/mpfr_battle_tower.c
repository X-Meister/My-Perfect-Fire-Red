// My Perfect Fire Red: Battle Tower helpers.
#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/battle_frontier.h"
#include "constants/battle_frontier_trainers.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "battle_frontier.h"
#include "data.h"
#include "constants/flags.h"

#include "data/mpfr_tower_mons.h"

// Lv. 50 bracket uses modern flat rules (user 2026-12-07): every entered Pokemon,
// higher or lower, battles at exactly Lv. 50. The real party is restored by
// LoadPlayerParty when the challenge ends, so this never changes the player's mons.
void MpfrScaleTowerPartyTo50(void)
{
    u32 i;

    if (VarGet(VAR_FRONTIER_FACILITY) != FRONTIER_FACILITY_TOWER
     || gSaveBlock2Ptr->frontier.lvlMode != FRONTIER_LVL_50)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        u32 exp;

        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        exp = gExperienceTables[gSpeciesInfo[species].growthRate][FRONTIER_MAX_LEVEL_50];
        SetMonData(mon, MON_DATA_EXP, &exp);
        CalculateMonStats(mon);
    }
}

// Normal / Super tiers (Battle Subway / Battle Tree idea, user 2026-12-07).
// One streak per mode and level: battles 1-21 are the Normal tier, 22+ the Super tier.
// Clearing battle 21 unlocks Super for that mode; later challenges may start at battle 22.
#define MPFR_TOWER_NORMAL_BATTLES 21

static u32 MpfrTowerSuperFlag(void)
{
    switch (VarGet(VAR_FRONTIER_BATTLE_MODE))
    {
    case FRONTIER_MODE_SINGLES:     return FLAG_MPFR_TOWER_SUPER_SINGLES;
    case FRONTIER_MODE_DOUBLES:     return FLAG_MPFR_TOWER_SUPER_DOUBLES;
    default:                        return FLAG_MPFR_TOWER_SUPER_MULTIS;
    }
}

static u16 *MpfrTowerStreakPtr(void)
{
    u32 mode = VarGet(VAR_FRONTIER_BATTLE_MODE);
    if (mode >= 4)
        mode = FRONTIER_MODE_SINGLES;
    return &gSaveBlock2Ptr->frontier.towerWinStreaks[mode][gSaveBlock2Ptr->frontier.lvlMode];
}

void MpfrTowerOfferSuper(void)
{
    gSpecialVar_Result = FlagGet(MpfrTowerSuperFlag()) && *MpfrTowerStreakPtr() < MPFR_TOWER_NORMAL_BATTLES;
}

void MpfrTowerStartSuper(void)
{
    u16 *streak = MpfrTowerStreakPtr();
    if (*streak < MPFR_TOWER_NORMAL_BATTLES)
        *streak = MPFR_TOWER_NORMAL_BATTLES;
}

// VAR_RESULT = TRUE when this call unlocked Super for the first time.
void MpfrTowerCheckSuperUnlock(void)
{
    u32 flag = MpfrTowerSuperFlag();
    gSpecialVar_Result = FALSE;
    if (*MpfrTowerStreakPtr() >= MPFR_TOWER_NORMAL_BATTLES && !FlagGet(flag))
    {
        FlagSet(flag);
        gSpecialVar_Result = TRUE;
    }
}
