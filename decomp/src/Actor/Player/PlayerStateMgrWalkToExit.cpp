#include "Actor/AreaChangeClip.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool PlayerStateMgr::walkToExit(RoomExit* exit, sead::Vector3f* direction, f32 distance)
{
    if ((u16)mState != 0x5F) return false;
    mWalkAngle = exit->mAngle;
    mWalkDistance = distance;
    bool isRequested = mRoomChangeEvent->requestNext(exit, direction, false);
    if (isRequested) isRequested = true;
    return isRequested;
}
