#ifndef GUARD_MPFR_SELECT_MENU_H
#define GUARD_MPFR_SELECT_MENU_H

// MPFR D55: four SELECT slots for registered key items.
#define MPFR_REGISTER_SLOTS 4

u16 MpfrGetRegisteredItem(u8 slot);
void MpfrSetRegisteredItem(u8 slot, u16 itemId);
s8 MpfrFindRegisteredSlot(u16 itemId);
bool8 MpfrIsItemRegistered(u16 itemId);
void MpfrClearRegisteredItems(void);
void MpfrSwapRegisteredBikes(void);
void MpfrUpgradeBike(void);
bool8 MpfrUseRegisteredItemsOnField(void);

#endif // GUARD_MPFR_SELECT_MENU_H
