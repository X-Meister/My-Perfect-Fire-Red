#include "global.h"
#include "mpfr_bike.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "metatile_behavior.h"
#include "constants/event_objects.h"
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
    if (MapGridGetCollisionAt(x, y) && !IsLedge(nextBehavior))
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
    {
        // Leaf's Water Bike sprite is still pending (placeholder = regular bike).
        if (gender == MALE)
            return OBJ_EVENT_GFX_MPFR_WATER_BIKE_RED;
        return graphicsId;
    }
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
        return OBJ_EVENT_GFX_GREEN_BIKE;
    }
    return graphicsId;
}
