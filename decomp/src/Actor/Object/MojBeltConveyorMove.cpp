#include "Actor/Object/MojBeltConveyor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

F3 MojBeltConveyor::getMove()
{
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    if (mIsMoving) {
        f32 angleSin = mAngleSin;
        f32 speed = mSpeed;
        f32 angleCos = mAngleCos;
        if ((u8)mStateMachine.mState == cState_Back) {
            x = -(speed * angleSin);
            z = -(speed * angleCos);
        } else {
            x = speed * angleSin;
            z = speed * angleCos;
        }
    }
    return pack(x, y, z);
}
