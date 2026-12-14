#include "global.h"
#include "item.h"
#include "script.h"
#include "event_data.h"
#include "malloc.h"
#include "shop_criteria.h"
#include "constants/items.h"

static EWRAM_DATA const u16 *sDynamicShopItemListRef = NULL;

// Remove the UNUSED if you'll use the functions!
static bool32 ShopCriteriaByBadgeCount(u32 count);
static UNUSED bool32 ShopCriteriaByFlag(u32 flagId);
static UNUSED bool32 ShopCriteriaByVar(u32 varId, u32 varValue);

// MPFR playtest (Draft 2): every mart that sells Poke Balls also stocks these balls
// once the player has the badge count next to them
static const struct { u16 item; u8 badges; } sMpfrBadgeBalls[] =
{
    { ITEM_FRIEND_BALL, 0 },
    { ITEM_MOON_BALL,   1 },
    { ITEM_QUICK_BALL,  1 },
    { ITEM_LEVEL_BALL,  1 },
    { ITEM_LURE_BALL,   2 },
    { ITEM_DUSK_BALL,   3 },
    { ITEM_DREAM_BALL,  3 },
    { ITEM_HEAVY_BALL,  4 },
    { ITEM_FAST_BALL,   4 },
    { ITEM_LOVE_BALL,   4 },
};

static bool32 MpfrListHasItem(const u16 *list, u32 count, u16 item)
{
    for (u32 i = 0; i < count; i++)
    {
        if (list[i] == item)
            return TRUE;
    }
    return FALSE;
}

void TryBuildDynamicShopItemList(const u16 **ogItemList, u16 *resultingTotal)
{
    sDynamicShopItemListRef = *ogItemList;

    u16 *list = AllocZeroed((*resultingTotal + ARRAY_COUNT(sMpfrBadgeBalls) + 1) * sizeof(u16));
    u32 overallIdx = 0, idx = 0;
    bool32 addBalls = MpfrListHasItem(sDynamicShopItemListRef, *resultingTotal, ITEM_POKE_BALL);

    while (idx < *resultingTotal)
    {
        enum Item item = sDynamicShopItemListRef[idx];

        if (IsItemShopCriteriaFulfilled(item))
        {
            list[overallIdx] = item;
            overallIdx++;
        }

        // the extra balls go right after the mart's last ball
        if (addBalls && GetItemPocket(item) == POCKET_POKE_BALLS
         && (idx + 1 >= *resultingTotal || GetItemPocket(sDynamicShopItemListRef[idx + 1]) != POCKET_POKE_BALLS))
        {
            for (u32 i = 0; i < ARRAY_COUNT(sMpfrBadgeBalls); i++)
            {
                if (ShopCriteriaByBadgeCount(sMpfrBadgeBalls[i].badges)
                 && !MpfrListHasItem(sDynamicShopItemListRef, *resultingTotal, sMpfrBadgeBalls[i].item))
                    list[overallIdx++] = sMpfrBadgeBalls[i].item;
            }
            addBalls = FALSE;
        }

        idx++;
    }

    list[overallIdx] = ITEM_NONE;

    *ogItemList = list;
    *resultingTotal = overallIdx;
}

void TryFreeDynamicShopItemList(const u16 **ogItemList)
{
    Free((u16 *)*ogItemList);
    *ogItemList = sDynamicShopItemListRef;
}

// Add new Criterias below!

static bool32 ShopCriteriaByBadgeCount(u32 count)
{
    u32 badgeCount = 0;

    for (u32 badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++)
    {
        if (FlagGet(badgeFlag))
            badgeCount++;
    }

    if (badgeCount >= count)
        return TRUE;

    return FALSE;
}

// These two below are somewhat identical to ShopCriteriaByBadgeCount
// but uses only one specific event var/flag check. Useful if you need
// a specific badge flag instead of just the badge total.

static UNUSED bool32 ShopCriteriaByFlag(u32 flagId)
{
    if (FlagGet(flagId))
        return TRUE;

    return FALSE;
}

static UNUSED bool32 ShopCriteriaByVar(u32 varId, u32 varValue)
{
    if (VarGet(varId) >= varValue)
        return TRUE;

    return FALSE;
}
