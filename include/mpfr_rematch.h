#ifndef GUARD_MPFR_REMATCH_H
#define GUARD_MPFR_REMATCH_H

// MPFR: Vs. Seeker rematch teams by badge step (2 / 4 / 6 badges, after the Hall of Fame).
struct Trainer;

// Progress 0 = under 2 badges ... 4 = Hall of Fame. A trainer's rematch party is the team of the
// latest step they have at or below the current progress; no team yet = no rematch offered.
u32 MpfrRematchProgress(void);
bool32 MpfrIsBadgeStepRematchTrainer(u16 trainerId);
bool32 MpfrRematchTeamAvailable(u16 trainerId);
const struct Trainer *MpfrRematchPartyOverride(u16 trainerId);
const struct Trainer *MpfrTrainerPartyOverride(u16 trainerId);
bool32 MpfrRematchListMoneyBonus(u16 trainerId);

#endif // GUARD_MPFR_REMATCH_H
