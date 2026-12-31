#include "Actor/Player/PlayerMgrSwordRoll.hpp"

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Event/Event.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool PlayerMgr::isSwordRolling()
{
    return (u16)mStateMgr->mState == 0x2E ? 1 : 0;
}

bool PlayerMgr::isGetDemoRunning()
{
    Event* current = sEventMgr->mCurrent;
    return current && current == mStateMgr->mGetDemoEvent ? 1 : 0;
}
