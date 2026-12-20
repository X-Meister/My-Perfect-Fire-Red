// MPFR D55: SELECT opens a list of up to 4 registered key items
// (MPFR_EventScript_SelectMenu; one registered item is used directly).
// Slot 1 is the vanilla SaveBlock1 registeredItem, so old saves keep their
// registered item in slot 1. Slots 2-4 live in SaveBlock3.
#include "global.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "item.h"
#include "item_menu.h"
#include "list_menu.h"
#include "malloc.h"
#include "mpfr_select_menu.h"
#include "script.h"
#include "script_menu.h"
#include "task.h"
#include "event_scripts.h"
#include "constants/items.h"

#define tUsingRegisteredKeyItem data[3] // see item_use.c

static EWRAM_DATA u16 sMpfrSelectItems[MPFR_REGISTER_SLOTS] = {0};

u16 MpfrGetRegisteredItem(u8 slot)
{
    if (slot == 0)
        return gSaveBlock1Ptr->registeredItem;
    if (slot < MPFR_REGISTER_SLOTS)
        return gSaveBlock3Ptr->mpfrRegisteredItems[slot - 1];
    return ITEM_NONE;
}

void MpfrSetRegisteredItem(u8 slot, u16 itemId)
{
    if (slot == 0)
        gSaveBlock1Ptr->registeredItem = itemId;
    else if (slot < MPFR_REGISTER_SLOTS)
        gSaveBlock3Ptr->mpfrRegisteredItems[slot - 1] = itemId;
}

s8 MpfrFindRegisteredSlot(u16 itemId)
{
    u32 i;
    if (itemId == ITEM_NONE)
        return -1;
    for (i = 0; i < MPFR_REGISTER_SLOTS; i++)
    {
        if (MpfrGetRegisteredItem(i) == itemId)
            return i;
    }
    return -1;
}

bool8 MpfrIsItemRegistered(u16 itemId)
{
    return MpfrFindRegisteredSlot(itemId) >= 0;
}

void MpfrClearRegisteredItems(void)
{
    u32 i;
    for (i = 0; i < MPFR_REGISTER_SLOTS; i++)
        MpfrSetRegisteredItem(i, ITEM_NONE);
}

void MpfrSwapRegisteredBikes(void)
{
    u32 i;
    for (i = 0; i < MPFR_REGISTER_SLOTS; i++)
    {
        if (MpfrGetRegisteredItem(i) == ITEM_MACH_BIKE)
            MpfrSetRegisteredItem(i, ITEM_ACRO_BIKE);
        else if (MpfrGetRegisteredItem(i) == ITEM_ACRO_BIKE)
            MpfrSetRegisteredItem(i, ITEM_MACH_BIKE);
    }
}

// MPFR note 68: swap VAR_0x8004 (old bike) for VAR_0x8005 (new bike) in the bag,
// keeping the SELECT slot the old bike was registered to.
void MpfrUpgradeBike(void)
{
    u32 i;
    u16 oldItem = gSpecialVar_0x8004;
    u16 newItem = gSpecialVar_0x8005;

    RemoveBagItem(oldItem, 1);
    AddBagItem(newItem, 1);
    for (i = 0; i < MPFR_REGISTER_SLOTS; i++)
    {
        if (MpfrGetRegisteredItem(i) == oldItem)
            MpfrSetRegisteredItem(i, newItem);
    }
}

static void UseItem(u16 itemId)
{
    u8 taskId;
    gSpecialVar_ItemId = itemId;
    taskId = CreateTask(GetItemFieldFunc(itemId), 8);
    gTasks[taskId].tUsingRegisteredKeyItem = TRUE;
}

static void PushItem(u16 itemId, u32 id)
{
    struct ListMenuItem item;
    u8 *buffer = Alloc(ITEM_NAME_LENGTH + 1);
    CopyItemName(itemId, buffer);
    item.name = buffer;
    item.id = id;
    MultichoiceDynamic_PushElement(item);
}

// Specials for MPFR_EventScript_SelectMenu.
void MpfrSelectMenuPush(void)
{
    u32 i;
    for (i = 0; i < MPFR_REGISTER_SLOTS && sMpfrSelectItems[i] != ITEM_NONE; i++)
        PushItem(sMpfrSelectItems[i], i);
}

void MpfrSelectMenuUse(void)
{
    if (gSpecialVar_Result < MPFR_REGISTER_SLOTS && sMpfrSelectItems[gSpecialVar_Result] != ITEM_NONE)
        UseItem(sMpfrSelectItems[gSpecialVar_Result]);
    else
    {
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
    }
}

// Called by UseRegisteredKeyItemOnField. Returns FALSE when nothing is registered.
bool8 MpfrUseRegisteredItemsOnField(void)
{
    u32 i, count = 0;

    for (i = 0; i < MPFR_REGISTER_SLOTS; i++)
        sMpfrSelectItems[i] = ITEM_NONE;

    for (i = 0; i < MPFR_REGISTER_SLOTS; i++)
    {
        u16 itemId = MpfrGetRegisteredItem(i);
        if (itemId == ITEM_NONE)
            continue;
        if (!CheckBagHasItem(itemId, 1))
        {
            MpfrSetRegisteredItem(i, ITEM_NONE);
            continue;
        }
        sMpfrSelectItems[count++] = itemId;
    }
    if (count == 0)
        return FALSE;

    LockPlayerFieldControls();
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    if (count == 1)
        UseItem(sMpfrSelectItems[0]);
    else
        ScriptContext_SetupScript(MPFR_EventScript_SelectMenu);
    return TRUE;
}
