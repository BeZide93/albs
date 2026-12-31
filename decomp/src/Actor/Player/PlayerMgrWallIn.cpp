#include "Actor/Player/PlayerMgrWallIn.hpp"

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerTalker.hpp"

void PlayerMgr::setWallInDisabled(bool isDisabled)
{
    mPlayer->mIsWallInDisabled = isDisabled;
}

PlayerTalker* PlayerMgr::getPlayerTalker()
{
    return mPlayer->mTalker;
}
