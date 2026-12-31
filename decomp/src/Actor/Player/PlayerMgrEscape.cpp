#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"

void PlayerMgr::clearPlayerActiveInEvents()
{
    PlayerObject* player = mPlayer;
    player->mFlags &= ~2;
}

void PlayerMgr::setRentItemBack(bool isBack)
{
    mPlayer->mIsRentItemBack = isBack;
}

void PlayerMgr::setEscapeDisabled(bool isDisabled)
{
    mPlayer->mIsEscapeDisabled = isDisabled;
}
