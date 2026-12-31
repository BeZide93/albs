#include "Actor/Object/MassBlockColorRed.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassBlockColorBase.hpp"
#include "Actor/Object/MassBlockColorState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Raw.hpp"
#include "Types.hpp"

MassBlockColorRed::MassBlockColorRed(ActorParam* param)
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
    createModels(param, 1, 0, 0);
    mColorMaterial = (mModels.at(0))->findMaterial("mtBlockColor_Red");
    s32 ptrNum = mModels.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        do {
            ActorModel* actorModel = (u32)ptrNum > (u32)i ? mModels.unsafeAt(i) : NULL;
            actorModel->setPriority(0x24);
            ActorModel* actorModel2 = mModels.at(i);
            i++;
            s32 colorMaterial = mColorMaterial;
            s32 stateOffset = colorMaterial * 0x11;
            s32 materialState = (s32)((u8*)actorModel2->mMaterialStates->mStates + stateOffset * 20);
            field<u16>(materialState, 0x0) |= 0x2400;
            ptrNum = mModels.mPtrNum;
        } while (ptrNum > i);
    }
    mState = cMassBlockColorState_Down;
    mIsInverted = false;
    bool isOn = isFlagOn(0);
    if (!isOn) {
        setColorRate(0.0f);
    } else {
        mState = cMassBlockColorState_Up;
        setColorRate(1.0f);
    }
    createUnits();
}

MassBlockColorRed::~MassBlockColorRed()
{

}
