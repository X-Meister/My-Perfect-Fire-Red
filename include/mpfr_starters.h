#ifndef GUARD_MPFR_STARTERS_H
#define GUARD_MPFR_STARTERS_H

// My Perfect Fire Red: Oak's question picks the Kanto, Johto or Hoenn starter trio.
// VAR_MPFR_STARTER_REGION holds the region; VAR_STARTER_MON keeps its vanilla
// meaning by role (0 Grass, 1 Water, 2 Fire), so every rival script still works.

enum MpfrStarterRegion
{
    MPFR_STARTERS_KANTO,
    MPFR_STARTERS_JOHTO,
    MPFR_STARTERS_HOENN,
    MPFR_STARTERS_COUNT,
};

u16 GetMpfrStarterSpecies(void);
void RemapRivalStarterLineInParty(struct Pokemon *party, u16 trainerId);
u16 MpfrGetRivalRegionPartyTrainerId(u16 trainerId);

#endif // GUARD_MPFR_STARTERS_H
