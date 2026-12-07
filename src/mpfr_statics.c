// My Perfect Fire Red: postgame static legendaries and Paradox Pokemon.
// One static per map. Its object uses FLAG_MPFR_STATIC_HIDE, which is recomputed on every map load.
#include "global.h"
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

struct MpfrStatic
{
    u16 mapId;        // (group << 8) | num
    u16 species;
    u8 level;
    bool8 paradox;    // 3 perfect IVs
    u16 require1;     // species that must be caught first (SPECIES_NONE = none)
    u16 require2;
    u16 requireFlag;  // event flag that must be set first (0 = none)
};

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
    { MAPID(MAP_SEAFOAM_ISLANDS_B4F),                    SPECIES_KYOGRE,         70, FALSE, 0, 0, FLAG_MPFR_JIRACHI_EVENT_DONE },
    { MAPID(MAP_MT_EMBER_RUBY_PATH_B5F),                 SPECIES_GROUDON,        70, FALSE, 0, 0, FLAG_MPFR_JIRACHI_EVENT_DONE },
    { MAPID(MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY), SPECIES_RAYQUAZA,       70, FALSE, SPECIES_KYOGRE, SPECIES_GROUDON },
    { MAPID(MAP_SIX_ISLAND_DOTTED_HOLE_B4F),             SPECIES_ARTICUNO_GALAR, 65, FALSE, 0, 0 },
    { MAPID(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE),   SPECIES_ZAPDOS_GALAR,   65, FALSE, 0, 0 },
    { MAPID(MAP_FIVE_ISLAND_LOST_CAVE_ROOM14),           SPECIES_MOLTRES_GALAR,  65, FALSE, 0, 0 },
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
};

STATIC_ASSERT(ARRAY_COUNT(sMpfrStatics) <= 24, MpfrStaticsFitFlags);

static bool32 IsCaught(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
}

static s32 FindCurrentStatic(void)
{
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMpfrStatics); i++)
        if (sMpfrStatics[i].mapId == id)
            return i;
    return -1;
}

static bool32 IsStaticAvailable(u32 i)
{
    const struct MpfrStatic *s = &sMpfrStatics[i];
    if (!FlagGet(FLAG_SYS_GAME_CLEAR) || FlagGet(FLAG_MPFR_STATIC_DONE_START + i))
        return FALSE;
    if (s->require1 != SPECIES_NONE && !IsCaught(s->require1))
        return FALSE;
    if (s->require2 != SPECIES_NONE && !IsCaught(s->require2))
        return FALSE;
    if (s->requireFlag != 0 && !FlagGet(s->requireFlag))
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
}

static bool32 IsStaticDoneBySpecies(u16 species)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sMpfrStatics); i++)
        if (sMpfrStatics[i].species == species)
            return FlagGet(FLAG_MPFR_STATIC_DONE_START + i);
    return FALSE;
}

// Weather trio quest: rain near Seafoam while Kyogre is free, drought near Mt. Ember while Groudon is free,
// and the rain/sun clash over Sevault Canyon once both are caught, until Rayquaza is caught or knocked out.
static void UpdateWeatherTrioWeather(void)
{
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        return;
    if ((id == MAPID(MAP_ROUTE19) || id == MAPID(MAP_ROUTE20)) && !IsStaticDoneBySpecies(SPECIES_KYOGRE))
        SetSavedWeather(WEATHER_DOWNPOUR);
    else if ((id == MAPID(MAP_ONE_ISLAND_KINDLE_ROAD) || id == MAPID(MAP_MT_EMBER_EXTERIOR)) && !IsStaticDoneBySpecies(SPECIES_GROUDON))
        SetSavedWeather(WEATHER_DROUGHT);
    else if ((id == MAPID(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE) || id == MAPID(MAP_SEVEN_ISLAND_SEVAULT_CANYON))
             && IsCaught(SPECIES_KYOGRE) && IsCaught(SPECIES_GROUDON) && !IsStaticDoneBySpecies(SPECIES_RAYQUAZA))
        SetSavedWeather(WEATHER_ABNORMAL);
}

void MpfrUpdateStaticVisibility(void)
{
    s32 i = FindCurrentStatic();
    UpdateEventProfVisibility();
    UpdateWeatherTrioWeather();
    if (i >= 0 && IsStaticAvailable(i))
        FlagClear(FLAG_MPFR_STATIC_HIDE);
    else
        FlagSet(FLAG_MPFR_STATIC_HIDE);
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
    if (sMpfrStatics[i].paradox)
        SetBoxMonPerfectIVs(&gParties[B_TRAINER_OPPONENT_A][0].box, 3);
    gSpecialVar_0x8004 = sMpfrStatics[i].species;
    gSpecialVar_Result = TRUE;
}

// special: after a win or catch
void MpfrMarkStaticDone(void)
{
    s32 i = FindCurrentStatic();
    if (i >= 0)
    {
        FlagSet(FLAG_MPFR_STATIC_DONE_START + i);
        if (gBattleOutcome == B_OUTCOME_CAUGHT)
            FlagSet(FLAG_MPFR_STATIC_CAUGHT_START + i);
    }
    FlagSet(FLAG_MPFR_STATIC_HIDE);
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
        if (!FlagGet(FLAG_MPFR_STATIC_CAUGHT_START + i))
            FlagClear(FLAG_MPFR_STATIC_DONE_START + i);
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

// special: Celio's thanks for the Ruby. VAR_RESULT = MON_GIVEN_TO_PARTY / MON_GIVEN_TO_PC / MON_CANT_GIVE
void MpfrGiveScreamTail(void)
{
    struct Pokemon mon;
    CreateRandomMon(&mon, SPECIES_SCREAM_TAIL, 50);
    SetBoxMonPerfectIVs(&mon.box, 3);
    CalculateMonStats(&mon);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

// ---- Deoxys form changer (Pewter Museum 2F meteorite) ----
static const u16 sDeoxysForms[] = { SPECIES_DEOXYS_NORMAL, SPECIES_DEOXYS_ATTACK, SPECIES_DEOXYS_DEFENSE, SPECIES_DEOXYS_SPEED };

static s32 FindPartyDeoxys(void)
{
    u32 i, j;
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        u16 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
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
    SetMonData(&gPlayerParty[slot], MON_DATA_SPECIES, &species);
    CalculateMonStats(&gPlayerParty[slot]);
    UpdateFollowingPokemon();
}

// ---- Postgame starters as rare wild encounters ----
// Grass trio: Pattern Bush grass. Fire trio: Sevault Canyon Entrance grass. Water trio: Water Path surfing.
// Each basic starter 3% (water 2%), each final evolution 1% (user's rule). Finals are at least Lv 45.
struct MpfrStarterArea
{
    u16 mapId;
    bool8 surf;
    u8 basePercent;
    u16 base[3];
    u16 final[3];
};

static const struct MpfrStarterArea sMpfrStarterAreas[] =
{
    { MAPID(MAP_SIX_ISLAND_PATTERN_BUSH), FALSE, 3,
      { SPECIES_BULBASAUR, SPECIES_CHIKORITA, SPECIES_TREECKO }, { SPECIES_VENUSAUR, SPECIES_MEGANIUM, SPECIES_SCEPTILE } },
    { MAPID(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE), FALSE, 3,
      { SPECIES_CHARMANDER, SPECIES_CYNDAQUIL, SPECIES_TORCHIC }, { SPECIES_CHARIZARD, SPECIES_TYPHLOSION, SPECIES_BLAZIKEN } },
    { MAPID(MAP_SIX_ISLAND_WATER_PATH), TRUE, 2,
      { SPECIES_SQUIRTLE, SPECIES_TOTODILE, SPECIES_MUDKIP }, { SPECIES_BLASTOISE, SPECIES_FERALIGATR, SPECIES_SWAMPERT } },
};

void MpfrMaybeStarterEncounter(enum Species *species, u8 *level, bool32 surfing)
{
    u16 id = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i, roll, j;
    for (i = 0; i < ARRAY_COUNT(sMpfrStarterAreas); i++)
    {
        const struct MpfrStarterArea *a = &sMpfrStarterAreas[i];
        if (a->mapId != id || a->surf != surfing)
            continue;
        roll = Random() % 100;
        for (j = 0; j < 3; j++)
        {
            if (roll < a->basePercent)
            {
                *species = a->base[j];
                return;
            }
            roll -= a->basePercent;
        }
        for (j = 0; j < 3; j++)
        {
            if (roll < 1)
            {
                *species = a->final[j];
                if (*level < 45)
                    *level = 45;
                return;
            }
            roll -= 1;
        }
        return;
    }
}
