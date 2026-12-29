#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"

void PlayerCameraTarget::reset()
{
    mHoldFrames = 0;
    mPrevPosition = mPosition;
    mPrevKind = mKind;
    mKind = mStateMgr->getCameraTarget(&mPosition);
}
