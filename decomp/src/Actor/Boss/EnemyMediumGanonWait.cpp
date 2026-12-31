#include "Actor/ActorBase.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/EnemyMediumGanonWait.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/WaitEvent.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern f32 data_006A6CD8;
extern f32 data_006A6CDC;
extern f32 data_006A6CE0;
extern f32 data_006A6CE4;
extern f32 data_006A6CE8;
extern f32 data_006A6CEC;
extern u8 data_006F7B60[];

EnemyMediumGanonWait::EnemyMediumGanonWait(EnemyMediumGanon* owner)
    : mWaitEvent(new WaitEvent(0, 6))
{
    mOwner = owner;
    f32 x5 = data_006A6CD8;
    f32 x6 = data_006A6CDC;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (&mEventReceiver.mDefaultDelegate) {
        mEventReceiver.mDefaultDelegate.mObject = (ActorBase*)this;
        (f32&)mEventReceiver.mDefaultDelegate.mFunction = x5;
        (f32&)mEventReceiver.mDefaultDelegate.mAdjust = x6;
        field<s32>(this, 0x30) = (s32)data_006F7B60;
    }
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
    f32 x11 = data_006A6CE0;
    f32 x12 = data_006A6CE4;
    mStartDelegate.mOwner = this;
    (f32&)mStartDelegate.mFunction[0] = x11;
    (f32&)mStartDelegate.mFunction[1] = x12;
    f32 x13 = data_006A6CE8;
    f32 x14 = data_006A6CEC;
    mEndDelegate.mOwner = this;
    (f32&)mEndDelegate.mFunction[0] = x13;
    (f32&)mEndDelegate.mFunction[1] = x14;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mFrames = 0;
    unk7C = 0;
    mWaitEvent->mStartCallback = (EventCallback*)&mStartDelegate;
    mWaitEvent->mEndCallback = (EventCallback*)&mEndDelegate;
    sEventMgr->addReceiver(&mEventReceiver);
}

EnemyMediumGanonWait::~EnemyMediumGanonWait()
{
    if (mEventReceiver.mIsRegistered) {
        sead::ListImpl* list = mEventReceiver.mList;
        if (list) {
            mEventReceiver.mList = NULL;
            mEventReceiver.mListNode.erase();
            list->mCount--;
        }
        mEventReceiver.mIsRegistered = false;
    }
}
