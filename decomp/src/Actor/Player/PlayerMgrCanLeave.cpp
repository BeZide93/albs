#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"

bool PlayerMgr::canLeave()
{
    return mStateMgr->canLeave(false);
}
