#include "Actor/Object/ObjVolcanicBomb.hpp"
#include "Types.hpp"

void ObjVolcanicBomb::executeDelete()
{
    mPosition.setAdd(mPosition, mVelocity);
    s32 v = mFrames - 1;
    mFrames = v;
    if (v == 0) {
        if (mIsCopy) {
            mIsDead = true;
        } else {
            mStateMachine.change(cState_Wait);
        }
    }
}

void ObjVolcanicBomb::executeRegist()
{
    if (joinGroup()) mStateMachine.change(cState_Wait);
}
