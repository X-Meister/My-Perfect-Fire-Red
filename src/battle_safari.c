#include "global.h"
#include "battle.h"
#include "battle_scripts.h"
#include "safari_zone.h"
#include "sound.h"

#include "constants/songs.h"

static const u8 *const sSafariControllerMenuString[] = {
    [SAFARI_ACTIONS_RSE] = gText_SafariZoneMenu,
    [SAFARI_ACTIONS_FRLG] = gText_SafariZoneMenuFrlg,
};

const u8 *GetSafariControllerMenu(void)
{
    return sSafariControllerMenuString[GetSafariActions()];
}

static const u8 sSafariControllerActions[][4] = {
    [SAFARI_ACTIONS_RSE] = {
        B_ACTION_SAFARI_BALL,
        B_ACTION_SAFARI_POKEBLOCK,
        B_ACTION_SAFARI_GO_NEAR,
        B_ACTION_SAFARI_RUN,
    },
    [SAFARI_ACTIONS_FRLG] = {
        B_ACTION_SAFARI_BALL,
        B_ACTION_SAFARI_BAIT,
        B_ACTION_SAFARI_ROCK,
        B_ACTION_SAFARI_RUN,
    }
};

const u8 *GetSafariControllerActions(void)
{
    return sSafariControllerActions[GetSafariActions()];
}

u32 GetInitialSafariCatchFactor(void)
{
    return gSpeciesInfo[GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES)].catchRate * 100 / 1275;
}

static const u8 sPkblToEscapeFactor[][3] = {
    {
        [B_MSG_MON_CURIOUS]    = 0,
        [B_MSG_MON_ENTHRALLED] = 0,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 3,
        [B_MSG_MON_ENTHRALLED] = 5,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 2,
        [B_MSG_MON_ENTHRALLED] = 3,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 1,
        [B_MSG_MON_ENTHRALLED] = 2,
        [B_MSG_MON_IGNORED]    = 0
    },{
        [B_MSG_MON_CURIOUS]    = 1,
        [B_MSG_MON_ENTHRALLED] = 1,
        [B_MSG_MON_IGNORED]    = 0
    }
};
// MPFR D44 Safari tuning (tune after playtest)
#define MPFR_SAFARI_BAIT_TURNS 3
#define MPFR_SAFARI_ROCK_TURNS 2
#define MPFR_SAFARI_FLEE_COMMON 4
#define MPFR_SAFARI_FLEE_RARE 12
#define MPFR_SAFARI_RARE_CATCH_RATE 45

static const u8 sGoNearCounterToCatchFactor[] = {4, 3, 2, 1};
static const u8 sGoNearCounterToEscapeFactor[] = {4, 4, 4, 4};

#define safariBaitThrowCounter safariPkblThrowCounter
#define safariRockThrowCounter safariGoNearCounter

// B_ACTION_SAFARI_WATCH_CAREFULLY
void HandleAction_WatchesCarefully(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_MON_WATCHING;
    gBattleStruct->safariEscapeFactor = 0; // MPFR D44: "rock stopped its meal" lasts one turn
    if (GetSafariActions() == SAFARI_ACTIONS_FRLG)
    {
        if (gBattleStruct->safariRockThrowCounter > 0)
        {
            if (--gBattleStruct->safariRockThrowCounter > 0)
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_MON_ANGRY;
            else
                gBattleStruct->safariCatchFactor = GetInitialSafariCatchFactor();
        }
        else if (gBattleStruct->safariBaitThrowCounter > 0)
        {
            if (--gBattleStruct->safariBaitThrowCounter > 0)
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_MON_EATING;
        }
        gBattlescriptCurrInstr = gBattlescriptsForSafariActions[0];
    }
    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[0];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_BALL
void HandleAction_SafariZoneBallThrow(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    DecrementSafariBalls();
    gLastUsedItem = ITEM_SAFARI_BALL;
    gBattlescriptCurrInstr = BattleScript_SafariBallThrow;
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_POKEBLOCK
void HandleAction_ThrowPokeblock(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleCommunication[MULTISTRING_CHOOSER] = gBattleResources->bufferB[gBattlerAttacker][1] - 1;
    gLastUsedItem = gBattleResources->bufferB[gBattlerAttacker][2];

    if (gBattleResults.pokeblockThrows < 255)
        gBattleResults.pokeblockThrows++;
    if (gBattleStruct->safariPkblThrowCounter < 3)
        gBattleStruct->safariPkblThrowCounter++;
    if (gBattleStruct->safariEscapeFactor > 1)
    {
        // If safariEscapeFactor becomes 0, it will stay at 0 instead of jumping back to 1 if it was negative
        // This behavior is crucial to many safari catching strategies developed for RSE over the years and
        // should not be modified by Expansion maintainers
        if (gBattleStruct->safariEscapeFactor < sPkblToEscapeFactor[gBattleStruct->safariPkblThrowCounter][gBattleCommunication[MULTISTRING_CHOOSER]])
            gBattleStruct->safariEscapeFactor = 1;
        else
            gBattleStruct->safariEscapeFactor -= sPkblToEscapeFactor[gBattleStruct->safariPkblThrowCounter][gBattleCommunication[MULTISTRING_CHOOSER]];
    }

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[2];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_GO_NEAR
void HandleAction_GoNear(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleStruct->safariCatchFactor += sGoNearCounterToCatchFactor[gBattleStruct->safariGoNearCounter];
    if (gBattleStruct->safariCatchFactor > 20)
        gBattleStruct->safariCatchFactor = 20;

    gBattleStruct->safariEscapeFactor += sGoNearCounterToEscapeFactor[gBattleStruct->safariGoNearCounter];
    if (gBattleStruct->safariEscapeFactor > 20)
        gBattleStruct->safariEscapeFactor = 20;

    if (gBattleStruct->safariGoNearCounter < 3)
    {
        gBattleStruct->safariGoNearCounter++;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CREPT_CLOSER;
    }
    else
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CANT_GET_CLOSER;
    }
    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[1];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_BAIT
void HandleAction_ThrowBait(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    // MPFR D44: eats for exactly MPFR_SAFARI_BAIT_TURNS turns, can't run meanwhile, catch odds unchanged
    gBattleStruct->safariBaitThrowCounter = MPFR_SAFARI_BAIT_TURNS + 1; // +1: this turn's reaction counts down once
    gBattleStruct->safariRockThrowCounter = 0;
    gBattleStruct->safariCatchFactor = GetInitialSafariCatchFactor();

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[5];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_ROCK
void HandleAction_ThrowRock(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    // MPFR D44: angry for exactly MPFR_SAFARI_ROCK_TURNS turns with double catch odds.
    // Hitting a Pokemon that is eating stops its meal, but it doesn't run that turn.
    if (gBattleStruct->safariBaitThrowCounter > 0)
        gBattleStruct->safariEscapeFactor = 1;
    gBattleStruct->safariRockThrowCounter = MPFR_SAFARI_ROCK_TURNS + 1;
    gBattleStruct->safariBaitThrowCounter = 0;
    gBattleStruct->safariCatchFactor = GetInitialSafariCatchFactor() * 2;

    if (gBattleStruct->safariCatchFactor > 20)
        gBattleStruct->safariCatchFactor = 20;

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[4];

    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

// B_ACTION_SAFARI_RUN
void HandleAction_SafariZoneRun(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    PlaySE(SE_FLEE);
    gCurrentTurnActionNumber = gBattlersCount;
    gBattleOutcome = B_OUTCOME_RAN;
}

// MPFR D44: can the Safari Pokemon run this turn? (checked when its run action happens,
// so bait or a rock thrown earlier in the same turn counts)
bool32 MpfrSafariBlocksFlee(void)
{
    return gBattleStruct->safariBaitThrowCounter > 1 || gBattleStruct->safariEscapeFactor != 0; // 1 = last bite, already done
}

// MPFR D44: chance (percent) that a Safari Pokemon tries to run each turn. Rare = base catch rate 45 or lower.
u32 MpfrSafariFleePercent(void)
{
    u32 species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
    return gSpeciesInfo[species].catchRate <= MPFR_SAFARI_RARE_CATCH_RATE ? MPFR_SAFARI_FLEE_RARE : MPFR_SAFARI_FLEE_COMMON;
}

#undef safariBaitThrowCounter
#undef safariRockThrowCounter
