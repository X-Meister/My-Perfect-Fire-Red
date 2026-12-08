// My Perfect Fire Red: Battle Tower helpers.
#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/battle_frontier.h"
#include "constants/battle_frontier_trainers.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "battle_frontier.h"
#include "data.h"
#include "constants/flags.h"

#include "data/mpfr_tower_mons.h"

// Lv. 50 bracket uses modern flat rules (user 2026-12-07): every entered Pokemon,
// higher or lower, battles at exactly Lv. 50. The real party is restored by
// LoadPlayerParty when the challenge ends, so this never changes the player's mons.
void MpfrScaleTowerPartyTo50(void)
{
    u32 i;

    if (VarGet(VAR_FRONTIER_FACILITY) != FRONTIER_FACILITY_TOWER
     || gSaveBlock2Ptr->frontier.lvlMode != FRONTIER_LVL_50)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        u32 exp;

        if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        exp = gExperienceTables[gSpeciesInfo[species].growthRate][FRONTIER_MAX_LEVEL_50];
        SetMonData(mon, MON_DATA_EXP, &exp);
        CalculateMonStats(mon);
    }
}

// Normal / Super tiers (Battle Subway / Battle Tree idea, user 2026-12-07).
// One streak per mode and level: battles 1-21 are the Normal tier, 22+ the Super tier.
// Clearing battle 21 unlocks Super for that mode; later challenges may start at battle 22.
#define MPFR_TOWER_NORMAL_BATTLES 21

static u32 MpfrTowerSuperFlag(void)
{
    switch (VarGet(VAR_FRONTIER_BATTLE_MODE))
    {
    case FRONTIER_MODE_SINGLES:     return FLAG_MPFR_TOWER_SUPER_SINGLES;
    case FRONTIER_MODE_DOUBLES:     return FLAG_MPFR_TOWER_SUPER_DOUBLES;
    default:                        return FLAG_MPFR_TOWER_SUPER_MULTIS;
    }
}

static u16 *MpfrTowerStreakPtr(void)
{
    u32 mode = VarGet(VAR_FRONTIER_BATTLE_MODE);
    if (mode >= 4)
        mode = FRONTIER_MODE_SINGLES;
    return &gSaveBlock2Ptr->frontier.towerWinStreaks[mode][gSaveBlock2Ptr->frontier.lvlMode];
}

void MpfrTowerOfferSuper(void)
{
    gSpecialVar_Result = FlagGet(MpfrTowerSuperFlag()) && *MpfrTowerStreakPtr() < MPFR_TOWER_NORMAL_BATTLES;
}

void MpfrTowerStartSuper(void)
{
    u16 *streak = MpfrTowerStreakPtr();
    if (*streak < MPFR_TOWER_NORMAL_BATTLES)
        *streak = MPFR_TOWER_NORMAL_BATTLES;
}

// VAR_RESULT = TRUE when this call unlocked Super for the first time.
void MpfrTowerCheckSuperUnlock(void)
{
    u32 flag = MpfrTowerSuperFlag();
    gSpecialVar_Result = FALSE;
    if (*MpfrTowerStreakPtr() >= MPFR_TOWER_NORMAL_BATTLES && !FlagGet(flag))
    {
        FlagSet(flag);
        gSpecialVar_Result = TRUE;
    }
}

// ---------------------------------------------------------------------------
// Battle Legends (Tower Singles bosses, user 2026-12-07): Blue at battle 21
// (end of NORMAL tier), Red at battle 49 (Super) and every 28 battles after.
// They reuse Emerald's Frontier Brain slot: silver symbol = Blue, gold = Red.
// ---------------------------------------------------------------------------
#include "random.h"
#include "trainer_util.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/trainers.h"
#include "constants/event_objects.h"

struct MpfrBossMon
{
    u16 species;
    u16 item;
    u16 ability; // ABILITY_NONE = species default
    u8 nature;
    u8 zeroAtkIv;
    u8 evs[NUM_STATS]; // HP, Atk, Def, Spe, SpA, SpD
    u16 moves[MAX_MON_MOVES];
};

// Blue: user-authored 2026-12-07, fixed 3 in lead order (Singles).
static const struct MpfrBossMon sMpfrBlueMons[] =
{
    {SPECIES_PIDGEOT,   ITEM_PIDGEOTITE,   ABILITY_NONE,        NATURE_TIMID,   TRUE,  {0, 0, 4, 252, 252, 0},   {MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_U_TURN, MOVE_ROOST}},
    {SPECIES_ALAKAZAM,  ITEM_LIFE_ORB,     ABILITY_MAGIC_GUARD, NATURE_TIMID,   TRUE,  {0, 0, 4, 252, 252, 0},   {MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT}},
    {SPECIES_RHYPERIOR, ITEM_LEFTOVERS,    ABILITY_SOLID_ROCK,  NATURE_ADAMANT, FALSE, {252, 252, 0, 0, 0, 4},   {MOVE_STEALTH_ROCK, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_ICE_PUNCH}},
};

// Red: user-authored 2026-12-07 (Singles, 3 Pokemon, lead order).
static const struct MpfrBossMon sMpfrRedMons[] =
{
    {SPECIES_PIKACHU,   ITEM_LIGHT_BALL,   ABILITY_STATIC,    NATURE_JOLLY,   FALSE, {4, 252, 0, 252, 0, 0},   {MOVE_VOLT_TACKLE, MOVE_EXTREME_SPEED, MOVE_KNOCK_OFF, MOVE_FAKE_OUT}},
    {SPECIES_BLASTOISE, ITEM_WHITE_HERB,   ABILITY_TORRENT,   NATURE_MODEST,  TRUE,  {4, 0, 0, 252, 252, 0},   {MOVE_SHELL_SMASH, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_DARK_PULSE}},
    {SPECIES_SNORLAX,   ITEM_LEFTOVERS,    ABILITY_THICK_FAT, NATURE_CAREFUL, FALSE, {252, 0, 4, 0, 0, 252},   {MOVE_CURSE, MOVE_BODY_SLAM, MOVE_REST, MOVE_SLEEP_TALK}},
};

// Cynthia (Doubles): user-authored 2026-12-07. Normal = battle 21.
static const struct MpfrBossMon sMpfrCynthiaNormalMons[] =
{
    {SPECIES_GARCHOMP,  ITEM_LIFE_ORB,     ABILITY_ROUGH_SKIN,   NATURE_JOLLY, FALSE, {4, 252, 0, 252, 0, 0},     {MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_PROTECT}},
    {SPECIES_TOGEKISS,  ITEM_SITRUS_BERRY, ABILITY_SERENE_GRACE, NATURE_BOLD,  TRUE,  {252, 0, 156, 0, 0, 100},   {MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_FOLLOW_ME, MOVE_HELPING_HAND}},
    {SPECIES_MILOTIC,   ITEM_LEFTOVERS,    ABILITY_COMPETITIVE,  NATURE_BOLD,  TRUE,  {252, 0, 156, 0, 100, 0},   {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_PROTECT}},
    {SPECIES_LUCARIO,   ITEM_FOCUS_SASH,   ABILITY_INNER_FOCUS,  NATURE_JOLLY, FALSE, {4, 252, 0, 252, 0, 0},     {MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_PROTECT}},
};

// Cynthia Super (battle 49): user-authored 2026-12-07.
static const struct MpfrBossMon sMpfrCynthiaSuperMons[] =
{
    {SPECIES_GARCHOMP,  ITEM_GARCHOMPITE,  ABILITY_ROUGH_SKIN,   NATURE_JOLLY, FALSE, {4, 252, 0, 252, 0, 0},     {MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_PROTECT}},
    {SPECIES_TOGEKISS,  ITEM_SITRUS_BERRY, ABILITY_SERENE_GRACE, NATURE_BOLD,  TRUE,  {252, 0, 156, 0, 0, 100},   {MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_FOLLOW_ME, MOVE_HELPING_HAND}},
    {SPECIES_LUCARIO,   ITEM_FOCUS_SASH,   ABILITY_INNER_FOCUS,  NATURE_JOLLY, FALSE, {4, 252, 0, 252, 0, 0},     {MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_PROTECT}},
    {SPECIES_MILOTIC,   ITEM_LEFTOVERS,    ABILITY_COMPETITIVE,  NATURE_BOLD,  TRUE,  {252, 0, 156, 0, 100, 0},   {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_PROTECT}},
};

// Red & Blue Multi (phase 5, user-authored 2026-12-07). [0] = Normal, [1] = Super;
// Red's 2 then Blue's 2.
static const struct MpfrBossMon sMpfrMultiLegendMons[2][4] =
{
    {
        {SPECIES_PIKACHU,   ITEM_LIGHT_BALL,   ABILITY_STATIC,      NATURE_JOLLY,   FALSE, {4, 252, 0, 252, 0, 0},   {MOVE_VOLT_TACKLE, MOVE_EXTREME_SPEED, MOVE_FAKE_OUT, MOVE_KNOCK_OFF}},
        {SPECIES_SNORLAX,   ITEM_LEFTOVERS,    ABILITY_THICK_FAT,   NATURE_ADAMANT, FALSE, {252, 252, 0, 0, 0, 4},   {MOVE_BODY_SLAM, MOVE_HIGH_HORSEPOWER, MOVE_CRUNCH, MOVE_PROTECT}},
        {SPECIES_GYARADOS,  ITEM_LUM_BERRY,    ABILITY_INTIMIDATE,  NATURE_JOLLY,   FALSE, {4, 252, 0, 252, 0, 0},   {MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_TAUNT, MOVE_PROTECT}},
        {SPECIES_ALAKAZAM,  ITEM_LIFE_ORB,     ABILITY_MAGIC_GUARD, NATURE_TIMID,   TRUE,  {0, 0, 4, 252, 252, 0},   {MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_PROTECT}},
    },
    {
        {SPECIES_PIKACHU,   ITEM_LIGHT_BALL,   ABILITY_STATIC,      NATURE_JOLLY,   FALSE, {4, 252, 0, 252, 0, 0},   {MOVE_VOLT_TACKLE, MOVE_EXTREME_SPEED, MOVE_FAKE_OUT, MOVE_KNOCK_OFF}},
        {SPECIES_BLASTOISE, ITEM_WHITE_HERB,   ABILITY_TORRENT,     NATURE_MODEST,  TRUE,  {4, 0, 0, 252, 252, 0},   {MOVE_SHELL_SMASH, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_PROTECT}},
        {SPECIES_PIDGEOT,   ITEM_PIDGEOTITE,   ABILITY_KEEN_EYE,    NATURE_TIMID,   TRUE,  {0, 0, 4, 252, 252, 0},   {MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_TAILWIND, MOVE_PROTECT}},
        {SPECIES_RHYPERIOR, ITEM_WEAKNESS_POLICY, ABILITY_SOLID_ROCK, NATURE_ADAMANT, FALSE, {252, 252, 0, 0, 0, 4},  {MOVE_HIGH_HORSEPOWER, MOVE_ROCK_SLIDE, MOVE_ICE_PUNCH, MOVE_PROTECT}},
    },
};

static const u8 sMpfrCynthiaName[] = _("CYNTHIA");

static const u8 sMpfrRedName[] = _("RED");

#define MPFR_BOSS_BLUE_BATTLE 21
#define MPFR_BOSS_RED_BATTLE  49
#define MPFR_BOSS_RED_REPEAT  28

bool32 MpfrTowerUsesLegends(void)
{
    return VarGet(VAR_FRONTIER_FACILITY) == FRONTIER_FACILITY_TOWER;
}

bool32 MpfrTowerLegendIsCynthia(void)
{
    return VarGet(VAR_FRONTIER_BATTLE_MODE) == FRONTIER_MODE_DOUBLES;
}

// 0 = Blue, 1 = Red, -1 = no boss for this battle number (1-based).
s32 MpfrTowerLegendForBattle(u32 battleNo)
{
    if (battleNo == MPFR_BOSS_BLUE_BATTLE)
        return 0;
    if (battleNo >= MPFR_BOSS_RED_BATTLE && (battleNo - MPFR_BOSS_RED_BATTLE) % MPFR_BOSS_RED_REPEAT == 0)
        return 1;
    return -1;
}

enum TrainerPicID MpfrTowerLegendPic(s32 symbol)
{
    if (MpfrTowerLegendIsCynthia())
        return TRAINER_PIC_CYNTHIA_MPFR;
    return symbol == 0 ? TRAINER_PIC_CHAMPION_RIVAL_FRLG : TRAINER_PIC_RED;
}

u16 MpfrTowerLegendGfx(s32 symbol)
{
    if (MpfrTowerLegendIsCynthia())
        return OBJ_EVENT_GFX_MPFR_CYNTHIA;
    return symbol == 0 ? OBJ_EVENT_GFX_BLUE : OBJ_EVENT_GFX_RED_NORMAL;
}

void MpfrTowerLegendName(s32 symbol, u8 *dst)
{
    if (MpfrTowerLegendIsCynthia())
        StringCopyN(dst, sMpfrCynthiaName, PLAYER_NAME_LENGTH);
    else
        StringCopyN(dst, symbol == 0 ? gSaveBlock1Ptr->rivalName : sMpfrRedName, PLAYER_NAME_LENGTH);
    dst[PLAYER_NAME_LENGTH] = EOS;
}

static void MpfrCreateBossMon(struct Pokemon *mon, const struct MpfrBossMon *b, u32 level, u32 otId)
{
    u32 j, iv, personality = GetMonPersonality(b->species, MON_GENDER_RANDOM, b->nature, RANDOM_UNOWN_LETTER);
    u8 friendship = MAX_FRIENDSHIP;

    CreateMonWithIVs(mon, b->species, level, personality, OTID_STRUCT_PRESET(otId), MAX_PER_STAT_IVS);
    if (b->zeroAtkIv)
    {
        iv = 0;
        SetMonData(mon, MON_DATA_ATK_IV, &iv);
    }
    SetMonData(mon, MON_DATA_HELD_ITEM, &b->item);
    for (j = 0; j < NUM_STATS; j++)
    {
        u32 ev = b->evs[j];
        SetMonData(mon, MON_DATA_HP_EV + j, &ev);
    }
    for (j = 0; j < MAX_MON_MOVES; j++)
        SetMonMoveSlot(mon, b->moves[j], j);
    if (b->ability != ABILITY_NONE)
        SetCorrectAbilityNum(mon, b->species, b->ability);
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    CalculateMonStats(mon);
}

void MpfrCreateTowerLegendParty(s32 symbol, u32 level, u32 otId)
{
    const struct MpfrBossMon *mons = symbol == 0 ? sMpfrBlueMons : sMpfrRedMons;
    u32 count = symbol == 0 ? ARRAY_COUNT(sMpfrBlueMons) : ARRAY_COUNT(sMpfrRedMons);
    u32 partySize = FRONTIER_PARTY_SIZE;
    u8 order[8];

    if (MpfrTowerLegendIsCynthia())
    {
        mons = symbol == 0 ? sMpfrCynthiaNormalMons : sMpfrCynthiaSuperMons;
        count = symbol == 0 ? ARRAY_COUNT(sMpfrCynthiaNormalMons) : ARRAY_COUNT(sMpfrCynthiaSuperMons);
        partySize = FRONTIER_DOUBLES_PARTY_SIZE;
    }
    u32 i;

    for (i = 0; i < count; i++)
        order[i] = i;
    // Fixed teams keep lead order; larger pools pick FRONTIER_PARTY_SIZE at random.
    for (i = count - 1; count > partySize && i > 0; i--)
    {
        u32 k = Random() % (i + 1);
        u8 t = order[i]; order[i] = order[k]; order[k] = t;
    }
    for (i = 0; i < partySize && i < count; i++)
        MpfrCreateBossMon(&gParties[B_TRAINER_OPPONENT_A][i], &mons[order[i]], level, otId);
}

// ---------------------------------------------------------------------------
// Multi mode (phase 5, user 2026-12-07): the player picks one of 12 preset
// partners at the Multis counter (teams user-authored, battle_partners.party).
// Red & Blue team up as the Multi Battle Legends at battle 21 (Normal) and
// 49 (Super, then every 28), using special trainer ids.
// ---------------------------------------------------------------------------
#include "frontier_util.h"
#include "constants/battle_partner.h"
#include "battle_setup.h"
#define MPFR_MULTI_LEGEND_OTID 61226

#define MPFR_PARTNER_COUNT (PARTNER_COUNT - PARTNER_MPFR_FIRST)

static const u16 sMpfrPartnerGfx[MPFR_PARTNER_COUNT] =
{
    [PARTNER_MPFR_OAK - PARTNER_MPFR_FIRST]      = OBJ_EVENT_GFX_PROF_OAK,
    [PARTNER_MPFR_ELM - PARTNER_MPFR_FIRST]      = OBJ_EVENT_GFX_SCIENTIST,
    [PARTNER_MPFR_BIRCH - PARTNER_MPFR_FIRST]    = OBJ_EVENT_GFX_PROF_BIRCH,
    [PARTNER_MPFR_JESSIE - PARTNER_MPFR_FIRST]   = OBJ_EVENT_GFX_ROCKET_F,
    [PARTNER_MPFR_JAMES - PARTNER_MPFR_FIRST]    = OBJ_EVENT_GFX_ROCKET_M,
    [PARTNER_MPFR_BROCK - PARTNER_MPFR_FIRST]    = OBJ_EVENT_GFX_BROCK,
    [PARTNER_MPFR_MISTY - PARTNER_MPFR_FIRST]    = OBJ_EVENT_GFX_MISTY,
    [PARTNER_MPFR_LT_SURGE - PARTNER_MPFR_FIRST] = OBJ_EVENT_GFX_LT_SURGE,
    [PARTNER_MPFR_ERIKA - PARTNER_MPFR_FIRST]    = OBJ_EVENT_GFX_ERIKA,
    [PARTNER_MPFR_KOGA - PARTNER_MPFR_FIRST]     = OBJ_EVENT_GFX_KOGA,
    [PARTNER_MPFR_SABRINA - PARTNER_MPFR_FIRST]  = OBJ_EVENT_GFX_SABRINA,
    [PARTNER_MPFR_BLAINE - PARTNER_MPFR_FIRST]   = OBJ_EVENT_GFX_BLAINE,
};

u16 MpfrTowerPartnerGfx(u16 trainerId)
{
    if (!MpfrIsFrontPicPresetPartner(trainerId))
        return OBJ_EVENT_GFX_SCIENTIST;
    return sMpfrPartnerGfx[trainerId - TRAINER_PARTNER(PARTNER_MPFR_FIRST)];
}

// Open level: partners battle at the same level as the opponents.
void MpfrTowerScalePartnerParty(void)
{
    u32 i, level;

    if (!MpfrIsFrontPicPresetPartner(gPartnerTrainerId))
        return;
    level = GetFrontierEnemyMonLevel(gSaveBlock2Ptr->frontier.lvlMode);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PARTNER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES);
        u32 exp;

        if (species == SPECIES_NONE)
            continue;
        exp = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        SetMonData(mon, MON_DATA_EXP, &exp);
        CalculateMonStats(mon);
    }
}

// 0x8004 = partner index 0-11. gStringVar1 = name, 2/3 = their two Pokemon.
void MpfrTowerBufferPartner(void)
{
    u32 idx = gSpecialVar_0x8004 % MPFR_PARTNER_COUNT;
    const struct Trainer *partner = &gBattlePartners[DIFFICULTY_NORMAL][PARTNER_MPFR_FIRST + idx];

    StringCopy(gStringVar1, partner->trainerName);
    StringCopy(gStringVar2, GetSpeciesName(partner->party[0].species));
    StringCopy(gStringVar3, GetSpeciesName(partner->party[1].species));
}

static u16 *MpfrTowerMultiStreakPtr(void)
{
    return &gSaveBlock2Ptr->frontier.towerWinStreaks[FRONTIER_MODE_MULTIS][gSaveBlock2Ptr->frontier.lvlMode];
}

// 0x8004 = partner index. Picks this round's 7 opponent pairs; Red & Blue take
// the pair whose battle number is a Legend battle.
void MpfrTowerSetMultiPartner(void)
{
    u32 k, j, id;
    u32 streak = *MpfrTowerMultiStreakPtr();
    u32 challengeNum = streak / FRONTIER_STAGES_PER_CHALLENGE;
    u16 *ids = gSaveBlock2Ptr->frontier.trainerIds;

    for (k = 0; k < FRONTIER_STAGES_PER_CHALLENGE * 2; k++)
    {
        do
        {
            id = GetRandomScaledFrontierTrainerId(challengeNum, k / 2);
            for (j = 0; j < k; j++)
                if (ids[j] == id)
                    break;
        } while (j != k);
        ids[k] = id;
    }
    for (k = 0; k < FRONTIER_STAGES_PER_CHALLENGE; k++)
    {
        if (MpfrTowerLegendForBattle(streak + k + 1) >= 0)
        {
            ids[k * 2] = TRAINER_MPFR_LEGEND_RED;
            ids[k * 2 + 1] = TRAINER_MPFR_LEGEND_BLUE;
        }
    }
    ids[17] = TRAINER_PARTNER(PARTNER_MPFR_FIRST + gSpecialVar_0x8004 % MPFR_PARTNER_COUNT);
    FlagSet(FLAG_CHOSEN_MULTI_BATTLE_NPC_PARTNER);
}

// VAR_RESULT = TRUE when the next Multi battle is against Red & Blue.
void MpfrTowerMultiLegendNext(void)
{
    gSpecialVar_Result = VarGet(VAR_FRONTIER_BATTLE_MODE) == FRONTIER_MODE_MULTIS
                      && MpfrTowerLegendForBattle(*MpfrTowerMultiStreakPtr() + 1) >= 0;
}

bool32 MpfrIsMultiLegend(u16 trainerId)
{
    return trainerId == TRAINER_MPFR_LEGEND_RED || trainerId == TRAINER_MPFR_LEGEND_BLUE;
}

void MpfrMultiLegendText(u8 whichText, u16 trainerId)
{
    static const u8 *const sTexts[2][3] =
    {
        // Red: intro, player lost, player won
        {COMPOUND_STRING("… … …"), COMPOUND_STRING("… … …"), COMPOUND_STRING("…!")},
        // Blue
        {COMPOUND_STRING("Red and I, on the same side?\nYou picked a bad day to get this far!"),
         COMPOUND_STRING("Smell ya later!"),
         COMPOUND_STRING("What?! Even with Red?!")},
    };
    StringCopy(gStringVar4, sTexts[trainerId == TRAINER_MPFR_LEGEND_BLUE][whichText % 3]);
}

void MpfrCreateMultiLegendParty(u16 trainerId, u32 trainer, u32 level)
{
    s32 tier = MpfrTowerLegendForBattle(*MpfrTowerMultiStreakPtr() + 1);
    u32 i, base = trainerId == TRAINER_MPFR_LEGEND_BLUE ? 2 : 0;

    if (tier < 0)
        tier = 1;
    for (i = 0; i < FRONTIER_MULTI_PARTY_SIZE; i++)
        MpfrCreateBossMon(&gParties[trainer][i], &sMpfrMultiLegendMons[tier][base + i], level, MPFR_MULTI_LEGEND_OTID);
}
