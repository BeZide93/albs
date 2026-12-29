#include "Actor/Player/PlayerMgrRoomChange.hpp"

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Scene/StrTreeMapDelegate.hpp"

bool PlayerMgr::isChangingRoomFloor()
{
    RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
    Event* current = sEventMgr->mCurrent;
    return current && current == roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_Floor ? 1 : 0;
}

bool PlayerMgr::isChangingRoom()
{
    Event* current = sEventMgr->mCurrent;
    return current && current == mStateMgr->mRoomChangeEvent ? 1 : 0;
}

bool PlayerMgr::isChangingRoomNextStage()
{
    RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
    Event* current = sEventMgr->mCurrent;
    return current && current == roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_NextStage ? 1 : 0;
}

bool PlayerMgr::isChangingRoomNext()
{
    RoomChangeKind kind;
    RoomChangeEvent* roomChangeEvent = mStateMgr->mRoomChangeEvent;
    Event* current = sEventMgr->mCurrent;
    if (current && current == roomChangeEvent) {
        kind = roomChangeEvent->mKind;
        if (kind == cRoomChangeKind_Next) return kind;
    }
    kind = cRoomChangeKind_None;
    return kind;
}
