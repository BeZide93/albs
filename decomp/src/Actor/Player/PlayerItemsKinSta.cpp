#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Types.hpp"

void PlayerMgr::useKinSta(u32 num)
{
    mPlayer->mItems.useKinSta(num);
}

bool PlayerItems::useKinSta(u32 num)
{
    s32 isUsed;
    u8 kinStaNum = mKinStaNum;
    if (kinStaNum >= num) {
        mKinStaNum = kinStaNum - num;
        isUsed = 1;
    } else {
        isUsed = 0;
    }
    return isUsed;
}
