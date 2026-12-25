// My Perfect Fire Red D70: the Fame Checker is now a Trainer Guide.
// - People: gym leaders, Elite Four and the rival once met (Fame Checker "met" flags, set by the
//   existing famechecker script calls) or beaten. Shows main type, team and counters.
// - Beaten trainers: every beaten story trainer, by place, with their Pokemon and levels.
// Uses only existing flags (trainer flags + 16 unused flags for "met") and ROM parties: no new save data.
#include "global.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "badge_scaled_trainers.h"
#include "data.h"
#include "event_data.h"
#include "fpmath.h"
#include "list_menu.h"
#include "malloc.h"
#include "pokemon.h"
#include "region_map.h"
#include "script_menu.h"
#include "string_util.h"
#include "constants/fame_checker.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"
#include "constants/items.h"
#include "item.h"
#include "menu.h"
#include "text.h"
#include "window.h"

u32 MpfrGuideEstimateExp(struct Pokemon *mon, u16 species, u8 level);

struct MpfrGuideTrainer
{
    u16 trainerId;
    u8 mapsec;
};

#include "data/mpfr_trainer_guide.h"

#define GUIDE_LIST_MAX 100 // list ids stay below MULTI_B_PRESSED (127)

struct MpfrGuidePerson
{
    const u8 *name;
    u8 fameChecker;   // FAMECHECKER_* (met flag), 0xFF = none
    u16 trainers[3];  // first entry = shown before any is beaten; the last beaten one wins
};

enum
{
    GUIDE_PERSON_RIVAL = 12,
    GUIDE_PERSON_COUNT,
};

static const struct MpfrGuidePerson sGuidePeople[GUIDE_PERSON_COUNT] =
{
    { COMPOUND_STRING("BROCK"),    FAMECHECKER_BROCK,    { TRAINER_LEADER_BROCK } },
    { COMPOUND_STRING("MISTY"),    FAMECHECKER_MISTY,    { TRAINER_LEADER_MISTY } },
    { COMPOUND_STRING("LT. SURGE"), FAMECHECKER_LTSURGE, { TRAINER_LEADER_LT_SURGE } },
    { COMPOUND_STRING("ERIKA"),    FAMECHECKER_ERIKA,    { TRAINER_LEADER_ERIKA } },
    { COMPOUND_STRING("KOGA"),     FAMECHECKER_KOGA,     { TRAINER_LEADER_KOGA } },
    { COMPOUND_STRING("SABRINA"),  FAMECHECKER_SABRINA,  { TRAINER_LEADER_SABRINA } },
    { COMPOUND_STRING("BLAINE"),   FAMECHECKER_BLAINE,   { TRAINER_LEADER_BLAINE } },
    { COMPOUND_STRING("GIOVANNI"), FAMECHECKER_GIOVANNI, { TRAINER_BOSS_GIOVANNI, TRAINER_BOSS_GIOVANNI_2, TRAINER_LEADER_GIOVANNI } },
    { COMPOUND_STRING("LORELEI"),  FAMECHECKER_LORELEI,  { TRAINER_ELITE_FOUR_LORELEI } },
    { COMPOUND_STRING("BRUNO"),    FAMECHECKER_BRUNO,    { TRAINER_ELITE_FOUR_BRUNO } },
    { COMPOUND_STRING("AGATHA"),   FAMECHECKER_AGATHA,   { TRAINER_ELITE_FOUR_AGATHA } },
    { COMPOUND_STRING("LANCE"),    FAMECHECKER_LANCE,    { TRAINER_ELITE_FOUR_LANCE } },
    [GUIDE_PERSON_RIVAL] = { NULL, 0xFF, {0} },
};

// Rival battles in story order; each row holds every starter variant.
static const u16 sRivalStages[][9] =
{
#define RIVAL_ROW(s) { TRAINER_##s##_SQUIRTLE, TRAINER_##s##_BULBASAUR, TRAINER_##s##_CHARMANDER, \
                       TRAINER_##s##_TYPHLOSION, TRAINER_##s##_MEGANIUM, TRAINER_##s##_FERALIGATR, \
                       TRAINER_##s##_BLAZIKEN, TRAINER_##s##_SCEPTILE, TRAINER_##s##_SWAMPERT }
    RIVAL_ROW(RIVAL_OAKS_LAB),
    RIVAL_ROW(RIVAL_ROUTE22_EARLY),
    RIVAL_ROW(RIVAL_CERULEAN),
    RIVAL_ROW(RIVAL_SS_ANNE),
    RIVAL_ROW(RIVAL_POKEMON_TOWER),
    RIVAL_ROW(RIVAL_SILPH),
    RIVAL_ROW(RIVAL_ROUTE22_LATE),
    RIVAL_ROW(CHAMPION_FIRST),
#undef RIVAL_ROW
};

static EWRAM_DATA u8 sGuidePlaces[GUIDE_LIST_MAX] = {0};
static EWRAM_DATA u16 sGuideTrainers[GUIDE_LIST_MAX] = {0};

static const u8 sText_Mixed[] = _("MIXED");

// MPFR note 45: Pokedex-style list. The scrolling list (script_menu.c, DYN_MULTICHOICE_CB_MPFR_GUIDE)
// calls the panel functions below; the panel on the right shows the highlighted entry.
enum { GUIDE_PANEL_PEOPLE, GUIDE_PANEL_TRAINERS };
static EWRAM_DATA u8 sGuidePanelMode = 0;
static EWRAM_DATA u8 sGuidePanelWindow = 0; // 0 = none; window id + 1

static u16 GetRivalTrainer(void)
{
    s32 stage, i;
    for (stage = ARRAY_COUNT(sRivalStages) - 1; stage >= 0; stage--)
        for (i = 0; i < 9; i++)
            if (HasTrainerBeenFought(sRivalStages[stage][i]))
                return sRivalStages[stage][i];
    return TRAINER_NONE;
}

static bool32 IsRivalTrainer(u16 trainer)
{
    u32 stage, i;
    for (stage = 0; stage < ARRAY_COUNT(sRivalStages); stage++)
        for (i = 0; i < 9; i++)
            if (sRivalStages[stage][i] == trainer)
                return TRUE;
    return FALSE;
}

// Rival entries carry a placeholder name in ROM; battles use the name the player picked.
static const u8 *GetGuideTrainerName(u16 trainer)
{
    if (IsRivalTrainer(trainer))
        return gSaveBlock1Ptr->rivalName;
    return GetTrainerNameFromId(trainer);
}

static bool32 IsPersonKnown(u32 person)
{
    u32 i;
    const struct MpfrGuidePerson *p = &sGuidePeople[person];

    if (person == GUIDE_PERSON_RIVAL)
        return GetRivalTrainer() != TRAINER_NONE;
    if (FlagGet(FLAG_MPFR_GUIDE_MET_START + p->fameChecker))
        return TRUE;
    for (i = 0; i < ARRAY_COUNT(p->trainers) && p->trainers[i] != TRAINER_NONE; i++)
        if (HasTrainerBeenFought(p->trainers[i]))
            return TRUE;
    return FALSE;
}

static u16 GetPersonTrainer(u32 person)
{
    const struct MpfrGuidePerson *p = &sGuidePeople[person];
    s32 i;
    u16 trainer;

    if (person == GUIDE_PERSON_RIVAL)
        return GetRivalTrainer();
    trainer = p->trainers[0];
    for (i = ARRAY_COUNT(p->trainers) - 1; i >= 0; i--)
    {
        if (p->trainers[i] != TRAINER_NONE && HasTrainerBeenFought(p->trainers[i]))
        {
            trainer = p->trainers[i];
            break;
        }
    }
    // after the first Hall of Fame the Elite Four use their rematch teams
    if (FlagGet(FLAG_IS_CHAMPION))
    {
        if (trainer == TRAINER_ELITE_FOUR_LORELEI) trainer = TRAINER_ELITE_FOUR_LORELEI_2;
        else if (trainer == TRAINER_ELITE_FOUR_BRUNO) trainer = TRAINER_ELITE_FOUR_BRUNO_2;
        else if (trainer == TRAINER_ELITE_FOUR_AGATHA) trainer = TRAINER_ELITE_FOUR_AGATHA_2;
        else if (trainer == TRAINER_ELITE_FOUR_LANCE) trainer = TRAINER_ELITE_FOUR_LANCE_2;
    }
    return trainer;
}

static void PushItem(const u8 *text, u32 id)
{
    struct ListMenuItem item;
    u8 *buffer = Alloc(48);
    StringCopy(buffer, text);
    item.name = buffer;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// Appends "SPECIES Lv. N" lines, two per text box page.
static u8 *AppendParty(u8 *s, u16 partyTrainer, s32 levelOffset, u32 *lines)
{
    const struct Trainer *trainer = GetTrainerStructFromId(partyTrainer);
    u32 i;
    s32 level;

    for (i = 0; i < trainer->partySize; i++)
    {
        *s++ = (*lines % 2 == 0) ? CHAR_PROMPT_CLEAR : CHAR_NEWLINE;
        (*lines)++;
        s = StringCopy(s, GetSpeciesName(trainer->party[i].species));
        level = trainer->party[i].lvl + levelOffset;
        level = max(MIN_LEVEL, min(MAX_LEVEL, level));
        s = StringCopy(s, COMPOUND_STRING("  Lv. "));
        s = ConvertIntToDecimalStringN(s, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    }
    return s;
}

// Most common type in the party; TYPE_NONE if fewer than half the team shares it.
static enum Type GetMainType(u16 partyTrainer)
{
    const struct Trainer *trainer = GetTrainerStructFromId(partyTrainer);
    u8 counts[NUMBER_OF_MON_TYPES] = {0};
    u32 i, best = TYPE_NONE;
    enum Type t1, t2;

    for (i = 0; i < trainer->partySize; i++)
    {
        t1 = GetSpeciesType(trainer->party[i].species, 0);
        t2 = GetSpeciesType(trainer->party[i].species, 1);
        counts[t1]++;
        if (t2 != t1)
            counts[t2]++;
    }
    for (i = 1; i < NUMBER_OF_MON_TYPES; i++)
        if (counts[i] > counts[best])
            best = i;
    if (counts[best] * 2 < trainer->partySize)
        return TYPE_NONE;
    return best;
}

// Attacking types that hit (def1/def2) super effectively.
static u8 *AppendCounters(u8 *s, enum Type def1, enum Type def2)
{
    u32 atk, n = 0;
    uq4_12_t mod;

    for (atk = TYPE_NORMAL; atk < NUMBER_OF_MON_TYPES; atk++)
    {
        if (atk == TYPE_MYSTERY || atk == TYPE_STELLAR)
            continue;
        mod = GetTypeModifier(atk, def1);
        if (def2 != def1)
            mod = uq4_12_multiply(mod, GetTypeModifier(atk, def2));
        if (mod <= UQ_4_12(1.0))
            continue;
        if (n == 3)
        {
            *s++ = CHAR_COMMA;
            *s++ = CHAR_PROMPT_SCROLL;
        }
        else if (n != 0)
        {
            s = StringCopy(s, COMPOUND_STRING(", "));
        }
        s = StringCopy(s, gTypesInfo[atk].name);
        n++;
    }
    return s;
}

// special: pushes the people the player knows. VAR_RESULT = how many.
void MpfrGuidePushPeople(void)
{
    u32 i, count = 0;

    sGuidePanelMode = GUIDE_PANEL_PEOPLE;

    for (i = 0; i < GUIDE_PERSON_COUNT; i++)
    {
        if (!IsPersonKnown(i))
            continue;
        if (i == GUIDE_PERSON_RIVAL)
        {
            PushItem(gSaveBlock1Ptr->rivalName, i);
        }
        else
        {
            PushItem(sGuidePeople[i].name, i);
        }
        count++;
    }
    gSpecialVar_Result = count;
}

// special: VAR_0x8004 = person -> gStringVar4
void MpfrGuideShowPerson(void)
{
    u32 person = gSpecialVar_0x8004, lines = 0;
    u16 trainer, partyTrainer;
    s32 offset = 0;
    enum Type mainType;
    const struct Trainer *party;
    u8 *s = gStringVar4;

    if (person >= GUIDE_PERSON_COUNT)
    {
        *s = EOS;
        return;
    }
    trainer = GetPersonTrainer(person);
    partyTrainer = GetBadgeScaledLeaderPartyTrainerId(trainer);
    if (partyTrainer == trainer)
        offset = GetBadgeScaledLeaderLevelOffset(trainer);
    mainType = GetMainType(partyTrainer);

    s = StringCopy(s, GetTrainerClassNameFromId(trainer));
    *s++ = CHAR_SPACE;
    s = StringCopy(s, GetGuideTrainerName(trainer));
    *s++ = CHAR_NEWLINE;
    s = StringCopy(s, COMPOUND_STRING("Type: "));
    s = StringCopy(s, mainType == TYPE_NONE ? sText_Mixed : gTypesInfo[mainType].name);
    s = AppendParty(s, partyTrainer, offset, &lines);
    *s++ = CHAR_PROMPT_CLEAR;
    if (mainType != TYPE_NONE)
    {
        s = StringCopy(s, COMPOUND_STRING("Counters vs "));
        s = StringCopy(s, gTypesInfo[mainType].name);
        s = StringCopy(s, COMPOUND_STRING(":"));
        *s++ = CHAR_NEWLINE;
        s = AppendCounters(s, mainType, mainType);
    }
    else
    {
        // mixed team: counters for the ace (last Pokemon)
        party = GetTrainerStructFromId(partyTrainer);
        s = StringCopy(s, COMPOUND_STRING("Counters vs "));
        s = StringCopy(s, GetSpeciesName(party->party[party->partySize - 1].species));
        s = StringCopy(s, COMPOUND_STRING(":"));
        *s++ = CHAR_NEWLINE;
        s = AppendCounters(s, GetSpeciesType(party->party[party->partySize - 1].species, 0),
                              GetSpeciesType(party->party[party->partySize - 1].species, 1));
    }
    *s = EOS;
}

// special: pushes every place with a beaten trainer. VAR_RESULT = how many.
void MpfrGuidePushPlaces(void)
{
    u32 i, count = 0, lastMapsec = MAPSEC_NONE;
    u8 name[32];

    for (i = 0; i < ARRAY_COUNT(sMpfrGuideTrainers) && count < GUIDE_LIST_MAX; i++)
    {
        if (sMpfrGuideTrainers[i].mapsec == lastMapsec || !HasTrainerBeenFought(sMpfrGuideTrainers[i].trainerId))
            continue;
        lastMapsec = sMpfrGuideTrainers[i].mapsec;
        GetMapName(name, lastMapsec, 0);
        sGuidePlaces[count] = lastMapsec;
        PushItem(name, count);
        count++;
    }
    gSpecialVar_Result = count;
}

// special: VAR_0x8004 = place list index -> pushes its beaten trainers. VAR_RESULT = how many.
void MpfrGuidePushTrainers(void)
{
    u32 i, count = 0;
    u8 mapsec;
    u8 name[48];

    sGuidePanelMode = GUIDE_PANEL_TRAINERS;

    if (gSpecialVar_0x8004 >= GUIDE_LIST_MAX)
    {
        gSpecialVar_Result = 0;
        return;
    }
    mapsec = sGuidePlaces[gSpecialVar_0x8004];
    for (i = 0; i < ARRAY_COUNT(sMpfrGuideTrainers) && count < GUIDE_LIST_MAX; i++)
    {
        if (sMpfrGuideTrainers[i].mapsec != mapsec || !HasTrainerBeenFought(sMpfrGuideTrainers[i].trainerId))
            continue;
        StringCopy(name, GetGuideTrainerName(sMpfrGuideTrainers[i].trainerId));
        sGuideTrainers[count] = sMpfrGuideTrainers[i].trainerId;
        PushItem(name, count);
        count++;
    }
    gSpecialVar_Result = count;
}

// MPFR playtest (Draft 2): prize money (same formula as the battle; Amulet Coin doubles it)
// and the EXP the current lead would get for beating the whole team alone.
static u32 GetGuidePrizeMoney(u16 trainer)
{
    const struct Trainer *data = GetTrainerStructFromId(trainer);
    u32 money, classMoney;

    classMoney = gTrainerClasses[data->trainerClass].money ?: 5;
    money = 4 * data->party[data->partySize - 1].lvl * classMoney;
    if (data->battleType == TRAINER_BATTLE_TYPE_DOUBLES)
        money *= 2;
    if (GetItemHoldEffect(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM)) == HOLD_EFFECT_DOUBLE_PRIZE)
        money *= 2; // the lead's Amulet Coin
    return money;
}

// First non-egg party Pokemon, or NULL.
static struct Pokemon *GetGuideLead(void)
{
    u32 i;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
         && !GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            return &gParties[B_TRAINER_PLAYER][i];
    }
    return NULL;
}

// EXP the lead would get for beating the whole team alone.
static u32 GetGuideLeadExp(struct Pokemon *lead, u16 trainer, s32 levelOffset)
{
    const struct Trainer *data = GetTrainerStructFromId(trainer);
    u32 i, exp = 0;
    s32 level;

    for (i = 0; i < data->partySize; i++)
    {
        level = max(MIN_LEVEL, min(MAX_LEVEL, data->party[i].lvl + levelOffset));
        exp += MpfrGuideEstimateExp(lead, data->party[i].species, level);
    }
    return exp;
}

static u8 *AppendPrizeAndExp(u8 *s, u16 trainer)
{
    struct Pokemon *lead = GetGuideLead();

    *s++ = CHAR_PROMPT_CLEAR;
    s = StringCopy(s, COMPOUND_STRING("Prize money: ¥"));
    s = ConvertIntToDecimalStringN(s, GetGuidePrizeMoney(trainer), STR_CONV_MODE_LEFT_ALIGN, 7);
    if (lead == NULL)
        return s;
    *s++ = CHAR_NEWLINE;
    s = StringCopy(s, COMPOUND_STRING("EXP for "));
    s = StringCopy(s, GetSpeciesName(GetMonData(lead, MON_DATA_SPECIES)));
    s = StringCopy(s, COMPOUND_STRING(": "));
    s = ConvertIntToDecimalStringN(s, GetGuideLeadExp(lead, trainer, 0), STR_CONV_MODE_LEFT_ALIGN, 7);
    return s;
}

// special: VAR_0x8004 = trainer list index -> gStringVar4
void MpfrGuideShowTrainer(void)
{
    u16 trainer;
    u32 lines = 1; // first Pokemon shares the page with the name
    u8 *s = gStringVar4;

    if (gSpecialVar_0x8004 >= GUIDE_LIST_MAX)
    {
        *s = EOS;
        return;
    }
    trainer = sGuideTrainers[gSpecialVar_0x8004];
    s = StringCopy(s, GetTrainerClassNameFromId(trainer));
    *s++ = CHAR_SPACE;
    s = StringCopy(s, GetGuideTrainerName(trainer));
    s = AppendParty(s, trainer, 0, &lines);
    s = AppendPrizeAndExp(s, trainer);
    *s = EOS;
}

// ---- MPFR note 45: details panel beside the scrolling list ----
#define GUIDE_PANEL_LEFT   15
#define GUIDE_PANEL_TOP    1
#define GUIDE_PANEL_WIDTH  14
#define GUIDE_PANEL_HEIGHT 17
#define GUIDE_PANEL_BASE   0x220 // BG0 tiles after the window frames; the list uses 0x64+
#define GUIDE_LINE_H       12
#define PANEL_WIN          (sGuidePanelWindow - 1)

static void PanelPrint(u32 *y, const u8 *str)
{
    AddTextPrinterParameterized(PANEL_WIN, FONT_SMALL, str, 2, *y, TEXT_SKIP_DRAW, NULL);
    *y += GUIDE_LINE_H;
}

static void PanelPrintParty(u32 *y, u16 partyTrainer, s32 levelOffset)
{
    const struct Trainer *trainer = GetTrainerStructFromId(partyTrainer);
    u8 buf[40], *s;
    u32 i;
    s32 level;

    for (i = 0; i < trainer->partySize; i++)
    {
        s = StringCopy(buf, GetSpeciesName(trainer->party[i].species));
        level = max(MIN_LEVEL, min(MAX_LEVEL, trainer->party[i].lvl + levelOffset));
        AddTextPrinterParameterized(PANEL_WIN, FONT_SMALL, buf, 2, *y, TEXT_SKIP_DRAW, NULL);
        s = StringCopy(buf, COMPOUND_STRING("Lv. "));
        ConvertIntToDecimalStringN(s, level, STR_CONV_MODE_LEFT_ALIGN, 3);
        AddTextPrinterParameterized(PANEL_WIN, FONT_SMALL, buf, 80, *y, TEXT_SKIP_DRAW, NULL);
        *y += GUIDE_LINE_H;
    }
}

static void PanelPrintPrizeAndExp(u32 *y, u16 trainer, s32 levelOffset)
{
    struct Pokemon *lead = GetGuideLead();
    u8 buf[40], *s;

    s = StringCopy(buf, COMPOUND_STRING("Prize: ¥"));
    ConvertIntToDecimalStringN(s, GetGuidePrizeMoney(trainer), STR_CONV_MODE_LEFT_ALIGN, 7);
    PanelPrint(y, buf);
    if (lead == NULL)
        return;
    s = StringCopy(buf, COMPOUND_STRING("EXP for lead: "));
    ConvertIntToDecimalStringN(s, GetGuideLeadExp(lead, trainer, levelOffset), STR_CONV_MODE_LEFT_ALIGN, 7);
    PanelPrint(y, buf);
}

static void PanelPrintPerson(u32 person)
{
    u16 trainer, partyTrainer;
    s32 offset = 0;
    enum Type mainType;
    u32 y = 1;
    u8 buf[40], *s;

    if (person >= GUIDE_PERSON_COUNT)
        return;
    trainer = GetPersonTrainer(person);
    partyTrainer = GetBadgeScaledLeaderPartyTrainerId(trainer);
    if (partyTrainer == trainer)
        offset = GetBadgeScaledLeaderLevelOffset(trainer);
    mainType = GetMainType(partyTrainer);

    PanelPrint(&y, GetTrainerClassNameFromId(trainer));
    PanelPrint(&y, GetGuideTrainerName(trainer));
    s = StringCopy(buf, COMPOUND_STRING("Type: "));
    StringCopy(s, mainType == TYPE_NONE ? sText_Mixed : gTypesInfo[mainType].name);
    PanelPrint(&y, buf);
    PanelPrintParty(&y, partyTrainer, offset);
    PanelPrintPrizeAndExp(&y, partyTrainer, offset);
}

static void PanelPrintTrainer(u32 index)
{
    u16 trainer;
    u32 y = 1;

    if (index >= GUIDE_LIST_MAX)
        return;
    trainer = sGuideTrainers[index];
    PanelPrint(&y, GetTrainerClassNameFromId(trainer));
    PanelPrint(&y, GetGuideTrainerName(trainer));
    y += 4;
    PanelPrintParty(&y, trainer, 0);
    y += 4;
    PanelPrintPrizeAndExp(&y, trainer, 0);
}

void MpfrGuidePanel_Init(void)
{
    struct WindowTemplate template = CreateWindowTemplate(0, GUIDE_PANEL_LEFT, GUIDE_PANEL_TOP,
        GUIDE_PANEL_WIDTH, GUIDE_PANEL_HEIGHT, 15, GUIDE_PANEL_BASE);
    u8 win = AddWindow(&template);
    if (win == WINDOW_NONE)
    {
        sGuidePanelWindow = 0;
        return;
    }
    sGuidePanelWindow = win + 1;
    SetStandardWindowBorderStyle(win, FALSE);
    FillWindowPixelBuffer(win, PIXEL_FILL(1));
    CopyWindowToVram(win, COPYWIN_FULL);
}

void MpfrGuidePanel_Show(u32 id)
{
    if (sGuidePanelWindow == 0)
        return;
    FillWindowPixelBuffer(PANEL_WIN, PIXEL_FILL(1));
    if (sGuidePanelMode == GUIDE_PANEL_PEOPLE)
        PanelPrintPerson(id);
    else
        PanelPrintTrainer(id);
    CopyWindowToVram(PANEL_WIN, COPYWIN_GFX);
}

void MpfrGuidePanel_Destroy(void)
{
    if (sGuidePanelWindow == 0)
        return;
    ClearStdWindowAndFrame(PANEL_WIN, TRUE);
    RemoveWindow(PANEL_WIN);
    sGuidePanelWindow = 0;
}
