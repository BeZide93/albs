#include "Actor/Object/ObjEyeBall.hpp"

void ObjEyeBall::enterCarry()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mMoveTimer.mDuration = 4;
    mMoveTimer.mRate = 0.25f;
    mMoveTimer.mTime = 0;
}
