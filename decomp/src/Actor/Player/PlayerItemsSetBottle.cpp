#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Types.hpp"

s32 PlayerItems::setBottleContent(ItemId item, BottleContent content)
{
    s32 bottle;
    if ((u32)(item - 0x12) <= 4) {
        mLevels[item + 27] = content;
        bottle = item - 0x12;
    } else {
        bottle = -1;
    }
    return bottle;
}
