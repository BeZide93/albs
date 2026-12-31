#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Types.hpp"

bool PlayerItems::addFairyRupees(s32 num)
{
    mFairyRupeeNum = num + mFairyRupeeNum;
    return true;
}
