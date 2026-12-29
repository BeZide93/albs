#include "Actor/Object/ObjGoroIwa.hpp"
#include "Math/Vector.hpp"

void ObjGoroIwa::executeWait2()
{
    sead::Vector3f startVelocity;
    if (mStartDelay <= 0) {
        mStartDelay = mArgs[2];
        mStateMachine.change(cState_RailTrail);
        startVelocity.setMul(mRailDirection, 0.05f);
        mVelocity = startVelocity;
    }
}
