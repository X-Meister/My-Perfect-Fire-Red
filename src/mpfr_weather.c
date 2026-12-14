// My Perfect Fire Red D77/D78: Paradox weather event.
// Starts with the Boulder Badge (playtest session 3; was the first Hall of Fame) and ends for good once both
// Paradox Donphans (Great Tusk and Iron Treads) are done (defeated or caught).
// While it runs, four zones get rotating weather, rerolled region-wide every
// MPFR_WEATHER_STEPS steps, and weather-only Pokemon take 20% of their wild table.
#include "global.h"
#include "event_data.h"
#include "field_weather.h"
#include "random.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/weather.h"

bool32 IsStaticDoneBySpecies(u16 species);

#define MPFR_WEATHER_STEPS 500
#define MPFR_WEATHER_ROLLED 0x8000
#define MPFR_WEATHER_MON_PERCENT 20
#define MAPID(m) ((MAP_GROUP(m) << 8) | MAP_NUM(m))

enum
{
    ZONE_ROUTE10,    // Route 10 + Power Plant approach
    ZONE_ROUTE12_13,
    ZONE_ROUTE20,
    ZONE_ROUTE3,
    ZONE_COUNT,
};

struct MpfrWeatherOption
{
    u8 weather;  // WEATHER_NONE = clear (map header weather)
    u8 percent;
};

struct MpfrWeatherZone
{
    struct MpfrWeatherOption options[3];
    bool8 monsOnWater;     // weather-only Pokemon appear while surfing instead of on land
    u8 monWeathers[2];     // weathers that bring the weather-only Pokemon
    u16 mons[3];
};

static const struct MpfrWeatherZone sZones[ZONE_COUNT] =
{
    [ZONE_ROUTE10] = {
        {{WEATHER_RAIN_THUNDERSTORM, 50}, {WEATHER_RAIN, 25}, {WEATHER_NONE, 25}},
        FALSE, {WEATHER_RAIN_THUNDERSTORM, WEATHER_RAIN_THUNDERSTORM},
        {SPECIES_ELECTRIKE, SPECIES_MAREEP, SPECIES_NONE},
    },
    [ZONE_ROUTE12_13] = {
        {{WEATHER_RAIN, 50}, {WEATHER_DOWNPOUR, 20}, {WEATHER_NONE, 30}},
        FALSE, {WEATHER_RAIN, WEATHER_DOWNPOUR},
        {SPECIES_LOTAD, SPECIES_WINGULL, SPECIES_NONE},
    },
    [ZONE_ROUTE20] = {
        {{WEATHER_DOWNPOUR, 40}, {WEATHER_RAIN, 30}, {WEATHER_NONE, 30}},
        TRUE, {WEATHER_DOWNPOUR, WEATHER_DOWNPOUR},
        {SPECIES_MANTINE, SPECIES_PELIPPER, SPECIES_NONE},
    },
    [ZONE_ROUTE3] = {
        {{WEATHER_SNOW, 50}, {WEATHER_NONE, 50}, {WEATHER_NONE, 0}},
        FALSE, {WEATHER_SNOW, WEATHER_SNOW},
        {SPECIES_SNORUNT, SPECIES_SANDSHREW_ALOLA, SPECIES_SWINUB},
    },
};

static s32 GetZoneForMap(u8 mapGroup, u8 mapNum)
{
    u16 id = (mapGroup << 8) | mapNum;

    if (id == MAPID(MAP_ROUTE10))
        return ZONE_ROUTE10;
    if (id == MAPID(MAP_ROUTE12) || id == MAPID(MAP_ROUTE13))
        return ZONE_ROUTE12_13;
    if (id == MAPID(MAP_ROUTE20))
        return ZONE_ROUTE20;
    if (id == MAPID(MAP_ROUTE3))
        return ZONE_ROUTE3;
    return -1;
}

bool32 MpfrParadoxWeatherActive(void)
{
    // MPFR playtest (session 3): starts once the Boulder Badge is won (was the Hall of Fame)
    if (!FlagGet(FLAG_BADGE01_GET) || FlagGet(FLAG_MPFR_PARADOX_WEATHER_OVER))
        return FALSE;
    // knocked-out statics come back at the Hall of Fame, so remember the end with its own flag
    if (IsStaticDoneBySpecies(SPECIES_GREAT_TUSK) && IsStaticDoneBySpecies(SPECIES_IRON_TREADS))
    {
        FlagSet(FLAG_MPFR_PARADOX_WEATHER_OVER);
        return FALSE;
    }
    return TRUE;
}

static void RollZones(void)
{
    u32 state = MPFR_WEATHER_ROLLED, zone, roll, i;

    for (zone = 0; zone < ZONE_COUNT; zone++)
    {
        roll = Random() % 100;
        for (i = 0; i < ARRAY_COUNT(sZones[zone].options) - 1; i++)
        {
            if (roll < sZones[zone].options[i].percent)
                break;
            roll -= sZones[zone].options[i].percent;
        }
        state |= i << (zone * 2);
    }
    VarSet(VAR_MPFR_WEATHER_STATE, state);
}

static u32 GetZoneWeather(u32 zone)
{
    u32 state = VarGet(VAR_MPFR_WEATHER_STATE);

    if (!(state & MPFR_WEATHER_ROLLED))
    {
        RollZones();
        state = VarGet(VAR_MPFR_WEATHER_STATE);
    }
    return sZones[zone].options[(state >> (zone * 2)) & 3].weather;
}

// Weather for a map, given its header weather.
u32 MpfrGetMapWeather(u8 mapGroup, u8 mapNum, u32 headerWeather)
{
    s32 zone = GetZoneForMap(mapGroup, mapNum);
    u32 weather;

    if (zone < 0 || !MpfrParadoxWeatherActive())
        return headerWeather;
    weather = GetZoneWeather(zone);
    return weather == WEATHER_NONE ? headerWeather : weather;
}

// Every step: reroll all zones every MPFR_WEATHER_STEPS steps, and change the sky if the player is in a zone.
void MpfrUpdateParadoxWeather(void)
{
    u16 steps;

    if (!MpfrParadoxWeatherActive())
        return;
    steps = VarGet(VAR_MPFR_WEATHER_STEPS) + 1;
    if (steps >= MPFR_WEATHER_STEPS)
    {
        steps = 0;
        RollZones();
        if (GetZoneForMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum) >= 0)
            SetWeather(MpfrGetMapWeather(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, gMapHeader.weather));
    }
    VarSet(VAR_MPFR_WEATHER_STEPS, steps);
}

// D78: while a zone's weather is up, its weather-only Pokemon take 20% of the wild table.
// The level stays the one rolled from the map's own table.
void MpfrMaybeWeatherEncounter(enum Species *species, bool32 surfing)
{
    s32 zone = GetZoneForMap(gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    const struct MpfrWeatherZone *z;
    u32 weather, count;

    if (zone < 0 || !MpfrParadoxWeatherActive())
        return;
    z = &sZones[zone];
    if (z->monsOnWater != surfing)
        return;
    weather = GetZoneWeather(zone);
    if (weather == WEATHER_NONE || (weather != z->monWeathers[0] && weather != z->monWeathers[1]))
        return;
    if (Random() % 100 >= MPFR_WEATHER_MON_PERCENT)
        return;
    count = (z->mons[2] != SPECIES_NONE) ? 3 : 2;
    *species = z->mons[Random() % count];
}
