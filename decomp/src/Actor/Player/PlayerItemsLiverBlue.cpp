#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Types.hpp"

bool PlayerItems::useLiverBlue(s32 num)
{
    s32 isUsed;
    u8 liverBlueNum = mLiverBlueNum;
    if (liverBlueNum >= num) {
        mLiverBlueNum = liverBlueNum - num;
        isUsed = 1;
    } else {
        isUsed = 0;
    }
    return isUsed;
}
