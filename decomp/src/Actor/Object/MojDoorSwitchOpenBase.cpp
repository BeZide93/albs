#include "Actor/Object/MojDoorSwitchOpenBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Event/Event.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

void MojDoorSwitchOpenBase::onEventCalc(Event* event)
{
    if (mIsEventWanted && requestEvent(0x28)) mIsEventWanted = false;
}

void MojDoorSwitchOpenBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 time = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = time;
    if (!events) return;
    events->update(true, (f32)(u32)time);
}

void MojDoorSwitchOpenBase::executeOpen()
{
    updateAnims();
    mModel->updateMatrix();
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

MojDoorSwitchOpenBase::MojDoorSwitchOpenBase(ActorParam* param)
    : SwitchDoorBase(param)
{
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mIsEventWanted = false;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        initAnimator(1);
        setAnimResource(0, sMojDoorSwitchWindAnimNames[0]);
        startAnimator();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 2;
        mStateMachine.initialize(this, 2);
        mStateMachine.registerState(cState_CloseStay, "cState_CloseStay", NULL, &MojDoorSwitchOpenBase::executeCloseStay, NULL);
        mStateMachine.registerState(cState_Open, "cState_Open", &MojDoorSwitchOpenBase::enterOpen, &MojDoorSwitchOpenBase::executeOpen, NULL);
        mStateMachine.change(cState_CloseStay);
        registerEventReceiver();
        mFlags |= 4;
    }
}
