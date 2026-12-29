#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Types.hpp"

bool PlayerItems::useLiverYellow(s32 num)
{
    s32 isUsed;
    u8 liverYellowNum = mLiverYellowNum;
    if (liverYellowNum >= num) {
        mLiverYellowNum = liverYellowNum - num;
        isUsed = 1;
    } else {
        isUsed = 0;
    }
    return isUsed;
}
