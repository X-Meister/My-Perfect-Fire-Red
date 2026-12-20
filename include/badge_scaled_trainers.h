#ifndef GUARD_BADGE_SCALED_TRAINERS_H
#define GUARD_BADGE_SCALED_TRAINERS_H

// My Perfect Fire Red: Yellow Legacy-style gym scaling.
// Gyms that can be challenged in more than one order adjust their leader and
// gym trainers to the number of other badges the player holds.
// Data lives in src/data/badge_scaled_trainers.h.

void ApplyBadgeScalingToTrainerParty(struct Pokemon *party, u16 trainerId);
u16 GetBadgeScaledLeaderPartyTrainerId(u16 trainerId);
s32 GetBadgeScaledLeaderLevelOffset(u16 trainerId);
u16 CountPlayerBadges(void);
u32 MpfrGymAceLevelForSlot(u32 slot);
u16 MpfrBadgeBoostsOn(void);

#endif // GUARD_BADGE_SCALED_TRAINERS_H
