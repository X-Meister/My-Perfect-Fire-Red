#include "global.h"
#include "mpfr_nuzlocke.h"
#include "badge_scaled_trainers.h"
#include "event_data.h"
#include "pokemon.h"
#include "difficulty.h"
#include "constants/flags.h"
#include "constants/opponents.h"

// My Perfect Fire Red: Yellow Legacy-style gym scaling. See src/data/badge_scaled_trainers.h.

// Special: VAR_RESULT = number of badges the player holds.
u16 CountPlayerBadges(void)
{
    u16 count = 0;
    for (u32 flag = FLAG_BADGE01_GET; flag < FLAG_BADGE01_GET + NUM_BADGES; flag++)
    {
        if (FlagGet(flag))
            count++;
    }
    return count;
}

#if IS_FRLG
#include "data/badge_scaled_trainers.h"

// MPFR note 58: Nuzlocke level cap = ace of the Gym Leader in the given badge slot.
u32 MpfrGymAceLevelForSlot(u32 slot)
{
    if (slot >= NUM_BADGES)
        slot = NUM_BADGES - 1;
    return sGymAceLevelBySlot[slot];
}

static const struct BadgeScaledGym *FindGym(u16 trainerId, bool32 *isLeader)
{
    for (u32 i = 0; i < ARRAY_COUNT(sBadgeScaledGyms); i++)
    {
        const struct BadgeScaledGym *gym = &sBadgeScaledGyms[i];
        if (gym->leader == trainerId)
        {
            *isLeader = TRUE;
            return gym;
        }
        for (u32 j = 0; j < ARRAY_COUNT(gym->gymTrainers) && gym->gymTrainers[j] != 0; j++)
        {
            if (gym->gymTrainers[j] == trainerId)
            {
                *isLeader = FALSE;
                return gym;
            }
        }
    }
    return NULL;
}

static u32 GetGymSlot(const struct BadgeScaledGym *gym)
{
    u32 slot = 0;
    for (u32 flag = FLAG_BADGE01_GET; flag < FLAG_BADGE01_GET + NUM_BADGES; flag++)
    {
        if (flag != gym->badgeFlag && FlagGet(flag))
            slot++;
    }
    return min(slot, NUM_BADGES - 1);
}

u16 GetBadgeScaledLeaderPartyTrainerId(u16 trainerId)
{
    bool32 isLeader;
    const struct BadgeScaledGym *gym = FindGym(trainerId, &isLeader);
    if (gym == NULL || !isLeader)
        return trainerId;
    u16 team = gym->leaderTeams[GetGymSlot(gym)];
    return team != 0 ? team : trainerId;
}

// Trainer Guide (D70): the level shift a leader's own team gets right now (0 for hand-made slot teams).
s32 GetBadgeScaledLeaderLevelOffset(u16 trainerId)
{
    bool32 isLeader;
    const struct BadgeScaledGym *gym = FindGym(trainerId, &isLeader);
    if (gym == NULL || !isLeader)
        return 0;
    u32 slot = GetGymSlot(gym);
    if (gym->leaderTeams[slot] != 0)
        return 0;
    return sGymAceLevelBySlot[slot] - sGymAceLevelBySlot[gym->vanillaSlot];
}

void ApplyBadgeScalingToTrainerParty(struct Pokemon *party, u16 trainerId)
{
    bool32 isLeader;
    const struct BadgeScaledGym *gym = FindGym(trainerId, &isLeader);
    if (gym == NULL)
        return;

    u32 slot = GetGymSlot(gym);
    if (isLeader && gym->leaderTeams[slot] != 0)
        return; // Hand-made team for this slot.

    s32 slotAce = sGymAceLevelBySlot[slot];
    s32 vanillaAce = sGymAceLevelBySlot[gym->vanillaSlot];
    s32 offset = slotAce - vanillaAce;
    if (offset == 0)
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&party[i], MON_DATA_SPECIES);
        if (species == SPECIES_NONE)
            continue;
        s32 level = (s32)GetMonData(&party[i], MON_DATA_LEVEL);
        // Leaders shift by the ace difference. Gym trainers do too when the gym comes later than
        // usual, but scale in proportion to the ace when it comes earlier (user report 2026-12-08:
        // the flat shift dropped Erika's Lv23 trainers to Lv5 as a first gym).
        if (isLeader || offset > 0)
            level += offset;
        else
            level = (level * slotAce + vanillaAce / 2) / vanillaAce;
        level = max(MIN_LEVEL, min(MAX_LEVEL, level));
        u32 exp = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        SetMonData(&party[i], MON_DATA_EXP, &exp);
        SetMonData(&party[i], MON_DATA_LEVEL, &level);
        CalculateMonStats(&party[i]);
    }
}
#else
u16 GetBadgeScaledLeaderPartyTrainerId(u16 trainerId)
{
    return trainerId;
}

s32 GetBadgeScaledLeaderLevelOffset(u16 trainerId)
{
    return 0;
}

void ApplyBadgeScalingToTrainerParty(struct Pokemon *party, u16 trainerId)
{
}
#endif

// MPFR playtest (session 3): story tremors scaled like Magnitude 1-10.
// Oak's Lab 1, Brock 2 ... Blaine 8, Giovanni 9, first Champion win 9, Vermilion port 10.
static const u8 sMpfrTremors[10][4] =
{   // vertical pan, horizontal pan, shakes, delay
    {0, 2,  8, 4}, // 1
    {1, 2, 10, 4}, // 2
    {1, 3, 12, 3}, // 3
    {2, 3, 14, 3}, // 4
    {2, 3, 16, 3}, // 5
    {2, 4, 18, 3}, // 6
    {3, 4, 18, 3}, // 7
    {3, 4, 20, 3}, // 8
    {4, 4, 22, 3}, // 9
    {4, 4, 24, 3}, // 10
};

// special: VAR_0x8008 = magnitude (0 = one more than the badge count, max 9) -> ShakeCamera args
void MpfrSetTremorMagnitude(void)
{
    u32 magnitude = gSpecialVar_0x8008;

    if (magnitude == 0)
        magnitude = min(CountPlayerBadges() + 1, 9);
    magnitude = min(max(magnitude, 1), 10);
    gSpecialVar_0x8004 = sMpfrTremors[magnitude - 1][0];
    gSpecialVar_0x8005 = sMpfrTremors[magnitude - 1][1];
    gSpecialVar_0x8006 = sMpfrTremors[magnitude - 1][2];
    gSpecialVar_0x8007 = sMpfrTremors[magnitude - 1][3];
}

// special: VAR_RESULT = TRUE when badges boost the player's stats in battle (Cerulean badge man).
// Boosts follow B_BADGE_BOOST and are off on the hard difficulty.
u16 MpfrBadgeBoostsOn(void)
{
    if (B_BADGE_BOOST > GEN_3)
        return FALSE;
    return !MpfrNuzlockeActive(); // HARD mode (Nuzlocke) has no badge boosts until the Hall of Fame; same test as battle_util.c
}
