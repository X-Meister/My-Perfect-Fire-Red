#include "global.h"
#include "mpfr_nuzlocke.h"
#include "badge_scaled_trainers.h"
#include "new_game.h"
#include "text.h"
#include "battle.h"
#include "event_data.h"
#include "event_scripts.h"
#include "item.h"
#include "fieldmap.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "script.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/item_effects.h"
#include "constants/region_map_sections.h"

// See include/mpfr_nuzlocke.h for the rule list.

enum
{
    PENDING_NONE,
    PENDING_FALLEN,
    PENDING_RUN_OVER,
};

static EWRAM_DATA bool8 sStandardWildBattle = FALSE;   // battle started from grass/water/cave/Safari (counts for the area)
static EWRAM_DATA bool8 sEncounterConsumes = FALSE;    // this battle uses up the area's encounter when it ends
static EWRAM_DATA u8 sDupeAtStart[2] = {0};            // per wild slot: family already owned when the battle began
static EWRAM_DATA bool8 sExemptWhiteOut = FALSE;
static EWRAM_DATA bool8 sAutosavePending = FALSE;
static EWRAM_DATA u8 sPendingKind = PENDING_NONE;
static EWRAM_DATA u8 sFallenCount = 0;
static EWRAM_DATA u8 sFallenNicks[PARTY_SIZE][POKEMON_NAME_LENGTH + 1] = {0};

static const u8 sText_FallenBox[] = _("FALLEN");

bool32 MpfrNuzlockeActive(void)
{
#ifdef FLAG_MPFR_HARD_MODE
    return FlagGet(FLAG_MPFR_HARD_MODE) && !FlagGet(FLAG_SYS_GAME_CLEAR) && !FlagGet(FLAG_MPFR_RUN_OVER);
#else
    return FALSE;
#endif
}

// Level cap = the ace of the next Gym Leader (badge-scaled ladder), Champion's ace after 8 badges.
u32 MpfrNuzlockeLevelCap(void)
{
    u32 badges = CountPlayerBadges();
    if (badges >= NUM_BADGES)
        return 66;
    return MpfrGymAceLevelForSlot(badges);
}

void MpfrNuzlockeInitNewGame(void)
{
#ifdef FLAG_MPFR_HARD_MODE
    if (gMpfrNewGameHardMode)
    {
        FlagSet(FLAG_MPFR_HARD_MODE);
        StringCopy(GetBoxNamePtr(MPFR_NUZLOCKE_BOX), sText_FallenBox);
    }
#endif
    sStandardWildBattle = FALSE;
    sEncounterConsumes = FALSE;
    sExemptWhiteOut = FALSE;
    sAutosavePending = FALSE;
    sPendingKind = PENDING_NONE;
    sFallenCount = 0;
}

// ---- first encounter per area ----

static u32 CurrentArea(void)
{
    u32 mapsec = gMapHeader.regionMapSectionId;
    if (mapsec >= MAPSEC_COUNT)
        mapsec = MAPSEC_COUNT - 1;
    return mapsec;
}

static bool32 AreaUsed(void)
{
    u32 a = CurrentArea();
    return (gSaveBlock3Ptr->mpfrNuzEncounterUsed[a / 8] >> (a % 8)) & 1;
}

static void MarkAreaUsed(void)
{
    u32 a = CurrentArea();
    gSaveBlock3Ptr->mpfrNuzEncounterUsed[a / 8] |= 1 << (a % 8);
}

static enum Species FamilyRoot(enum Species species)
{
    u32 guard;
    for (guard = 0; guard < 4; guard++)
    {
        enum Species pre = GetSpeciesPreEvolution(species);
        if (pre == SPECIES_NONE)
            break;
        species = pre;
    }
    return species;
}

static bool32 FamilyCaughtFrom(enum Species species, u32 depth)
{
    const struct Evolution *evos;
    u32 i;

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        return TRUE;
    if (depth >= 4)
        return FALSE;
    evos = GetSpeciesEvolutions(species);
    if (evos == NULL)
        return FALSE;
    for (i = 0; evos[i].method != EVOLUTIONS_END; i++)
    {
        enum Species target = SanitizeSpeciesId(evos[i].targetSpecies);
        if (target != SPECIES_NONE && target != species && FamilyCaughtFrom(target, depth + 1))
            return TRUE;
    }
    return FALSE;
}

static bool32 FamilyAlreadyOwned(enum Species species)
{
    return FamilyCaughtFrom(FamilyRoot(species), 0);
}

// Called when a grass/water/cave/Safari battle starts (wild party already created).
void MpfrNuzlockeOnWildBattleStart(void)
{
    u32 i;
    bool32 anyNew = FALSE;

    sStandardWildBattle = TRUE;
    sEncounterConsumes = FALSE;
    sDupeAtStart[0] = sDupeAtStart[1] = FALSE;
    if (!MpfrNuzlockeActive())
        return;

    for (i = 0; i < 2; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_OPPONENT_A][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        sDupeAtStart[i] = FamilyAlreadyOwned(species);
        if (!sDupeAtStart[i])
            anyNew = TRUE;
    }
    if (!AreaUsed() && anyNew)
        sEncounterConsumes = TRUE;
}

u32 MpfrNuzlockeBallBlockReason(u32 battler)
{
    u32 slot;
    struct Pokemon *mon;

    if (!MpfrNuzlockeActive() || !sStandardWildBattle)
        return 0;
    slot = gBattlerPartyIndexes[battler];
    if (slot > 1)
        slot = 0;
    mon = &gParties[B_TRAINER_OPPONENT_A][slot];
    if (IsMonShiny(mon))
        return 0;
    if (AreaUsed())
        return 1;
    if (sDupeAtStart[slot])
        return 2;
    return 0;
}

bool32 MpfrNuzlockeAnyCatchAllowed(void)
{
    u32 i;
    if (!MpfrNuzlockeActive() || !sStandardWildBattle)
        return TRUE;
    for (i = 0; i < gBattlersCount; i++)
    {
        if (IsOnPlayerSide(i) || !IsBattlerAlive(i))
            continue;
        if (MpfrNuzlockeBallBlockReason(i) == 0)
            return TRUE;
    }
    return FALSE;
}

// ---- fainted = fallen ----

static void MoveFaintedToFallenBox(void)
{
    u32 i, pos;
    bool32 moved = FALSE;

    sFallenCount = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (!GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES) || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        if (GetMonData(mon, MON_DATA_HP) != 0)
            continue;

        GetMonData(mon, MON_DATA_NICKNAME, sFallenNicks[sFallenCount]);
        sFallenNicks[sFallenCount][POKEMON_NAME_LENGTH] = EOS;
        sFallenCount++;

        for (pos = 0; pos < IN_BOX_COUNT; pos++)
        {
            struct BoxPokemon *slot = GetBoxedMonPtr(MPFR_NUZLOCKE_BOX, pos);
            if (GetBoxMonData(slot, MON_DATA_SPECIES) == SPECIES_NONE)
            {
                CopyMon(slot, &mon->box, sizeof(mon->box));
                break;
            }
        }
        // Box full: the Pokemon is released instead (30 deaths in one run is already over).
        ZeroMonData(mon);
        moved = TRUE;
    }
    if (moved)
    {
        CompactPartySlots();
        CalculatePlayerPartyCount();
        sPendingKind = PENDING_FALLEN;
    }
}

// Called from the battle-end callbacks that return to the field (not on a whiteout).
void MpfrNuzlockeOnBattleEnd(void)
{
    bool32 wasStandardWild = sStandardWildBattle;
    bool32 consumes = sEncounterConsumes;

    sStandardWildBattle = FALSE;
    sEncounterConsumes = FALSE;
    if (!MpfrNuzlockeActive())
        return;

    if (wasStandardWild && consumes)
        MarkAreaUsed();
    if (CountPartyAliveNonEggMonsExcept(PARTY_SIZE) > 0)
        MoveFaintedToFallenBox();
    sAutosavePending = TRUE;
}

void MpfrNuzlockeExemptNextWhiteOut(void)
{
    sExemptWhiteOut = TRUE;
}

// Called from DoWhiteOut(): every usable Pokemon fainted, so the run is over.
void MpfrNuzlockeOnWhiteOut(void)
{
    bool32 exempt = sExemptWhiteOut;

    sExemptWhiteOut = FALSE;
    sStandardWildBattle = FALSE;
    sEncounterConsumes = FALSE;
    if (exempt || !MpfrNuzlockeActive())
        return;
#ifdef FLAG_MPFR_RUN_OVER
    FlagSet(FLAG_MPFR_RUN_OVER);
#endif
    sPendingKind = PENDING_RUN_OVER;
    sAutosavePending = TRUE;
}

// ---- PC box lock ----

bool32 MpfrNuzlockeBoxLocked(u32 boxId)
{
    return boxId == MPFR_NUZLOCKE_BOX && MpfrNuzlockeActive();
}

// ---- items ----

bool32 MpfrNuzlockeIsReviveItem(u32 itemId)
{
    const u8 *effect = GetItemEffect(itemId);
    if (effect == NULL)
        return FALSE;
    return (effect[4] & ITEM4_REVIVE) != 0;
}

// ---- after-battle field script (fallen message / run over message / autosave) ----

bool32 MpfrNuzlockeStartPendingScript(void)
{
    if (sPendingKind == PENDING_NONE && !sAutosavePending)
        return FALSE;
    if (ScriptContext_IsEnabled())
        return FALSE;
    ScriptContext_SetupScript(MPFR_EventScript_NuzlockeAfterBattle);
    return TRUE;
}

void MpfrNuzlockePendingKind(void)
{
    gSpecialVar_Result = sPendingKind;
    sPendingKind = PENDING_NONE;
}

static const u8 sText_Fell1[] = _("{STR_VAR_1} fell in battle and was\nlaid to rest in the FALLEN BOX.");
static const u8 sText_FellMany[] = _("{STR_VAR_1} fell in battle\nand were laid to rest in the\lFALLEN BOX.");
static const u8 sText_And[] = _(" and ");
static const u8 sText_Comma[] = _(", ");

void MpfrNuzlockeBufferFallen(void)
{
    u32 i;
    u8 *p = gStringVar1;

    if (sFallenCount == 0)
    {
        StringCopy(gStringVar4, sText_Fell1);
        return;
    }
    for (i = 0; i < sFallenCount; i++)
    {
        if (i > 0)
            p = StringCopy(p, (i == sFallenCount - 1) ? sText_And : sText_Comma);
        p = StringCopy(p, sFallenNicks[i]);
    }
    StringExpandPlaceholders(gStringVar4, sFallenCount == 1 ? sText_Fell1 : sText_FellMany);
    sFallenCount = 0;
}

void MpfrNuzlockeAutosave(void)
{
    if (!sAutosavePending)
        return;
    sAutosavePending = FALSE;
    if (gDifferentSaveFile == TRUE)
    {
        TrySavingData(SAVE_OVERWRITE_DIFFERENT_FILE);
        gDifferentSaveFile = FALSE;
    }
    else
    {
        TrySavingData(SAVE_NORMAL);
    }
}
