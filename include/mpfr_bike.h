#ifndef GUARD_MPFR_BIKE_H
#define GUARD_MPFR_BIKE_H

// MPFR playtest note 68: bike upgrades from the Cerulean bike shop.
// Tier 1 = Hover Bike (no grass battles, ledges both ways), tier 2 = Water Bike (rides on water too).
enum MpfrBikeTier
{
    MPFR_BIKE_NORMAL,
    MPFR_BIKE_HOVER,
    MPFR_BIKE_WATER,
};

enum MpfrBikeTier MpfrBikeTier(void);
bool8 MpfrHoverRiding(void);
bool8 MpfrWaterBikeRiding(void);
bool8 MpfrBikeCollisionOverride(struct ObjectEvent *objectEvent, s16 x, s16 y, enum Direction direction, enum Collision collision);
u16 MpfrPlayerBikeGraphicsId(u16 graphicsId, enum Gender gender);
u16 MpfrPlayerBikeBaseGraphicsId(u16 graphicsId);
bool8 MpfrCanOfferWaterBike(void);
void MpfrMountWaterBike(void);
extern const u8 MPFR_EventScript_RideWaterBike[];

#endif // GUARD_MPFR_BIKE_H
