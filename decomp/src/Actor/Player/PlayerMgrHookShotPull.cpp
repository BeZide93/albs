#include "Actor/Player/PlayerMgrHookShotPull.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerMgr::isHookShotPullDone()
{
    return mStateMgr->isHookShotPullDone();
}

bool PlayerStateMgr::isHookShotPullDone()
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_HookShot) return false;
    return ((PlayerStateHookShot*)mCurrentState)->isPullDone();
}

// False in the states UraOmoteIn and UraOmoteOut, the way through a crack between the two worlds.
bool PlayerStateMgr::isNotCrossingWorlds()
{
    s16 state = mState;
    return state == 0x61 || state == 0x62 ? 0 : 1;
}

bool PlayerMgr::canBeEaten()
{
    return mStateMgr->canBeEaten();
}

// For Like Likes; also true while one of them has the player.
bool PlayerStateMgr::canBeEaten()
{
    s16 state = mState;
    if (state == 0x23 || state == 0x26 || (bits(mPlayer->mWallInfo.mScale) == 0x3F800000 && (sPlayerStateInfos[state].mFlags & 0x100) == 0)) return true;
    return false;
}
