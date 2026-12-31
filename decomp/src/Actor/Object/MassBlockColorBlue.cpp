#include "Actor/Object/MassBlockColorBlue.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassBlockColorBase.hpp"
#include "Actor/Object/MassBlockColorState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Raw.hpp"
#include "Types.hpp"

MassBlockColorBlue::MassBlockColorBlue(ActorParam* param)
    : MassBlockColorBase(param)
{
    mHalfHeight = getShapeHalfSize(0, 1);
    mOffsetY = 0.0f;
    mPrevOffsetY = 0.0f;
    mMoveSpeed = 0.16333334f;
    mRatePerFrame = 0.06666667f;
    mMoveFrames = 0;
    mState = cMassBlockColorState_Up;
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    mIsLiftingPlayer = false;
    createModels(param, 1, 0, 3);
    mColorMaterial = (mModels.at(0))->findMaterial("mtBlockColor_Blue");
    s32 ptrNum = mModels.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        do {
            ActorModel* model = (u32)ptrNum > (u32)i ? mModels.unsafeAt(i) : NULL;
            model->setPriority(0x24);
            ActorModel* litModel = mModels.at(i);
            i++;
            s32 colorMaterial = mColorMaterial;
            s32 v6 = colorMaterial * 0x11;
            s32 materialState = (s32)((u8*)litModel->mMaterialStates->mStates + v6 * 20);
            field<u16>(materialState, 0x0) |= 0x2400;
            ptrNum = mModels.mPtrNum;
        } while (ptrNum > i);
    }
    mState = cMassBlockColorState_Up;
    mIsInverted = true;
    bool isDown = isFlagOn(0);
    if (!isDown) {
        setColorRate(1.0f);
    } else {
        mState = cMassBlockColorState_Down;
        setColorRate(0.0f);
    }
    createUnits();
}

MassBlockColorBlue::~MassBlockColorBlue()
{

}
