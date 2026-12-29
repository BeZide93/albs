#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

s32 PlayerMgr::getLifeMax()
{
    return mPlayer->mLife.mLifeMax;
}

s32 PlayerMgr::getLife()
{
    return mPlayer->mLife.mLife;
}

sead::Vector3f* PlayerMgr::getSafePosition()
{
    return &mMover->mSafePoint.mPosition;
}
