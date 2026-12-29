#include "Actor/Player/PlayerItemsBottles.hpp"

#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Menu/ItemMenu.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerItems::hasEmptyBottle()
{
    return (mLevels[18] != 2 || mBottleContents[0] != cBottleContent_Empty) && (mLevels[19] != 2 || mBottleContents[1] != cBottleContent_Empty) && (mLevels[20] != 2 || mBottleContents[2] != cBottleContent_Empty) && (mLevels[21] != 2 || mBottleContents[3] != cBottleContent_Empty) && (mLevels[22] != 2 || mBottleContents[4] != cBottleContent_Empty) ? 0 : 1;
}

s32 PlayerMgr::getBottleContent(s32 bottle)
{
    return mPlayer->mItems.getBottleContent((ItemId)(bottle + 0x12));
}

BottleContent PlayerItems::getBottleContent(ItemId item)
{
    s32 content;
    if ((u32)(item - 0x12) <= 4) {
        s32 slot = (s32)((u8*)this + item * 4);
        if (field<s32>(slot, 0x28) != 0) {
            content = field<s32>(slot, 0x94);
            return (BottleContent)content;
        }
    }
    content = 0xE;
    return (BottleContent)content;
}
