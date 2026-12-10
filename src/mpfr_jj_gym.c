// MPFR: Viridian Gym side story (postgame). Gym trainers fight Jessie & James's
// "first version" teams at stage 1, and the "rebuilt" teams from stage 3 on.
#include "global.h"
#include "battle.h"
#include "data.h"
#include "event_data.h"
#include "mpfr_jj_gym.h"
#include "constants/battle_ai.h"
#include "constants/mpfr_jj_gym.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

static const struct Trainer sMpfrJJGymTrainers[DIFFICULTY_COUNT][MPFR_JJGYM_COUNT] =
{
#include "data/mpfr_jj_gym.h"
};

static const u16 sMpfrJJGymTrainerIds[8] =
{
    TRAINER_BLACK_BELT_TAKASHI, TRAINER_COOLTRAINER_YUJI, TRAINER_BLACK_BELT_ATSUSHI, TRAINER_TAMER_JASON,
    TRAINER_TAMER_COLE, TRAINER_BLACK_BELT_KIYO, TRAINER_COOLTRAINER_SAMUEL, TRAINER_COOLTRAINER_WARREN,
};

const struct Trainer *MpfrJJGymPartyOverride(u16 trainerId)
{
    u32 stage = VarGet(VAR_MPFR_JJ_GYM_STAGE);
    u32 version;
    if (stage == 1 || stage == 2)
        version = 0;
    else if (stage >= 3)
        version = 1;
    else
        return NULL;
    for (u32 i = 0; i < ARRAY_COUNT(sMpfrJJGymTrainerIds); i++)
    {
        if (sMpfrJJGymTrainerIds[i] == trainerId)
            return &sMpfrJJGymTrainers[DIFFICULTY_NORMAL][version * 8 + i];
    }
    return NULL;
}

// VAR_0x8004 = trainer index 0-7. Sets its bit; VAR_RESULT = TRUE once all 8 are beaten this stage.
void MpfrJJGymMarkBeaten(void)
{
    u16 mask = VarGet(VAR_MPFR_JJ_GYM_BEATEN) | (1 << gSpecialVar_0x8004);
    VarSet(VAR_MPFR_JJ_GYM_BEATEN, mask);
    gSpecialVar_Result = (mask == 0xFF);
}

void MpfrJJGymAllBeaten(void)
{
    gSpecialVar_Result = (VarGet(VAR_MPFR_JJ_GYM_BEATEN) == 0xFF);
}
