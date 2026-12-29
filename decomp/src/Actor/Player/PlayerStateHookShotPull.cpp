#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"

bool PlayerStateHookShot::isPullDone()
{
    return mIsPullDone;
}

bool PlayerStateHookShot::isPullStarting()
{
    return mStateMgr->mStateTimer == 0 ? 1 : 0;
}
