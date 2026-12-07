// My Perfect Fire Red: Battle Tower helpers.
#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/battle_frontier.h"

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
