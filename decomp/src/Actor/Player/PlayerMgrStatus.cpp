#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

s32 PlayerMgr::getRupeeNum()
{
    return mPlayer->mItems.mRupeeNum;
}

s32 PlayerMgr::getPlayerId()
{
    return mPlayer->mId;
}

bool PlayerMgr::isOnGround()
{
    bool countsAsOnGround;
    PlayerMover* mover = mMover;
    u8 flags = mover->mGround.mFlags;
    if ((flags & 1) == 0 && (flags & 8) == 0) {
        countsAsOnGround = mover->mCountsAsOnGround;
        if (!countsAsOnGround) return countsAsOnGround;
    }
    countsAsOnGround = true;
    return countsAsOnGround;
}

bool PlayerMgr::isDashing()
{
    s16 state = mStateMgr->mState;
    return state != 0x44 && state != 0x45 && state != 0x49 ? 0 : 1;
}
