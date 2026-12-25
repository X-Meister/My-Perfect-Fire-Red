// My Perfect Fire Red: postgame static legendaries and Paradox Pokemon.
// One static per map, except Seafoam B4F (Kyogre + Galarian Articuno, picked by local id). Objects use
// FLAG_MPFR_STATIC_HIDE (or the entry's own hide flag), recomputed on every map load.
#include "global.h"
#include "script.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokedex.h"
#include "roamer.h"
#include "script_pokemon_util.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/battle.h"
#include "battle.h"
#include "random.h"
#include "field_weather.h"
#include "constants/weather.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "string_util.h"
#include "constants/field_effects.h"
#include "field_effect_helpers.h"
#include "constants/map_event_ids.h"
#include "constants/event_objects.h"

bool32 IsStaticDoneBySpecies(u16 species);

struct MpfrStatic
{
    u16 mapId;        // (group << 8) | num
    u16 species;
    u8 level;
    bool8 paradox;    // 3 perfect IVs
    u16 require1;     // species that must be caught first (SPECIES_NONE = none)
    u16 require2;
    u16 requireFlag;  // event flag that must be set first (0 = none)
    u8 requireStage;  // VAR_MPFR_TRIO_STAGE must be at least this
    u8 localId;       // only for maps with two statics: the object this entry belongs to (0 = any)
    u16 hideFlag;     // its own hide flag (0 = FLAG_MPFR_STATIC_HIDE)
};

#define MPFR_TRIO_STAGE_PARADOX 4
#define MPFR_STATIC_FLAG_SLOTS 24 // 0x4C3-0x4DA done, 0x4DB-0x4F2 caught

#define MAPID(m) ((MAP_GROUP(m) << 8) | MAP_NUM(m))

static const struct MpfrStatic sMpfrStatics[] =
{
    // Legendaries
    { MAPID(MAP_POKEMON_MANSION_B1F),                    SPECIES_MEW,            65, FALSE, 0, 0, FLAG_MPFR_MEW_EVENT_DONE },
    { MAPID(MAP_VIRIDIAN_FOREST),                        SPECIES_CELEBI,         65, FALSE, 0, 0, FLAG_MPFR_CELEBI_EVENT_DONE },
    { MAPID(MAP_MT_MOON_B2F),                            SPECIES_JIRACHI,        65, FALSE, 0, 0, FLAG_MPFR_JIRACHI_EVENT_DONE },
    { MAPID(MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER),    SPECIES_REGIROCK,    65, FALSE, 0, 0 },
    { MAPID(MAP_FOUR_ISLAND_ICEFALL_CAVE_BACK),          SPECIES_REGICE,         65, FALSE, 0, 0 },
    { MAPID(MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER), SPECIES_REGISTEEL,   65, FALSE, 0, 0 },
    { MAPID(MAP_SEAFOAM_ISLANDS_B4F),                    SPECIES_KYOGRE,         70, FALSE, 0, 0, 0, 1, LOCALID_MPFR_STATIC_KYOGRE },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_B5F),                 SPECIES_GROUDON,        70, FALSE, 0, 0, 0, 1 },
    { MAPID(MAP_BIRTH_ISLAND_EXTERIOR_FRLG),          SPECIES_RAYQUAZA,       70, FALSE, SPECIES_KYOGRE, SPECIES_GROUDON, FLAG_MPFR_TRIO_DEOXYS_DONE },
    // D47: Galarian birds take the Kanto bird's spot once that bird is caught (entry order kept for save flags)
    { MAPID(MAP_SEAFOAM_ISLANDS_B4F),                    SPECIES_ARTICUNO_GALAR, 65, FALSE, SPECIES_ARTICUNO, 0, 0, 0,
      LOCALID_MPFR_STATIC_ARTICUNO_GALAR, FLAG_MPFR_HIDE_ARTICUNO_GALAR },
    { MAPID(MAP_POWER_PLANT),                            SPECIES_ZAPDOS_GALAR,   65, FALSE, SPECIES_ZAPDOS, 0 },
    { MAPID(MAP_MT_EMBER_SUMMIT),                        SPECIES_MOLTRES_GALAR,  65, FALSE, SPECIES_MOLTRES, 0 },
    // Paradox Pokemon (legendary ones need their regular form caught)
    { MAPID(MAP_SIX_ISLAND_OUTCAST_ISLAND),              SPECIES_WALKING_WAKE,   60, TRUE, SPECIES_SUICUNE, 0 },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_B2F),                 SPECIES_GOUGING_FIRE,   60, TRUE, SPECIES_ENTEI, 0 },
    { MAPID(MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER), SPECIES_RAGING_BOLT,  60, TRUE, SPECIES_RAIKOU, 0 },
    { MAPID(MAP_SEVEN_ISLAND_SEVAULT_CANYON),            SPECIES_GREAT_TUSK,     60, TRUE, 0, 0 },
    { MAPID(MAP_FIVE_ISLAND_LOST_CAVE_ROOM7),            SPECIES_FLUTTER_MANE,   60, TRUE, 0, 0 },
    { MAPID(MAP_SIX_ISLAND_RUIN_VALLEY),                 SPECIES_SANDY_SHOCKS,   60, TRUE, 0, 0 },
    { MAPID(MAP_VICTORY_ROAD_3F),                        SPECIES_ROARING_MOON,   60, TRUE, 0, 0 },
    { MAPID(MAP_DIGLETTS_CAVE_B1F),                      SPECIES_IRON_TREADS,    60, TRUE, 0, 0 },
    { MAPID(MAP_FOUR_ISLAND_ICEFALL_CAVE_1F),            SPECIES_IRON_BUNDLE,    60, TRUE, 0, 0 },
    { MAPID(MAP_SAFFRON_CITY_DOJO),                      SPECIES_IRON_HANDS,     60, TRUE, 0, 0 },
    { MAPID(MAP_ROCK_TUNNEL_B1F),                        SPECIES_IRON_THORNS,    60, TRUE, 0, 0 },
    { MAPID(MAP_SILPH_CO_11F),                           SPECIES_IRON_VALIANT,   60, TRUE, 0, 0 },
    // 25th entry: uses the old Celio gift flag as its done flag (0x4xx flags are all taken)
    { MAPID(MAP_MT_MOON_1F),                             SPECIES_SCREAM_TAIL,    60, TRUE, 0, 0 },
};

STATIC_ASSERT(ARRAY_COUNT(sMpfrStatics) <= MPFR_STATIC_FLAG_SLOTS + 1, MpfrStaticsFitFlags);

static bool32 IsCaught(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

static u16 CurrentMapId(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

// The static talked to (on maps with two statics, picked by the object's local id).
static s32 FindCurrentStatic(void)
{
    u16 id = CurrentMapId();
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMpfrStatics); i++)
    {
        if (sMpfrStatics[i].mapId != id)
            continue;
        if (sMpfrStatics[i].localId != 0 && sMpfrStatics[i].localId != gSpecialVar_LastTalked)
            continue;
        return i;
    }
    return -1;
}

static u16 StaticHideFlag(u32 i)
{
    return sMpfrStatics[i].hideFlag != 0 ? sMpfrStatics[i].hideFlag : FLAG_MPFR_STATIC_HIDE;
}

static u16 StaticDoneFlag(u32 i)
{
    return i < MPFR_STATIC_FLAG_SLOTS ? FLAG_MPFR_STATIC_DONE_START + i : FLAG_MPFR_SCREAM_TAIL_DONE;
}

static bool32 IsStaticCaught(u32 i)
{
    if (i < MPFR_STATIC_FLAG_SLOTS)
        return FlagGet(FLAG_MPFR_STATIC_CAUGHT_START + i);
    return IsCaught(sMpfrStatics[i].species);
}

static bool32 IsStaticAvailable(u32 i)
{
    const struct MpfrStatic *s = &sMpfrStatics[i];
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || FlagGet(StaticDoneFlag(i)))
        return FALSE;
    if (s->require1 != SPECIES_NONE && !IsCaught(s->require1))
        return FALSE;
    if (s->require2 != SPECIES_NONE && !IsCaught(s->require2))
        return FALSE;
    if (s->requireFlag != 0 && !FlagGet(s->requireFlag))
        return FALSE;
    if (VarGet(VAR_MPFR_TRIO_STAGE) < s->requireStage)
        return FALSE;
    // Paradoxes only appear once the professors confirm them at Vermilion port (user)
    if (s->paradox && VarGet(VAR_MPFR_TRIO_STAGE) < MPFR_TRIO_STAGE_PARADOX)
        return FALSE;
    return TRUE;
}

// Called at the start of every map's on-transition step, before objects spawn.
static const u16 sMpfrEventProfs[][2] =
{
    { MAPID(MAP_POKEMON_MANSION_B1F), FLAG_MPFR_MEW_EVENT_DONE },
    { MAPID(MAP_VIRIDIAN_FOREST),     FLAG_MPFR_CELEBI_EVENT_DONE },
    { MAPID(MAP_MT_MOON_B2F),         FLAG_MPFR_JIRACHI_EVENT_DONE },
};

static void UpdateEventProfVisibility(void)
{
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;
    FlagSet(FLAG_MPFR_EVENT_PROF_HIDE);
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;
    for (i = 0; i < ARRAY_COUNT(sMpfrEventProfs); i++)
    {
        if (sMpfrEventProfs[i][0] != id || FlagGet(sMpfrEventProfs[i][1]))
            continue;
        // Oak only leaves his lab once he has given the National Pokedex
        if (sMpfrEventProfs[i][1] == FLAG_MPFR_MEW_EVENT_DONE && !IsNationalPokedexEnabled())
            continue;
        FlagClear(FLAG_MPFR_EVENT_PROF_HIDE);
    }
    // Weather trio quest NPCs
    if (id == MAPID(MAP_SEAFOAM_ISLANDS_B4F) && VarGet(VAR_MPFR_TRIO_STAGE) >= 1
     && !FlagGet(FLAG_MPFR_MISTY_SCENE_DONE) && !IsStaticDoneBySpecies(SPECIES_KYOGRE))
        FlagClear(FLAG_MPFR_EVENT_PROF_HIDE);
    if (id == MAPID(MAP_MT_EMBER_RUBY_PATH_B5F) && VarGet(VAR_MPFR_TRIO_STAGE) >= 1
     && !FlagGet(FLAG_MPFR_BLAINE_SCENE_DONE) && !IsStaticDoneBySpecies(SPECIES_GROUDON))
        FlagClear(FLAG_MPFR_EVENT_PROF_HIDE);
    if (id == MAPID(MAP_BIRTH_ISLAND_EXTERIOR_FRLG) && VarGet(VAR_MPFR_TRIO_STAGE) >= 2
     && !FlagGet(FLAG_MPFR_TRIO_DEOXYS_DONE))
        FlagClear(FLAG_MPFR_EVENT_PROF_HIDE);
}

void MpfrReturnLoan(void);

bool32 IsStaticDoneBySpecies(u16 species)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMpfrStatics); i++)
        if (sMpfrStatics[i].species == species)
            return FlagGet(StaticDoneFlag(i));
    return FALSE;
}

// Weather trio quest: rain near Seafoam while Kyogre is free, drought near Mt. Ember while Groudon is free,
// and the rain/sun clash over Sevault Canyon once both are caught, until Rayquaza is caught or knocked out.
static void UpdateWeatherTrioWeather(void)
{
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u16 stage = VarGet(VAR_MPFR_TRIO_STAGE);
    if (stage == 0)
        return;
    if ((id == MAPID(MAP_ROUTE19) || id == MAPID(MAP_ROUTE20)) && !IsStaticDoneBySpecies(SPECIES_KYOGRE))
        SetSavedWeather(WEATHER_DOWNPOUR);
    else if ((id == MAPID(MAP_ONE_ISLAND_KINDLE_ROAD) || id == MAPID(MAP_MT_EMBER_EXTERIOR)) && !IsStaticDoneBySpecies(SPECIES_GROUDON))
        SetSavedWeather(WEATHER_DROUGHT);
    else if (id == MAPID(MAP_BIRTH_ISLAND_EXTERIOR_FRLG) && stage >= 2 && !IsStaticDoneBySpecies(SPECIES_RAYQUAZA))
        SetSavedWeather(WEATHER_ABNORMAL);
}

void MpfrUpdateStaticVisibility(void)
{
    u32 i;
    UpdateEventProfVisibility();
    UpdateWeatherTrioWeather();
    FlagSet(FLAG_MPFR_SCENE_OBJ_HIDE);
    // Vermilion Paradox battles: never leave catching/running blocked (e.g. after a whiteout)
    FlagClear(WE_FLAG_NO_CATCHING);
    FlagClear(WE_FLAG_NO_RUNNING);
    // Back at Vermilion port after Rayquaza: the professors' Paradox scene runs (map ON_FRAME, stage 3)
    if (VarGet(VAR_MPFR_TRIO_STAGE) == 2 && IsStaticDoneBySpecies(SPECIES_RAYQUAZA)
     && (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum) == MAPID(MAP_VERMILION_CITY))
        VarSet(VAR_MPFR_TRIO_STAGE, 3);
    if (FlagGet(FLAG_MPFR_RAYQUAZA_LOANED)
     && (gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum) != MAPID(MAP_BIRTH_ISLAND_EXTERIOR_FRLG))
        MpfrReturnLoan(); // e.g. whited out during the Deoxys battle
    FlagSet(FLAG_MPFR_STATIC_HIDE);
    FlagSet(FLAG_MPFR_HIDE_ARTICUNO_GALAR);
    for (i = 0; i < ARRAY_COUNT(sMpfrStatics); i++)
        if (sMpfrStatics[i].mapId == CurrentMapId() && IsStaticAvailable(i))
            FlagClear(StaticHideFlag(i));
}

// special: VAR_0x8004 = species of this map's static, wild mon prepared. VAR_RESULT = FALSE if none.
void MpfrSetupStaticBattle(void)
{
    s32 i = FindCurrentStatic();
    gSpecialVar_Result = FALSE;
    if (i < 0 || !IsStaticAvailable(i))
        return;
    // Kyogre and Groudon carry their Primal orbs (user)
    CreateScriptedWildMon(sMpfrStatics[i].species, sMpfrStatics[i].level,
                          sMpfrStatics[i].species == SPECIES_KYOGRE ? ITEM_BLUE_ORB
                        : sMpfrStatics[i].species == SPECIES_GROUDON ? ITEM_RED_ORB : ITEM_NONE);
    gSpecialVar_0x8004 = sMpfrStatics[i].species;
    gSpecialVar_Result = TRUE;
}

// special: Cerulean Cave Mewtwo (Jesus, Dec 24). Lv70, holds Mewtwonite X and Mega Evolves into
// Mega Mewtwo X in battle (smart wild AI for this fight only); fixed moves. A caught Mewtwo goes back
// to normal and the stone is taken away in Cmd_givecaughtmon; the Mewtwonite X/Y balls stay behind it.
void MpfrSetupMewtwoBattle(void)
{
    static const u16 sMoves[MAX_MON_MOVES] = { MOVE_BULK_UP, MOVE_ZEN_HEADBUTT, MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH };
    u32 i;
    CreateScriptedWildMon(SPECIES_MEWTWO, 70, ITEM_MEWTWONITE_X);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonMoveSlot(&gParties[B_TRAINER_OPPONENT_A][0], sMoves[i], i);
    FlagSet(WE_SMART_WILD_AI_FLAG);
}

// special: after a win or catch
void MpfrMarkStaticDone(void)
{
    s32 i = FindCurrentStatic();
    if (i >= 0)
    {
        FlagSet(StaticDoneFlag(i));
        if (gBattleOutcome == B_OUTCOME_CAUGHT && i < MPFR_STATIC_FLAG_SLOTS)
            FlagSet(FLAG_MPFR_STATIC_CAUGHT_START + i);
        FlagSet(StaticHideFlag(i));
    }
}

// special: Hall of Fame. Anything knocked out (not caught) comes back.
void MpfrResetStaticLegends(void)
{
    static const u16 sVanilla[][3] =
    {
        { SPECIES_ARTICUNO, FLAG_FOUGHT_ARTICUNO, FLAG_HIDE_ARTICUNO },
        { SPECIES_ZAPDOS,   FLAG_FOUGHT_ZAPDOS,   FLAG_HIDE_ZAPDOS },
        { SPECIES_MOLTRES,  FLAG_FOUGHT_MOLTRES,  FLAG_HIDE_MOLTRES },
        { SPECIES_MEWTWO,   FLAG_FOUGHT_MEWTWO,   FLAG_HIDE_MEWTWO },
        { SPECIES_LUGIA,    FLAG_FOUGHT_LUGIA,    FLAG_HIDE_LUGIA },
        { SPECIES_HO_OH,    FLAG_FOUGHT_HO_OH,    FLAG_HIDE_HO_OH },
        { SPECIES_DEOXYS,   FLAG_FOUGHT_DEOXYS,   FLAG_HIDE_DEOXYS },
    };
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMpfrStatics); i++)
        if (!IsStaticCaught(i))
            FlagClear(StaticDoneFlag(i));
    for (i = 0; i < ARRAY_COUNT(sVanilla); i++)
    {
        if (!IsCaught(sVanilla[i][0]))
        {
            FlagClear(sVanilla[i][1]);
            FlagClear(sVanilla[i][2]);
        }
    }
    MpfrReleaseRoamers();
}

// ---- Deoxys form changer (Pewter Museum 2F meteorite) ----
static const u16 sDeoxysForms[] = { SPECIES_DEOXYS_NORMAL, SPECIES_DEOXYS_ATTACK, SPECIES_DEOXYS_DEFENSE, SPECIES_DEOXYS_SPEED };

static s32 FindPartyDeoxys(void)
{
    u32 i, j;
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        u16 species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES);
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            continue;
        for (j = 0; j < ARRAY_COUNT(sDeoxysForms); j++)
            if (species == sDeoxysForms[j])
                return i;
    }
    return -1;
}

// special: VAR_RESULT = TRUE if a Deoxys is in the party
void MpfrHasPartyDeoxys(void)
{
    gSpecialVar_Result = (FindPartyDeoxys() >= 0);
}

// special: VAR_0x8004 = form index 0-3 (Normal/Attack/Defense/Speed); changes the first Deoxys in the party
void MpfrSetDeoxysForm(void)
{
    s32 slot = FindPartyDeoxys();
    u16 species;
    if (slot < 0 || gSpecialVar_0x8004 >= ARRAY_COUNT(sDeoxysForms))
        return;
    species = sDeoxysForms[gSpecialVar_0x8004];
    SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_SPECIES, &species);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][slot]);
    UpdateFollowingPokemon();
}

// ---- Postgame starters as wild encounters ----
// Playtest 4 (#35): all three stages of each starter line, after the Hall of Fame.
// Grass lines: Pattern Bush grass. Water lines: Water Path surfing. Fire lines: Mt. Ember Ruby Path 1F-B3F.
// Each line is MPFR_STARTER_LINE_PERCENT of encounters there; the stage is picked evenly, then a level
// in that stage's range (basic: 5 up to its evo level, middle: up to its evo level, final: up to the area's top level).
#define MPFR_STARTER_LINE_PERCENT 5

struct MpfrStarterLine
{
    u16 species[3];
    u16 altFinal;   // 50/50 with species[2] (Hisuian Typhlosion), or SPECIES_NONE
    u8 minLevel[3];
    u8 maxLevel[3];
};

static const struct MpfrStarterLine sMpfrGrassLines[] =
{
    { { SPECIES_BULBASAUR, SPECIES_IVYSAUR, SPECIES_VENUSAUR },   SPECIES_NONE, { 5, 16, 32 }, { 15, 31, 50 } },
    { { SPECIES_CHIKORITA, SPECIES_BAYLEEF, SPECIES_MEGANIUM },   SPECIES_NONE, { 5, 16, 32 }, { 15, 31, 50 } },
    { { SPECIES_TREECKO,   SPECIES_GROVYLE, SPECIES_SCEPTILE },   SPECIES_NONE, { 5, 16, 36 }, { 15, 35, 50 } },
};
static const struct MpfrStarterLine sMpfrWaterLines[] =
{
    { { SPECIES_SQUIRTLE,  SPECIES_WARTORTLE, SPECIES_BLASTOISE },  SPECIES_NONE, { 5, 16, 36 }, { 15, 35, 48 } },
    { { SPECIES_TOTODILE,  SPECIES_CROCONAW,  SPECIES_FERALIGATR }, SPECIES_NONE, { 5, 18, 30 }, { 17, 29, 48 } },
    { { SPECIES_MUDKIP,    SPECIES_MARSHTOMP, SPECIES_SWAMPERT },   SPECIES_NONE, { 5, 16, 36 }, { 15, 35, 48 } },
};
static const struct MpfrStarterLine sMpfrFireLines[] =
{
    { { SPECIES_CHARMANDER, SPECIES_CHARMELEON, SPECIES_CHARIZARD },  SPECIES_NONE,               { 5, 16, 36 }, { 15, 35, 44 } },
    { { SPECIES_CYNDAQUIL,  SPECIES_QUILAVA,    SPECIES_TYPHLOSION }, SPECIES_TYPHLOSION_HISUI,   { 5, 14, 36 }, { 13, 35, 44 } },
    { { SPECIES_TORCHIC,    SPECIES_COMBUSKEN,  SPECIES_BLAZIKEN },   SPECIES_NONE,               { 5, 16, 36 }, { 15, 35, 44 } },
};

struct MpfrStarterArea
{
    u16 mapId;
    bool8 surf;
    const struct MpfrStarterLine *lines; // always 3 lines
};

static const struct MpfrStarterArea sMpfrStarterAreas[] =
{
    { MAPID(MAP_SIX_ISLAND_PATTERN_BUSH),   FALSE, sMpfrGrassLines },
    { MAPID(MAP_SIX_ISLAND_WATER_PATH),     TRUE,  sMpfrWaterLines },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_1F),     FALSE, sMpfrFireLines },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_B1F),    FALSE, sMpfrFireLines },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_B2F),    FALSE, sMpfrFireLines },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_B3F),    FALSE, sMpfrFireLines },
};

void MpfrMaybeStarterEncounter(enum Species *species, u8 *level, bool32 surfing)
{
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i, roll, stage;
    const struct MpfrStarterLine *line;

    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;
    for (i = 0; i < ARRAY_COUNT(sMpfrStarterAreas); i++)
    {
        if (sMpfrStarterAreas[i].mapId == id && sMpfrStarterAreas[i].surf == surfing)
            break;
    }
    if (i == ARRAY_COUNT(sMpfrStarterAreas))
        return;
    roll = Random() % 100;
    if (roll >= 3 * MPFR_STARTER_LINE_PERCENT)
        return;
    line = &sMpfrStarterAreas[i].lines[roll / MPFR_STARTER_LINE_PERCENT];
    stage = Random() % 3;
    *species = line->species[stage];
    if (stage == 2 && line->altFinal != SPECIES_NONE && (Random() & 1))
        *species = line->altFinal;
    *level = line->minLevel[stage] + Random() % (line->maxLevel[stage] - line->minLevel[stage] + 1);
}


// ---- Weather trio quest helpers ----
// special: after a static battle. VAR_RESULT = 1: Jirachi caught, start the quest (Mt. Moon scene).
// 2: second of Kyogre/Groudon caught, Birch sends you to Birth Island (VAR_0x8004 = Birch's local id). 0: nothing.
// Story (user outline, "Learning from the Paradox Pokemon"): the professors react to each capture.
static const struct { u16 species; const u8 *text; } sParadoxNotes[] =
{
    { SPECIES_GREAT_TUSK, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pOAK: The same GREAT TUSK from\nVERMILION! It's calm at last.\pOnce the shock of crossing over\nwore off, it settled right in.") },
    { SPECIES_IRON_TREADS, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pELM: The IRON TREADS from the\nport! It made a home in DIGLETT's\lCAVE once it calmed down.\pBoth DONPHAN, side by side in\nour world. Still amazing!") },
    { SPECIES_SCREAM_TAIL, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pELM: So much like JIGGLYPUFF,\nyet like no JIGGLYPUFF we know.\pAnd look, it wasn't changed after\nit got here. It already had this\lform before it crossed over!") },
    { SPECIES_FLUTTER_MANE, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pELM: MISDREAVUS's shape, but\nwith power from a different\lhistory altogether.") },
    { SPECIES_SANDY_SHOCKS, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pBIRCH: Sand and magnetism, like\nMAGNETON… if MAGNETON had grown\lup somewhere wild and ancient!") },
    { SPECIES_ROARING_MOON, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pOAK: Those wings! It looks just\nlike a MEGA SALAMENCE…\pPerhaps the MEGA STONES and the\nbracelets were no separate\lmystery at all.\pThey may have been among the\nfirst things to cross over!") },
    { SPECIES_IRON_BUNDLE, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pBIRCH: A machine shaped like\nDELIBIRD? No world we know of\lcould have built this.") },
    { SPECIES_IRON_HANDS, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pBIRCH: It's like HARIYAMA, a\nHOENN POKéMON!\pSo this isn't only happening to\nKANTO and JOHTO POKéMON.") },
    { SPECIES_IRON_THORNS, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pELM: TYRANITAR's shape, built\nfrom metal. Another familiar\lline in a radically new form.") },
    { SPECIES_IRON_VALIANT, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pELM: GARDEVOIR and GALLADE…\nin one body!\pIn its world, evolution may not\nwork the way it does in ours!") },
    { SPECIES_WALKING_WAKE, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pOAK: You have SUICUNE, and yet\nthis one exists as well.\pThey don't replace our history.\nIncompatible versions can live\lside by side!") },
    { SPECIES_GOUGING_FIRE, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pBIRCH: ENTEI's counterpart! Two\nversions that can't share one\lhistory, both here, both real.") },
    { SPECIES_RAGING_BOLT, COMPOUND_STRING("Your POKéDEX sent the data to\nPROF. OAK's LAB.\pELM: RAIKOU, and a RAIKOU that\nnever could have been. Our world\lholds them both now.") },
};

void MpfrPostStaticScene(void)
{
    s32 i = FindCurrentStatic();
    u16 species, stage = VarGet(VAR_MPFR_TRIO_STAGE);
    gSpecialVar_Result = 0;
    if (i < 0 || gBattleOutcome != B_OUTCOME_CAUGHT)
        return;
    species = sMpfrStatics[i].species;
    if (species == SPECIES_JIRACHI && stage == 0)
        gSpecialVar_Result = 1;
    else if ((species == SPECIES_KYOGRE || species == SPECIES_GROUDON) && stage == 1
          && IsCaught(SPECIES_KYOGRE) && IsCaught(SPECIES_GROUDON))
    {
        gSpecialVar_Result = 2;
        gSpecialVar_0x8004 = (species == SPECIES_KYOGRE) ? LOCALID_MPFR_SEAFOAM_BIRCH : LOCALID_MPFR_RUBY_BIRCH;
    }
    else
    {
        u32 j;
        for (j = 0; j < ARRAY_COUNT(sParadoxNotes); j++)
        {
            if (sParadoxNotes[j].species == species)
            {
                StringExpandPlaceholders(gStringVar4, sParadoxNotes[j].text);
                gSpecialVar_Result = 3;
                break;
            }
        }
    }
}

// Story: after catching a legendary beast (once the Paradox investigation has started), the
// professors pick up the energy signature of its Paradox counterpart. Runs from the step hook.
static const u8 sText_SignalSuicune[] = _("Your POKéDEX is buzzing!\nA message from PROF. ELM…\pELM: {PLAYER}! Since you caught\nSUICUNE, we've picked up an\lenergy signature just like it!\pIt's coming from OUTCAST ISLAND.\nCould it be SUICUNE's PARADOX?");
static const u8 sText_SignalEntei[] = _("Your POKéDEX is buzzing!\nA message from PROF. BIRCH…\pBIRCH: {PLAYER}! Ever since you\ncaught ENTEI, our readings show\lan energy signature just like it!\pIt's deep in RUBY PATH on MT.\nEMBER. ENTEI's PARADOX, maybe?");
static const u8 sText_SignalRaikou[] = _("Your POKéDEX is buzzing!\nA message from PROF. OAK…\pOAK: {PLAYER}! With RAIKOU\ncaught, we can read a signature\lthat matches it almost exactly!\pIt's inside TANOBY RUINS, in the\nSCUFIB CHAMBER. Go and see!");

extern const u8 MPFR_EventScript_BeastSignal[];

bool8 MpfrTryBeastSignalScript(void)
{
    static const struct { u16 species; u16 flag; const u8 *text; } sSignals[] =
    {
        { SPECIES_SUICUNE, FLAG_MPFR_SIGNAL_SUICUNE, sText_SignalSuicune },
        { SPECIES_ENTEI,   FLAG_MPFR_SIGNAL_ENTEI,   sText_SignalEntei },
        { SPECIES_RAIKOU,  FLAG_MPFR_SIGNAL_RAIKOU,  sText_SignalRaikou },
    };
    u32 i;
    if (VarGet(VAR_MPFR_TRIO_STAGE) < MPFR_TRIO_STAGE_PARADOX)
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(sSignals); i++)
    {
        if (!FlagGet(sSignals[i].flag) && IsCaught(sSignals[i].species))
        {
            FlagSet(sSignals[i].flag);
            StringExpandPlaceholders(gStringVar4, sSignals[i].text);
            ScriptContext_SetupScript(MPFR_EventScript_BeastSignal);
            return TRUE;
        }
    }
    return FALSE;
}

// special: before a static battle. VAR_RESULT = 1 Misty scene first, 2 Blaine scene first, 0 none.
void MpfrStaticPreScene(void)
{
    s32 i = FindCurrentStatic();
    gSpecialVar_Result = 0;
    if (i < 0)
        return;
    if (sMpfrStatics[i].species == SPECIES_KYOGRE && !FlagGet(FLAG_MPFR_MISTY_SCENE_DONE))
        gSpecialVar_Result = 1;
    else if (sMpfrStatics[i].species == SPECIES_GROUDON && !FlagGet(FLAG_MPFR_BLAINE_SCENE_DONE))
        gSpecialVar_Result = 2;
}

static bool32 IsFreeTileForScene(s16 x, s16 y)
{
    if (MapGridGetCollisionAt(x, y) || MapGridGetElevationAt(x, y) == 1)
        return FALSE;
    return GetObjectEventIdByXY(x, y) == OBJECT_EVENTS_COUNT;
}

// special: VAR_0x8004 = local id (already added). Puts it a few tiles from the player so it can walk up.
// VAR_RESULT = side * 4 + steps: side = DIR_* of the player it stands on, steps 0-2 to walk up. 0 = not placed.
void MpfrPlaceForWalkIn(void)
{
    static const s8 sOffsets[][2] = { [DIR_SOUTH] = {0, 1}, [DIR_NORTH] = {0, -1}, [DIR_WEST] = {-1, 0}, [DIR_EAST] = {1, 0} };
    static const u8 sOrder[] = { DIR_EAST, DIR_WEST, DIR_SOUTH, DIR_NORTH };
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    s16 px = player->currentCoords.x, py = player->currentCoords.y;
    s32 dist, k, d;
    for (dist = 3; dist >= 1; dist--)
    {
        for (k = 0; k < (s32)ARRAY_COUNT(sOrder); k++)
        {
            u8 dir = sOrder[k];
            bool32 ok = TRUE;
            for (d = 1; d <= dist; d++)
                if (!IsFreeTileForScene(px + sOffsets[dir][0] * d, py + sOffsets[dir][1] * d))
                    ok = FALSE;
            if (!ok)
                continue;
            {
                u8 objId = GetObjectEventIdByLocalId(gSpecialVar_0x8004);
                if (objId < OBJECT_EVENTS_COUNT)
                {
                    MoveObjectEventToMapCoords(&gObjectEvents[objId], px + sOffsets[dir][0] * dist, py + sOffsets[dir][1] * dist);
                    gObjectEvents[objId].currentElevation = player->currentElevation;
                    gObjectEvents[objId].previousElevation = player->currentElevation;
                }
            }
            gSpecialVar_Result = dir * 4 + (dist - 1);
            return;
        }
    }
    gSpecialVar_Result = 0;
}

// Surf blobs under the fleeing Team Aqua grunts
static EWRAM_DATA u8 sMpfrBlobSprites[2] = {0}; // sprite id + 1, 0 = none

static void SpriteCB_MpfrNpcSurfBlob(struct Sprite *sprite)
{
    struct Sprite *objSprite = &gSprites[gObjectEvents[sprite->data[2]].spriteId];
    sprite->x = objSprite->x;
    sprite->y = objSprite->y + 8;
    sprite->x2 = objSprite->x2;
    sprite->y2 = objSprite->y2;
    sprite->invisible = objSprite->invisible;
    sprite->oam.priority = objSprite->oam.priority;
    sprite->subpriority = objSprite->subpriority + 1;
}

// special: VAR_0x8004 = local id, VAR_0x8005 = blob slot (0/1)
void MpfrAttachSurfBlob(void)
{
    u8 objId = GetObjectEventIdByLocalId(gSpecialVar_0x8004);
    u8 spriteId;
    if (objId >= OBJECT_EVENTS_COUNT || gSpecialVar_0x8005 > 1)
        return;
    gObjectEvents[objId].fixedPriority = TRUE;
    gSprites[gObjectEvents[objId].spriteId].oam.priority = 1;
    gFieldEffectArguments[0] = gObjectEvents[objId].currentCoords.x;
    gFieldEffectArguments[1] = gObjectEvents[objId].currentCoords.y;
    gFieldEffectArguments[2] = objId;
    spriteId = FieldEffectStart(FLDEFF_SURF_BLOB);
    if (spriteId < MAX_SPRITES)
    {
        gSprites[spriteId].data[2] = objId;
        gSprites[spriteId].oam.paletteNum = gSprites[gObjectEvents[gPlayerAvatar.objectEventId].spriteId].oam.paletteNum;
        gSprites[spriteId].callback = SpriteCB_MpfrNpcSurfBlob;
        StartSpriteAnim(&gSprites[spriteId], 1); // facing north
    }
    sMpfrBlobSprites[gSpecialVar_0x8005] = (spriteId < MAX_SPRITES) ? spriteId + 1 : 0;
}

void MpfrDetachSurfBlobs(void)
{
    u32 i;
    for (i = 0; i < 2; i++)
    {
        if (sMpfrBlobSprites[i] != 0)
            DestroySprite(&gSprites[sMpfrBlobSprites[i] - 1]);
        sMpfrBlobSprites[i] = 0;
    }
}

// ---- Birth Island: Birch holds one party Pokemon, Rayquaza joins for the Deoxys battle ----
#define MPFR_LOAN_OT_ID 0x0B1C4
STATIC_ASSERT(sizeof(struct BoxPokemon) <= sizeof(((struct SaveBlock3 *)0)->mpfrHeldMon), MpfrHeldMonFits);

static const u8 sText_Birch[] = _("BIRCH");

// special: VAR_0x8004 = party slot chosen
void MpfrLoanRayquaza(void)
{
    struct Pokemon *loan;
    u32 otId = MPFR_LOAN_OT_ID;
    u8 slot = gSpecialVar_0x8004;
    if (slot >= PARTY_SIZE || FlagGet(FLAG_MPFR_RAYQUAZA_LOANED))
        return;
    memcpy(gSaveBlock3Ptr->mpfrHeldMon, &gParties[B_TRAINER_PLAYER][slot].box, sizeof(struct BoxPokemon));
    loan = &gParties[B_TRAINER_PLAYER][slot];
    CreateMon(loan, SPECIES_RAYQUAZA, 70, Random32(), OTID_STRUCT_PRESET(otId));
    GiveMonInitialMoveset(loan);
    SetMonData(loan, MON_DATA_OT_NAME, sText_Birch);
    SetMonData(loan, MON_DATA_MET_LOCATION, &slot); // remembers the original slot
    CalculateMonStats(loan);
    if (slot != 0) // Rayquaza leads the fight
    {
        struct Pokemon tmp = gParties[B_TRAINER_PLAYER][0];
        gParties[B_TRAINER_PLAYER][0] = gParties[B_TRAINER_PLAYER][slot];
        gParties[B_TRAINER_PLAYER][slot] = tmp;
    }
    FlagSet(FLAG_MPFR_RAYQUAZA_LOANED);
}

void MpfrReturnLoan(void)
{
    u32 i;
    if (!FlagGet(FLAG_MPFR_RAYQUAZA_LOANED))
        return;
    FlagClear(FLAG_MPFR_RAYQUAZA_LOANED);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) == SPECIES_RAYQUAZA
         && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_OT_ID) == MPFR_LOAN_OT_ID)
        {
            u32 slot = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MET_LOCATION);
            BoxMonToMon((struct BoxPokemon *)gSaveBlock3Ptr->mpfrHeldMon, &gParties[B_TRAINER_PLAYER][i]);
            if (slot < PARTY_SIZE && slot != i && GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                struct Pokemon tmp = gParties[B_TRAINER_PLAYER][i];
                gParties[B_TRAINER_PLAYER][i] = gParties[B_TRAINER_PLAYER][slot];
                gParties[B_TRAINER_PLAYER][slot] = tmp;
            }
            return;
        }
    }
    {
        struct Pokemon mon;
        BoxMonToMon((struct BoxPokemon *)gSaveBlock3Ptr->mpfrHeldMon, &mon);
        GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
    } // Rayquaza not found: still give the Pokemon back
}

// special: wild Deoxys for the Birth Island battle
void MpfrSetupDeoxysBattle(void)
{
    CreateScriptedWildMon(SPECIES_DEOXYS, 70, ITEM_NONE);
}

// ---- Hyper Training (One Island Pokemon Center; Bottle Caps from Celio) ----
#define MPFR_HYPER_TRAIN_MIN_LEVEL 50 // Gen 9 rule

static bool32 IsStatMaxed(struct Pokemon *mon, u32 stat)
{
    return GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat) || GetMonData(mon, MON_DATA_HP_IV + stat) >= MAX_PER_STAT_IVS;
}

// special: VAR_0x8004 = party slot. VAR_RESULT 0 = can train, 1 = egg/empty, 2 = level too low, 3 = every stat already maxed
void MpfrHyperTrainCheck(void)
{
    struct Pokemon *mon;
    u32 i;
    gSpecialVar_Result = 1;
    if (gSpecialVar_0x8004 >= PARTY_SIZE)
        return;
    mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return;
    gSpecialVar_Result = 2;
    if (GetMonData(mon, MON_DATA_LEVEL) < MPFR_HYPER_TRAIN_MIN_LEVEL)
        return;
    gSpecialVar_Result = 3;
    for (i = 0; i < NUM_STATS; i++)
        if (!IsStatMaxed(mon, i))
            gSpecialVar_Result = 0;
}

// special: VAR_0x8004 = party slot, VAR_0x8005 = stat (0 HP,1 Atk,2 Def,3 Spe,4 SpA,5 SpD) or NUM_STATS for all.
// VAR_RESULT TRUE if anything changed.
void MpfrHyperTrainStat(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    bool32 on = TRUE;
    u32 i;
    gSpecialVar_Result = FALSE;
    for (i = 0; i < NUM_STATS; i++)
    {
        if (gSpecialVar_0x8005 != NUM_STATS && gSpecialVar_0x8005 != i)
            continue;
        if (IsStatMaxed(mon, i))
            continue;
        SetMonData(mon, MON_DATA_HYPER_TRAINED_HP + i, &on);
        gSpecialVar_Result = TRUE;
    }
    if (gSpecialVar_Result)
        CalculateMonStats(mon);
}

// ---- Legendary IVs/nature (user): every legendary, mythical and Paradox gets 3 perfect IVs in its best
// stats and a fitting nature. Called from CreateScriptedWildMon and roamer creation.
bool32 MpfrIsLegendSpecies(u16 species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[SanitizeSpeciesId(species)];
    return info->isRestrictedLegendary || info->isSubLegendary || info->isMythical || info->isParadox;
}

static void GetLegendBases(u16 species, u32 *base)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[SanitizeSpeciesId(species)];
    base[STAT_HP] = info->baseHP;
    base[STAT_ATK] = info->baseAttack;
    base[STAT_DEF] = info->baseDefense;
    base[STAT_SPEED] = info->baseSpeed;
    base[STAT_SPATK] = info->baseSpAttack;
    base[STAT_SPDEF] = info->baseSpDefense;
}

// Physical or special by the higher attacking stat; Jolly/Timid when Speed is at least that high, else Adamant/Modest
u32 MpfrLegendNature(u16 species)
{
    u32 base[NUM_STATS];
    bool32 physical;
    GetLegendBases(species, base);
    physical = base[STAT_ATK] >= base[STAT_SPATK];
    if (base[STAT_SPEED] >= (physical ? base[STAT_ATK] : base[STAT_SPATK]))
        return physical ? NATURE_JOLLY : NATURE_TIMID;
    return physical ? NATURE_ADAMANT : NATURE_MODEST;
}

// 31 IVs in the 3 highest base stats, skipping the attacking stat the nature lowers; the rest stay random
void MpfrApplyLegendIVs(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES);
    u32 base[NUM_STATS], skip, n, i, best;
    u32 perfect = MAX_PER_STAT_IVS;
    bool8 used[NUM_STATS] = {0};
    GetLegendBases(species, base);
    skip = (base[STAT_ATK] >= base[STAT_SPATK]) ? STAT_SPATK : STAT_ATK;
    used[skip] = TRUE;
    for (n = 0; n < 3; n++)
    {
        best = NUM_STATS;
        for (i = 0; i < NUM_STATS; i++)
            if (!used[i] && (best == NUM_STATS || base[i] > base[best]))
                best = i;
        used[best] = TRUE;
        SetMonData(mon, MON_DATA_HP_IV + best, &perfect);
    }
    CalculateMonStats(mon);
}

// Starter (user 2026-12-08): 3 perfect IVs in its best stats, same pick as legends; nature stays random
void MpfrStarterPerfectIVs(void)
{
    u32 count = CalculatePlayerPartyCount();
    if (count > 0)
        MpfrApplyLegendIVs(&gParties[B_TRAINER_PLAYER][count - 1]);
}

// MPFR TM51-100 flags sit at 0x7C0+ inside the trainer-flag range; keep trainers below that.
STATIC_ASSERT(TRAINER_FLAGS_START + TRAINERS_COUNT_FRLG <= FLAG_MPFR_TM52_BALL, MpfrTmFlagsClearOfTrainers);
STATIC_ASSERT(FLAG_MPFR_JJ_MT_MOON == TRAINER_FLAGS_START + TRAINER_ROCKET_JESSIE_MT_MOON, MpfrJJMtMoonFlag);
STATIC_ASSERT(FLAG_MPFR_JJ_HIDEOUT == TRAINER_FLAGS_START + TRAINER_ROCKET_JESSIE_HIDEOUT, MpfrJJHideoutFlag);
STATIC_ASSERT(FLAG_MPFR_JJ_TOWER == TRAINER_FLAGS_START + TRAINER_ROCKET_JESSIE_TOWER, MpfrJJTowerFlag);
STATIC_ASSERT(FLAG_MPFR_JJ_SILPH == TRAINER_FLAGS_START + TRAINER_ROCKET_JESSIE_SILPH, MpfrJJSilphFlag);
