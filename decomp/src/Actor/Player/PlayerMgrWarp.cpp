#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

bool PlayerMgr::isWarpingByMenu()
{
    RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
    Event* current = sEventMgr->mCurrent;
    return current && current == roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_Menu ? 1 : 0;
}

bool PlayerMgr::isPlayerScaled()
{
    return bits(mWallInfo->mScale) != 0x3F800000 ? 1 : 0;
}
