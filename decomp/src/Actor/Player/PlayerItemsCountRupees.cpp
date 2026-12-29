#include "Actor/Player/PlayerItemsCountRupees.hpp"

#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Types.hpp"

void PlayerItems::startCountingRupees()
{
    mCountedRupees = 0;
    mIsCountingRupees = true;
}

ItemId toBottleItem(s32 item)
{
    if (item < 0) item = 0x2D;
    return (ItemId)item;
}
