#include "Actor/TagSwitchPause.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A47E8;
extern s32 data_006A47EC;
extern s32 data_006A47F0;
extern s32 data_006A47F4;

void TagSwitchPause::onEventEnd()
{
    mIsEventRunning = false;
}

void TagSwitchPause::executeOffWait()
{
    if (isFlagOn(0)) mStateMachine.change(cState_OnStart);
}

void TagSwitchPause::executeOnEvent()
{
    u32 time = mPauseTimer.mTime;
    if (time < mPauseTimer.mDuration) {
        mPauseTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_OnEnd);
}

void TagSwitchPause::executeOnStart()
{
    if (!mIsEventRunning) return;
    mStateMachine.change(cState_OnEvent);
}

void TagSwitchPause::onEventStart()
{
    mIsEventRunning = true;
}

void TagSwitchPause::executeOffEvent()
{
    u32 time = mPauseTimer.mTime;
    if (time < mPauseTimer.mDuration) {
        mPauseTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_OffEnd);
}

void TagSwitchPause::executeOffStart()
{
    if (!mIsEventRunning) return;
    mStateMachine.change(cState_OffEvent);
}

void TagSwitchPause::enterOnEnd()
{
    mEvent->requestEnd(0);
}

void TagSwitchPause::enterOffEnd()
{
    mEvent->requestEnd(0);
}

void TagSwitchPause::enterOnWait()
{

}

void TagSwitchPause::enterOffWait()
{

}

void TagSwitchPause::enterOnEvent()
{
    sead::ListNode* nextNode;
    CameraEvent* event = mEvent;
    sead::ListNode* next = event->mActiveActors.mStartEnd.mNext;
    if ((s32)next != (s32)&event->mActiveActors) {
        do {
            nextNode = next->mNext;
            next->erase();
            event->mActiveActors.mCount--;
            field<s32>(next, -0x4) = (s32)event->mFreeNode;
            event->mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = nextNode;
        } while ((s32)nextNode != (s32)&event->mActiveActors);
    }
    u8 linkCount = mLinkCount;
    for (s32 i = 0; i < linkCount; i++) {
        s16 links = mLinks[i * 3];
        if (links > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
            if (actorBase) mEvent->addActiveActor(actorBase->mId);
        }
    }
    s16 args = mArgs[0];
    mPauseTimer.mDuration = args;
    if (args == 0) {
        mPauseTimer.mRate = 0.0f;
    } else {
        mPauseTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mPauseTimer.mTime = 0;
}

void TagSwitchPause::enterOnStart()
{
    mIsEventPending = true;
}

void TagSwitchPause::enterOffEvent()
{
    sead::ListNode* nextNode;
    CameraEvent* event = mEvent;
    sead::ListNode* next = event->mActiveActors.mStartEnd.mNext;
    if ((s32)next != (s32)&event->mActiveActors) {
        do {
            nextNode = next->mNext;
            next->erase();
            event->mActiveActors.mCount--;
            field<s32>(next, -0x4) = (s32)event->mFreeNode;
            event->mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = nextNode;
        } while ((s32)nextNode != (s32)&event->mActiveActors);
    }
    u8 linkCount = mLinkCount;
    for (s32 i = 0; i < linkCount; i++) {
        s16 links = mLinks[i * 3];
        if (links > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
            if (actorBase) mEvent->addActiveActor(actorBase->mId);
        }
    }
    s16 args = mArgs[1];
    mPauseTimer.mDuration = args;
    if (args == 0) {
        mPauseTimer.mRate = 0.0f;
    } else {
        mPauseTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mPauseTimer.mTime = 0;
}

void TagSwitchPause::enterOffStart()
{
    mIsEventPending = true;
}

void TagSwitchPause::onEventCalc(Event* event)
{
    if (mIsEventPending) {
        CameraEvent* event2 = mEvent;
        if (event2->requestWithoutCamera(false)) mIsEventPending = false;
    }
}

bool TagSwitchPause::isInRange()
{
    return true;
}

void TagSwitchPause::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (!events) return;
    events->update(true, (f32)(u32)newTimer);
}

TagSwitchPause::TagSwitchPause(ActorParam* param)
    : Actor(param)
{
    mStateMachine.mOwner = NULL;
    mPauseTimer.mDuration = 0xFFFF;
    mPauseTimer.mRate = 0.000015259022f;
    mPauseTimer.mTime = 0;
    mEvent = NULL;
    s32 v = data_006A47E8;
    s32 v2 = data_006A47EC;
    mEventStartDelegate.mOwner = this;
    mEventStartDelegate.mFunction[0] = v;
    mEventStartDelegate.mFunction[1] = v2;
    s32 v4 = data_006A47F0;
    s32 v3 = data_006A47F4;
    mEventEndDelegate.mOwner = this;
    mEventEndDelegate.mFunction[0] = v4;
    mEventEndDelegate.mFunction[1] = v3;
    mIsEventPending = false;
    mIsEventRunning = false;
    mEvent = new CameraEvent("\203\130\203\103\203\142\203\140\212\304\216\213\203\136\203\117\203\103\203\170\203\223\203\147" /* スイッチ監視タグイベント */, mId, 0, true);
    mEvent->mStartCallback = (EventCallback*)&mEventStartDelegate;
    mEvent->mEndCallback = (EventCallback*)&mEventEndDelegate;
    registerEventReceiver();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_OffWait, "cState_OffWait", &TagSwitchPause::enterOffWait, &TagSwitchPause::executeOffWait, NULL);
    mStateMachine.registerState(cState_OnStart, "cState_OnStart", &TagSwitchPause::enterOnStart, &TagSwitchPause::executeOnStart, NULL);
    mStateMachine.registerState(cState_OnEvent, "cState_OnEvent", &TagSwitchPause::enterOnEvent, &TagSwitchPause::executeOnEvent, NULL);
    mStateMachine.registerState(cState_OnEnd, "cState_OnEnd", &TagSwitchPause::enterOnEnd, &TagSwitchPause::executeOnEnd, NULL);
    mStateMachine.registerState(cState_OnWait, "cState_OnWait", &TagSwitchPause::enterOnWait, &TagSwitchPause::executeOnWait, NULL);
    mStateMachine.registerState(cState_OffStart, "cState_OffStart", &TagSwitchPause::enterOffStart, &TagSwitchPause::executeOffStart, NULL);
    mStateMachine.registerState(cState_OffEvent, "cState_OffEvent", &TagSwitchPause::enterOffEvent, &TagSwitchPause::executeOffEvent, NULL);
    mStateMachine.registerState(cState_OffEnd, "cState_OffEnd", &TagSwitchPause::enterOffEnd, &TagSwitchPause::executeOffEnd, NULL);
    if (!isFlagOn(0)) {
        mStateMachine.change(cState_OffWait);
    } else {
        mStateMachine.change(cState_OnWait);
    }
}

TagSwitchPause::~TagSwitchPause()
{

}
