#include "Actor/Player/PlayerStatePushPullStart.hpp"

#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStatePushPull.hpp"

bool PlayerStatePushPull::isPullStarting()
{
    return mStateMgr->mStateTimer == 0 ? 1 : 0;
}

bool PlayerStatePushPull::isPushStarting()
{
    return mStateMgr->mStateTimer == 0 ? 1 : 0;
}
