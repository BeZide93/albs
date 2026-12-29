#include "Actor/Object/TagEventTalk.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void TagEventTalk::onEventCalc(Event* event)
{
    s32 option[1];
    if (mIsAutoTalkRequested) {
        initTalkOption((u8*)option);
        field<u8>(option, 0x0) = 1;
        if (mAutoTalkEvent.TalkEvent::requestTalk(NULL, (u8*)option, mModelName)) {
            mIsAutoTalkRequested = false;
            mAutoTalkEvent.mTalker = &mAutoTalker;
            mStateMachine.change(cState_Event);
        }
    }
}

void TagEventTalk::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (!events) return;
    events->update(true, (f32)(u32)newTimer);
}

void TagEventTalk::executeEnd()
{

}

void TagEventTalk::executeWait()
{
    if (!isFlagOn(1)) {
        if ((u16)mArgs[1] == 0) {
            if (isFlagOn(0)) return;
        } else if (mFlagNums[0] != 0 && isFlagOn(0)) {
            return;
        }
        if (!mIsAutoTalkRequested) mIsAutoTalkRequested = true;
        return;
    }
    mStateMachine.change(cState_End);
}

TagEventTalk::TagEventTalk(ActorParam* param)
    : TalkActor(param, 0xB), mAutoTalker(this)
{
    mStateMachine.mOwner = NULL;
    mIsAutoTalkRequested = false;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &TagEventTalk::executeWait, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", NULL, &TagEventTalk::executeEvent, NULL);
    mStateMachine.registerState(cState_End, "cState_End", NULL, &TagEventTalk::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    if (!isFlagOn(1)) {
        if ((u16)mArgs[1] == 0) {
            if (isFlagOn(0)) goto L12B;
        } else if (mFlagNums[0] != 0 && isFlagOn(0)) {
            goto L12B;
        }
        if (!mIsAutoTalkRequested) mIsAutoTalkRequested = true;
    } else {
        mStateMachine.change(cState_End);
    }
L12B:;
    registerEventReceiver();
}

TagEventTalk::~TagEventTalk()
{
    if ((u8)mStateMachine.mState == cState_Event && (u16)mArgs[0] == 0) setFlag(1, true);
}

s32 TagEventTalk::getAction(ActionInfo* info)
{
    return 0;
}

sead::SafeString* TagEventTalk::getEventPlayerName()
{
    return &sEmptyString;
}
