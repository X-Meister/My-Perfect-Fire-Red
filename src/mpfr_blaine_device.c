// MPFR: Blaine's one-time prototype ability device (after his TM38).
// The player picks a party Pokemon (VAR_0x8004); it gets its hidden ability.
#include "global.h"
#include "event_data.h"
#include "party_menu.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/abilities.h"

void MpfrBlaineDeviceCheck(void);
void MpfrBlaineDeviceApply(void);

enum
{
    MPFR_DEVICE_EGG,
    MPFR_DEVICE_NO_HIDDEN,
    MPFR_DEVICE_ALREADY,
    MPFR_DEVICE_OK,
};

// VAR_RESULT: MPFR_DEVICE_*; buffers nickname (STR_VAR_1) and hidden ability name (STR_VAR_2)
void MpfrBlaineDeviceCheck(void)
{
    struct Pokemon *mon;
    enum Species species;
    enum Ability hidden;

    if (gSpecialVar_0x8004 >= PARTY_SIZE)
    {
        gSpecialVar_Result = MPFR_DEVICE_NO_HIDDEN;
        return;
    }
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        gSpecialVar_Result = MPFR_DEVICE_EGG;
        return;
    }
    species = GetMonData(mon, MON_DATA_SPECIES);
    hidden = GetSpeciesAbility(species, 2);
    GetMonNickname(mon, gStringVar1);
    if (hidden == ABILITY_NONE)
    {
        gSpecialVar_Result = MPFR_DEVICE_NO_HIDDEN;
        return;
    }
    StringCopy(gStringVar2, gAbilitiesInfo[hidden].name);
    if (GetMonData(mon, MON_DATA_ABILITY_NUM) == 2 || GetMonAbility(mon) == hidden)
        gSpecialVar_Result = MPFR_DEVICE_ALREADY;
    else
        gSpecialVar_Result = MPFR_DEVICE_OK;
}

void MpfrBlaineDeviceApply(void)
{
    u8 abilityNum = 2;

    if (gSpecialVar_0x8004 < PARTY_SIZE)
        SetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_ABILITY_NUM, &abilityNum);
}
