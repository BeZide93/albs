#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Event/Event.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool PlayerMgr::isGameOverRunning()
{
    Event* current = sEventMgr->mCurrent;
    return current && current == mStateMgr->mGameOverEvent ? 1 : 0;
}

bool PlayerMgr::isRentItemBack()
{
    return mPlayer->mIsRentItemBack;
}

bool PlayerMgr::isFallingIntoHole()
{
    return (u16)mStateMgr->mState == 0x11 ? 1 : 0;
}

bool PlayerMgr::isBracingSword()
{
    s16 state = mStateMgr->mState;
    return state == 0x2C || state == 0x2B ? 1 : 0;
}
