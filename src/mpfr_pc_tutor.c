#include "global.h"
#include "event_data.h"
#include "item.h"
#include "move.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/moves.h"

// My Perfect Fire Red (playtest Draft 2, item 17): one move tutor next to the nurse in every
// Pokemon Center. Moves unlock by badge count. The first time a move is taught it costs
// 2 Tiny Mushrooms or 1 Big Mushroom; after that the move is free for any Pokemon.
// The menu (data/scripts/mpfr_pc_tutor.inc) passes the chosen index in VAR_0x8004; indices
// match sMpfrPCTutorMoves below.

#if IS_FRLG
struct MpfrPCTutorMove
{
    u16 move;
    u16 paidFlag;
};

// The old one-off tutor flags are free now (I_REUSABLE_TMS never set them), so they are
// reused as "already paid" flags.
static const struct MpfrPCTutorMove sMpfrPCTutorMoves[] =
{
    { MOVE_SEISMIC_TOSS,  FLAG_TUTOR_SEISMIC_TOSS },  // 0 badges
    { MOVE_COUNTER,       FLAG_TUTOR_COUNTER },
    { MOVE_MIMIC,         FLAG_TUTOR_MIMIC },
    { MOVE_METRONOME,     FLAG_TUTOR_METRONOME },
    { MOVE_DREAM_EATER,   FLAG_TUTOR_DREAM_EATER },   // 1 badge
    { MOVE_HYPER_VOICE,   FLAG_TUTOR_THUNDER_WAVE },
    { MOVE_HEAL_BELL,     FLAG_TUTOR_ROCK_SLIDE },
    { MOVE_SUPERPOWER,    FLAG_TUTOR_MEGA_PUNCH },     // 3 badges
    { MOVE_IRON_TAIL,     FLAG_TUTOR_MEGA_KICK },
    { MOVE_SOFT_BOILED,   FLAG_TUTOR_SOFT_BOILED },
    { MOVE_SUCKER_PUNCH,  FLAG_TUTOR_SUBSTITUTE },     // 5 badges
    { MOVE_AQUA_TAIL,     FLAG_TUTOR_SWORDS_DANCE },
    { MOVE_EXPLOSION,     FLAG_TUTOR_EXPLOSION },
    { MOVE_DOUBLE_EDGE,   FLAG_TUTOR_DOUBLE_EDGE },    // 7 badges
    { MOVE_DRACO_METEOR,  FLAG_TUTOR_BODY_SLAM },      // after the Champion
};

// VAR_0x8004 = menu index -> VAR_0x8005 = move, gStringVar1 = move name,
// VAR_RESULT = TRUE if this move was already paid for.
void MpfrPCTutorSelect(void)
{
    u32 i = gSpecialVar_0x8004;
    if (i >= ARRAY_COUNT(sMpfrPCTutorMoves))
        i = 0;
    gSpecialVar_0x8005 = sMpfrPCTutorMoves[i].move;
    StringCopy(gStringVar1, GetMoveName(sMpfrPCTutorMoves[i].move));
    gSpecialVar_Result = FlagGet(sMpfrPCTutorMoves[i].paidFlag);
}

// VAR_RESULT = TRUE if the player has 2 Tiny Mushrooms or 1 Big Mushroom.
void MpfrPCTutorCanPay(void)
{
    gSpecialVar_Result = CheckBagHasItem(ITEM_TINY_MUSHROOM, 2) || CheckBagHasItem(ITEM_BIG_MUSHROOM, 1);
}

// Takes the fee (2 Tiny Mushrooms first, else 1 Big Mushroom) and marks the move in
// VAR_0x8004 as paid. gStringVar2 = what was paid, for the message.
void MpfrPCTutorPay(void)
{
    u32 i = gSpecialVar_0x8004;
    if (i >= ARRAY_COUNT(sMpfrPCTutorMoves))
        return;
    if (CheckBagHasItem(ITEM_TINY_MUSHROOM, 2))
    {
        RemoveBagItem(ITEM_TINY_MUSHROOM, 2);
        StringCopy(gStringVar2, COMPOUND_STRING("2 TINY MUSHROOMS"));
    }
    else
    {
        RemoveBagItem(ITEM_BIG_MUSHROOM, 1);
        StringCopy(gStringVar2, COMPOUND_STRING("a BIG MUSHROOM"));
    }
    FlagSet(sMpfrPCTutorMoves[i].paidFlag);
}
#else
void MpfrPCTutorSelect(void) {}
void MpfrPCTutorCanPay(void) {}
void MpfrPCTutorPay(void) {}
#endif
