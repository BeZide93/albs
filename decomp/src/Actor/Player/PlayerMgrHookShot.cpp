#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"

bool PlayerMgr::isUsingHookShot()
{
    return mStateMgr->isUsingHookShot();
}

bool PlayerStateMgr::isUsingHookShot()
{
    return sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_HookShot ? 1 : 0;
}
