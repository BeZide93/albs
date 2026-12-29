#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

PlayerActionKind PlayerMgr::getActionKind()
{
    return mStateMgr->mAction.mKind;
}

sead::Vector3f* PlayerMgr::getPrevCarryMove()
{
    return &mMover->mPrevCarryMove;
}

s32 PlayerMgr::getGroundActorId()
{
    return mMover->mGround.mActorId;
}

u8 PlayerMgr::getKinStaNum()
{
    return mPlayer->mItems.mKinStaNum;
}
