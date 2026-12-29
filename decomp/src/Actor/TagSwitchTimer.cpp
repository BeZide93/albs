#include "Actor/TagSwitchTimer.hpp"

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void TagSwitchTimer::enterWait()
{

}

void TagSwitchTimer::enterCount()
{
    s32 quarterFrames = mArgs[0] * 0xF;
    mTimer.mDuration = quarterFrames << 2;
    if (quarterFrames << 2 == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)(quarterFrames << 2);
    }
    mTimer.mTime = 0;
}

bool TagSwitchTimer::isInRange()
{
    return true;
}

void TagSwitchTimer::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (!events) return;
    events->update(true, (f32)(u32)newTimer);
}

void TagSwitchTimer::executeWait()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Count);
}

TagSwitchTimer::TagSwitchTimer(ActorParam* param)
    : Actor(param)
{
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        mTimer.mDuration = 0xFFFF;
        mTimer.mRate = 0.000015259022f;
        mTimer.mTime = 0;
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 2;
        mStateMachine.initialize(this, 2);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &TagSwitchTimer::enterWait, &TagSwitchTimer::executeWait, NULL);
        mStateMachine.registerState(cState_Count, "cState_Count", &TagSwitchTimer::enterCount, &TagSwitchTimer::executeCount, NULL);
        mStateMachine.change(cState_Wait);
    }
}

TagSwitchTimer::~TagSwitchTimer()
{

}
