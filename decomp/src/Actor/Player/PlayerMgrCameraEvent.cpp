#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Event/BellEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

bool PlayerMgr::isCameraEventRunning()
{
    Event* current = sEventMgr->mCurrent;
    return current && current == mStateMgr->mBellEvent ? 1 : 0;
}
