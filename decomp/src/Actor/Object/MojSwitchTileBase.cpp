#include "Actor/Object/MojSwitchTileBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Map/MojSwitchTileType.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchStepBase.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

void MojSwitchTileBase::calc()
{
    SwitchStepBase::calc();
}

MojSwitchTileBase::MojSwitchTileBase(ActorParam* param)
    : MojSwitchTileType(param)
{
    mRadius = 0.5f;
    mHeight = 0.5f;
    mPressFrames = 5;
    mHasPressedMesh = true;
    initFromFlag();
}

void SwitchStepBase::initFromFlag()
{
    u8 flagKinds = mFlagKinds[0];
    MapMgr* mapMgr = sMapMgr;
    u16 flagNums = mFlagNums[0];
    if (!mIsReleasable) {
        bool isOn = mapMgr->isFlagOn(flagNums, flagKinds);
        if (isOn) {
            mState = 1;
            showPressed(true);
        }
    } else {
        bool isOn2 = mapMgr->isFlagOn(flagNums, flagKinds);
        if (isOn2) sMapMgr->setFlag(mFlagNums[0], mFlagKinds[0], !mFlagValue ? 1 : 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}
