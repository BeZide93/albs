#include "Actor/Item/GetItem.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"

bool PlayerMgr::startGetDemo(GetItem item, ObjPendantDelegate* onEnd)
{
    return mStateMgr->startGetDemo(item, 0, false, onEnd);
}
