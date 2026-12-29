#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjPendant.hpp"
#include "Types.hpp"

void ObjPendant::executeExist()
{
    f32 y = mBaseHeight + 0.5f;
    mPosition.y = y;
    s32 floatAngle = mFloatAngle;
    f32* sinEntry = &sSinCosTable[((u32)floatAngle >> 0x18) * 4];
    mPosition.y = y + (*sinEntry + sinEntry[1] * ((f32)(u32)(floatAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.25f;
    mFloatAngle = floatAngle + sObjPendantFloatAngleSpeed;
    if (checkHitInRoom(mShape, NULL, 0x100, NULL, NULL)) {
        if (mIsTouchEnabled) {
            mEventStep = 2;
            mModel->setVisible(false);
            updateModel();
            mStateMachine.change(cState_GetDemo);
        }
    } else {
        mIsTouchEnabled = true;
    }
}
