#include "global.h"
#include "mpfr_bike.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "metatile_behavior.h"
#include "bike.h"
#include "overworld.h"
#include "follower_npc.h"
#include "constants/event_objects.h"
#include "constants/metatile_behaviors.h"
#include "constants/maps.h"
#include "constants/items.h"

// MPFR playtest note 68 (Jesus): the Cerulean bike shop upgrades the Bicycle to a Hover Bike
// (Thunder Badge) and then a Water Bike (Soul Badge). The bag holds one bike at a time; the
// riding abilities come from whichever bike item the player owns.

enum MpfrBikeTier MpfrBikeTier(void)
{
    if (CheckBagHasItem(ITEM_WATER_BIKE, 1))
        return MPFR_BIKE_WATER;
    if (CheckBagHasItem(ITEM_HOVER_BIKE, 1))
        return MPFR_BIKE_HOVER;
    return MPFR_BIKE_NORMAL;
}

static bool8 OnBike(void)
{
    return (gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_BIKE) != 0;
}

bool8 MpfrHoverRiding(void)
{
    return OnBike() && MpfrBikeTier() >= MPFR_BIKE_HOVER;
}

bool8 MpfrWaterBikeRiding(void)
{
    return OnBike() && MpfrBikeTier() >= MPFR_BIKE_WATER;
}

static bool8 IsLedge(u8 behavior)
{
    return MetatileBehavior_IsJumpSouth(behavior) || MetatileBehavior_IsJumpNorth(behavior)
        || MetatileBehavior_IsJumpEast(behavior) || MetatileBehavior_IsJumpWest(behavior);
}

static bool8 IsRideableWater(u8 behavior)
{
    return MetatileBehavior_IsSurfableAndNotWaterfall(behavior)
        && !MetatileBehavior_IsEastwardCurrent(behavior) && !MetatileBehavior_IsWestwardCurrent(behavior)
        && !MetatileBehavior_IsNorthwardCurrent(behavior) && !MetatileBehavior_IsSouthwardCurrent(behavior);
}


// Fence/hedge tiles the Hover Bike may NOT float over, because crossing there would skip a story
// blocker (Cut tree in front of a Gym, Snorlax, Saffron's gate guards, the Surf-only Power Plant bank).
// Map-local coordinates, inclusive rectangles. Mirrored in tools/mpfr_hover_fence/no_hover.json for the scan.
struct MpfrNoHoverRect { u16 map; u8 x1, y1, x2, y2; };
static const struct MpfrNoHoverRect sMpfrNoHoverRects[] = {
    { MAP_VERMILION_CITY, 7, 22, 19, 26 },          // Gym yard (Cut tree at the gate)
    { MAP_CELADON_CITY, 42, 36, 42, 37 },           // Gym grounds (Cut tree)
    { MAP_ROUTE2, 0, 0, 255, 255 },                 // whole route: its fences only separate the Cut-tree sides
    { MAP_ROUTE10, 15, 28, 19, 32 },                // Power Plant bank (Surf)
    { MAP_ROUTE12, 8, 69, 13, 71 },                 // Snorlax
    { MAP_ROUTE16, 0, 0, 255, 255 },                // whole route: fences separate the Cut (Fly house) and Snorlax sides
    { MAP_SAFFRON_CITY, 0, 0, 65, 3 },              // Saffron gate guards: strips along the four edges
    { MAP_SAFFRON_CITY, 0, 51, 65, 54 },
    { MAP_SAFFRON_CITY, 0, 0, 9, 54 },
    { MAP_SAFFRON_CITY, 62, 0, 65, 54 },
    { MAP_SAFFRON_CITY_CONNECTION, 0, 0, 47, 3 },
    { MAP_SAFFRON_CITY_CONNECTION, 0, 36, 47, 39 },
    { MAP_SAFFRON_CITY_CONNECTION, 0, 0, 3, 39 },
    { MAP_SAFFRON_CITY_CONNECTION, 42, 0, 47, 39 },
    { MAP_ROUTE5, 0, 36, 23, 39 },                  // Saffron-facing edges of Routes 5-8
    { MAP_ROUTE6, 0, 0, 23, 3 },
    { MAP_ROUTE7, 19, 0, 23, 19 },
    { MAP_ROUTE8, 0, 0, 3, 19 },
};

static bool8 MpfrHoverFenceBlockedAt(s16 x, s16 y)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;

    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    for (i = 0; i < ARRAY_COUNT(sMpfrNoHoverRects); i++)
    {
        const struct MpfrNoHoverRect *r = &sMpfrNoHoverRects[i];
        if (r->map == map && x >= r->x1 && x <= r->x2 && y >= r->y1 && y <= r->y2)
            return TRUE;
    }
    return FALSE;
}

// Called from the player's collision check. Returns TRUE when the bike may move onto (x, y) even
// though the normal rules said no: ledges from below on a Hover Bike, land <-> water on a Water Bike.
// Cut trees, boulders, rocks, walls, buildings and NPCs still block (they are map collision or objects).
bool8 MpfrBikeCollisionOverride(struct ObjectEvent *objectEvent, s16 x, s16 y, enum Direction direction, enum Collision collision)
{
    u8 nextBehavior, curBehavior, nextElevation;
    enum MpfrBikeTier tier;

    if (!objectEvent->isPlayer || !OnBike())
        return FALSE;
    tier = MpfrBikeTier();
    if (tier == MPFR_BIKE_NORMAL)
        return FALSE;
    nextBehavior = MapGridGetMetatileBehaviorAt(x, y);
    curBehavior = MapGridGetMetatileBehaviorAt(objectEvent->currentCoords.x, objectEvent->currentCoords.y);
    nextElevation = MapGridGetElevationAt(x, y);

    // FRLG ledge metatiles carry the impassable bit and rely on the jump direction; the Hover Bike ignores both.
    if (GetMapBorderIdAt(x, y) == CONNECTION_INVALID)
        return FALSE;
    if (MapGridGetCollisionAt(x, y) && !IsLedge(nextBehavior) && nextBehavior != MB_MPFR_HOVER_FENCE)
        return FALSE;
    if (objectEvent->trackedByCamera && !CanCameraMoveInDirection(direction))
        return FALSE;

    if (GetObjectEventIdByPosition(x, y, nextElevation) != OBJECT_EVENTS_COUNT
     || GetObjectEventIdByPosition(x, y, objectEvent->currentElevation) != OBJECT_EVENTS_COUNT)
        return FALSE;

    // Hover: a ledge is just ground, from either side.
    if (IsLedge(nextBehavior) && collision <= COLLISION_ELEVATION_MISMATCH
     && AreElevationsCompatible(objectEvent->currentElevation, nextElevation))
        return TRUE;

    // Hover: low fences, hedges and bushes (tagged MB_MPFR_HOVER_FENCE) are floated over, and leaving one is always allowed.
    if (collision <= COLLISION_ELEVATION_MISMATCH
     && ((nextBehavior == MB_MPFR_HOVER_FENCE && !MpfrHoverFenceBlockedAt(x, y))
      || (curBehavior == MB_MPFR_HOVER_FENCE && !MapGridGetCollisionAt(x, y))))
        return TRUE;

    if (tier >= MPFR_BIKE_WATER && collision == COLLISION_ELEVATION_MISMATCH)
    {
        if (IsRideableWater(nextBehavior))
            return TRUE; // land -> water (or water -> water across an elevation change)
        if (MetatileBehavior_IsSurfableWaterOrUnderwater(curBehavior) && nextElevation == ELEVATION_DEFAULT)
            return TRUE; // water -> land
    }

    return FALSE;
}

// The male player's bike sprite becomes the Hover Bike sprite once a bike upgrade is owned.
// (Female Hover Bike and both Water Bike sprites are not drawn yet: regular bike sprite for now.)
u16 MpfrPlayerBikeGraphicsId(u16 graphicsId, enum Gender gender)
{
    enum MpfrBikeTier tier;

    if (graphicsId != OBJ_EVENT_GFX_RED_BIKE && graphicsId != OBJ_EVENT_GFX_GREEN_BIKE)
        return graphicsId;
    tier = MpfrBikeTier();
    if (tier == MPFR_BIKE_WATER)
        return gender == MALE ? OBJ_EVENT_GFX_MPFR_WATER_BIKE_RED : OBJ_EVENT_GFX_MPFR_WATER_BIKE_GREEN;
    if (tier == MPFR_BIKE_HOVER)
        return gender == MALE ? OBJ_EVENT_GFX_MPFR_HOVER_BIKE_RED : OBJ_EVENT_GFX_MPFR_HOVER_BIKE_GREEN;
    return graphicsId;
}

u16 MpfrPlayerBikeBaseGraphicsId(u16 graphicsId)
{
    switch (graphicsId)
    {
    case OBJ_EVENT_GFX_MPFR_HOVER_BIKE_RED:
    case OBJ_EVENT_GFX_MPFR_WATER_BIKE_RED:
        return OBJ_EVENT_GFX_RED_BIKE;
    case OBJ_EVENT_GFX_MPFR_HOVER_BIKE_GREEN:
    case OBJ_EVENT_GFX_MPFR_WATER_BIKE_GREEN:
        return OBJ_EVENT_GFX_GREEN_BIKE;
    }
    return graphicsId;
}

// Shore prompt: offer the Water Bike instead of Surf when it is in the bag and the player is on foot
// (or on the plain bike, which the swap at the shop never leaves in the bag together with it).
bool8 MpfrCanOfferWaterBike(void)
{
    return MpfrBikeTier() == MPFR_BIKE_WATER && !OnBike()
        && Overworld_IsBikingAllowed() && !IsBikingDisallowedByPlayer() && FollowerNPCCanBike();
}

void MpfrMountWaterBike(void)
{
    GetOnOffBike(PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE);
    FollowerNPC_HandleBike();
}
