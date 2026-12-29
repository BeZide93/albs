#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"

bool PlayerMgr::isLettingGoOfHookShot()
{
    return mStateMgr->isLettingGoOfHookShot();
}

bool PlayerStateMgr::isLettingGoOfHookShot()
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_HookShot) return false;
    return ((PlayerStateHookShot*)mCurrentState)->isLettingGo();
}

bool PlayerMgr::hasReachedTarget()
{
    return mStateMgr->hasReachedTarget();
}

bool PlayerStateMgr::hasReachedTarget()
{
    PlayerStateDemo* playerStateDemo = sead::DynamicCast<PlayerStateDemo>(mCurrentState);
    return playerStateDemo ? playerStateDemo->mHasArrived : 0;
}
