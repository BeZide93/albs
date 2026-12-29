#include "Actor/Object/ObjEventStoneBeauty.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ObjEventStoneBeauty::executeThrowWait()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Throw);
}

void ObjEventStoneBeauty::enterThrowWait()
{
    mFlags |= 2;
    mModel->setVisible(false);
    mShadow->setVisible(false);
}

void ObjEventStoneBeauty::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

void ObjEventStoneBeauty::executeWait()
{

}

ObjEventStoneBeauty::ObjEventStoneBeauty(ActorParam* param)
    : Actor(param)
{
    mStateMachine.mOwner = NULL;
    mModel = createModel(0, 0, 0, true, 0, 0);
    mShadow = createShadow(0);
    mThrowHeight = 0.0f;
    if (!mModel) {
        mIsDead = true;
        return;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_ThrowWait, "cState_ThrowWait", &ObjEventStoneBeauty::enterThrowWait, &ObjEventStoneBeauty::executeThrowWait, NULL);
    mStateMachine.registerState(cState_Throw, "cState_Throw", &ObjEventStoneBeauty::enterThrow, &ObjEventStoneBeauty::executeThrow, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjEventStoneBeauty::enterWait, &ObjEventStoneBeauty::executeWait, NULL);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        mStateMachine.change(cState_ThrowWait);
    }
}

ObjEventStoneBeauty::~ObjEventStoneBeauty()
{

}
