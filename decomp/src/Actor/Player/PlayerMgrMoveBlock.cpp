#include "Actor/Item/GetItem.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"

void PlayerMgr::setMoveBlocked(bool isBlocked)
{
    mStateMgr->mIsMoveBlocked = isBlocked;
}

bool PlayerMgr::startRentalGetDemo(GetItem item, ObjPendantDelegate* onEnd)
{
    return mStateMgr->startGetDemo(item, 0, true, onEnd);
}
