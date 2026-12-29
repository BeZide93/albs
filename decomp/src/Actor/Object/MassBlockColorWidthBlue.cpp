#include "Actor/Object/MassBlockColorWidthBlue.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassBlockColorWidth.hpp"
#include "Actor/Object/MassBlockColorWidthState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Raw.hpp"
#include "Types.hpp"

MassBlockColorWidthBlue::MassBlockColorWidthBlue(ActorParam* param)
    : MassBlockColorWidth(param)
{
    mHalfHeight = getShapeHalfSize(0, 1);
    mOffset = 0.0f;
    mMoveSpeed = 0.19333334f;
    mAlphaRate = 0.06666667f;
    mMoveFrames = 0;
    mState = cMassBlockColorWidthState_Out;
    mUnits.mSize = 0;
    mUnits.mBuffer = NULL;
    createModels(param, 1, 0, 2);
    mMaterial = (mModels.at(0))->findMaterial("mtBlockColor_Blue");
    s32 ptrNum = mModels.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        do {
            ActorModel* model = (u32)ptrNum > (u32)i ? mModels.unsafeAt(i) : NULL;
            model->setPriority(0x24);
            ActorModel* materialModel = mModels.at(i);
            i++;
            s32 material = mMaterial;
            s32 v6 = material * 0x11;
            s32 materialState = (s32)((u8*)materialModel->mMaterialStates->mStates + v6 * 20);
            field<u16>(materialState, 0x0) |= 0x2400;
            ptrNum = mModels.mPtrNum;
        } while (ptrNum > i);
    }
    mState = cMassBlockColorWidthState_Out;
    mIsInverted = true;
    bool isOn = isFlagOn(0);
    if (!isOn) {
        setAlpha(1.0f);
    } else {
        mState = cMassBlockColorWidthState_In;
        setAlpha(0.0f);
    }
    createUnits();
}

MassBlockColorWidthBlue::~MassBlockColorWidthBlue()
{

}
