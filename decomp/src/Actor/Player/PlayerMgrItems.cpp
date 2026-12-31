#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"

void PlayerMgr::setLowLifeSoundOff(bool isOff)
{
    mPlayer->mIsLowLifeSoundOff = isOff;
}

void PlayerMgr::setItemsDisabled(bool isDisabled)
{
    mStateMgr->mAreItemsDisabled = isDisabled;
}

void PlayerMgr::setPlayerShown(bool isShown)
{
    mPlayer->mIsVisible = isShown;
}
