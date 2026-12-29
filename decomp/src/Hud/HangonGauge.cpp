#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMagicUpdate.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Event/EventDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Hud/HangonGauge.hpp"
#include "Hud/HangonGaugeEvent.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 data_006A640C;
extern f32 data_006A6410;
extern u8 data_006F7B30[];

void HangonGauge::updateWait()
{
    s32 newFollowTimer;
    if (mIsActive) {
        mPrevRate = mRate;
        mRate = sPlayerMgr->getMagicRate();
        mStateMachine.execute();
        f32 rate = mRate;
        AnimLayout* layout = mLayout;
        s16 index = mProgressAnim.mIndex;
        if (rate < 0.0f) {
            rate = 0.0f;
        } else if (rate > 1.0f) {
            rate = 1.0f;
        }
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        f32 progressFrame = (1.0f - rate) * mProgressFrames;
        animLayoutTrack->mFrame = progressFrame;
        animLayoutTrack->mTransform->mFrame = progressFrame;
        s32 followTimer = mFollowTimer;
        if (followTimer == -1) {
            s32 followFrame = mFollowAnim.getFrame();
            s32 shownFrame = mProgressAnim.getFrame();
            if (followFrame < shownFrame) mFollowAnim.setFrame(toInt(1.0f * mProgressFrames));
        } else {
            if (followTimer > 0x28) {
                if (followTimer >= 0x3C) {
                    mFollowAnim.setFrame(toInt(1.0f * mProgressFrames));
                    newFollowTimer = -1;
                    goto L4D;
                }
                f32 progress = (f32)mProgressAnim.getFrame();
                f32 follow = (f32)mFollowAnim.getFrame();
                mFollowAnim.setFrame(toInt((progress - follow) / (f32)(0x3C - mFollowTimer) + follow));
            }
            newFollowTimer = mFollowTimer + 1;
        L4D:;
            mFollowTimer = newFollowTimer;
        }
    }
}

void HangonGauge::startIn()
{
    LayoutWidget::startIn();
    if (mIsPowerUpWanted == 1) {
        mAppearAnim.showFirstFrame();
        mIsPowerUpWanted = false;
        mIsActive = true;
        mStateMachine.change(cState_EventStart);
    } else {
        EventMgr* sEventMgr2 = sEventMgr;
        if (!sEventMgr2 || !sEventMgr2->isFlagOn(0xEC)) {
            mAppearAnim.showFirstFrame();
            mIsActive = false;
        } else {
            reset();
            mAppearAnim.showLastFrame();
            mIsActive = true;
        }
    }
    mProgressAnim.showFirstFrame();
    mFollowAnim.showFirstFrame();
    mFollowTimer = -1;
}

void HangonGauge::reset()
{
    f32 rate = sPlayerMgr->getMagicRate();
    mPrevRate = rate;
    mRate = rate;
    AnimLayout* layout = mLayout;
    s16 index = mProgressAnim.mIndex;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    f32 progressFrames = mProgressFrames;
    AnimLayoutTrack* tracks = layout->mTracks;
    f32 usedRate = 1.0f - rate;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    tracks->mFrame = usedRate * progressFrames;
    tracks->mTransform->mFrame = usedRate * progressFrames;
    if (!(mRate >= 0.0f)) {
        mStateMachine.change(cState_Minus);
        return;
    }
    mCautionOnOffAnim.showFirstFrame();
    mStateMachine.change(cState_Plus);
}

void HangonGauge::enterPlus()
{

}

void HangonGauge::executeMaskWait()
{

}

void HangonGauge::enterMinus()
{
    mCautionOnOffAnim.mLayout = mLayout;
    mCautionOnOffAnim.mIndex = 9;
    mCautionOnOffAnim.mMode = 0;
    mCautionOnOffAnim.play(1.0f);
    mCautionAnim.play(1.0f);
    mIsCautionOn = true;
}

void HangonGauge::executeEventStart()
{

}

void HangonGauge::enterDownLoop()
{
    mColorAnim.stop();
    mConsumeAnim.stop();
    mColorLoopAnim.play(1.0f);
    mConsumeLoopAnim.play(1.0f);
    mFollowTimer = -1;
}

void HangonGauge::enterDownOnce()
{
    mColorLoopAnim.stop();
    mConsumeLoopAnim.stop();
    AnimLayout* layout = mLayout;
    mColorAnim.mLayout = layout;
    mColorAnim.mIndex = 4;
    mColorAnim.mMode = 0;
    mConsumeAnim.mLayout = layout;
    mConsumeAnim.mIndex = 7;
    mConsumeAnim.mMode = 0;
    mColorAnim.play(1.0f);
    mConsumeAnim.play(1.0f);
    f32 prevRate = mPrevRate;
    if (prevRate < 0.0f) {
        prevRate = 0.0f;
    } else if (prevRate > 1.0f) {
        prevRate = 1.0f;
    }
    mFollowAnim.setFrame(toInt((1.0f - prevRate) * mProgressFrames));
    mFollowTimer = 0;
}

void HangonGauge::requestPowerUpEvent()
{
    if (sEventMgr->request(&mPowerUpEvent, false)) mStateMachine.change(cState_MaskWait);
}

void HangonGauge::exitEventStart(s32 next)
{
    sEventMgr->removeReceiver(&mEventReceiver);
}

void HangonGauge::enterEventStart()
{
    sEventMgr->addReceiver(&mEventReceiver);
}

void HangonGauge::executePlus()
{
    if (mIsCautionOn && !mCautionOnOffAnim.isPlaying()) {
        mCautionAnim.stop();
        mIsCautionOn = false;
    }
    f32 rate = mRate;
    f32 prevRate = mPrevRate;
    if (rate < prevRate) {
        if (prevRate - rate <= 0.01f) {
            mStateMachine.change(cState_DownLoop);
            return;
        }
        mStateMachine.change(cState_DownOnce);
    }
}

HangonGauge::HangonGauge(AnimLayout* parent, const sead::SafeString& name)
    : mPowerUpEvent((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("\213\363\203\103\203\170\203\223\203\147" /* 空イベント */), 0, true)
{
    AnimLayout* layout;
    mStateMachine.mOwner = NULL;
    mAppearAnim.mMode = 0;
    mAppearAnim.mIndex = -1;
    mAppearAnim.mFrame = 0.0f;
    mAppearAnim.mLayout = NULL;
    mProgressAnim.mMode = 0;
    mProgressAnim.mIndex = -1;
    mProgressAnim.mFrame = 0.0f;
    mProgressAnim.mLayout = NULL;
    mFollowAnim.mMode = 0;
    mFollowAnim.mIndex = -1;
    mFollowAnim.mFrame = 0.0f;
    mFollowAnim.mLayout = NULL;
    mColorLoopAnim.mMode = 0;
    mColorLoopAnim.mIndex = -1;
    mColorLoopAnim.mFrame = 0.0f;
    mColorLoopAnim.mLayout = NULL;
    mConsumeLoopAnim.mMode = 0;
    mConsumeLoopAnim.mIndex = -1;
    mConsumeLoopAnim.mFrame = 0.0f;
    mConsumeLoopAnim.mLayout = NULL;
    mColorAnim.mMode = 0;
    mColorAnim.mIndex = -1;
    mColorAnim.mFrame = 0.0f;
    mColorAnim.mLayout = NULL;
    mConsumeAnim.mMode = 0;
    mConsumeAnim.mIndex = -1;
    mConsumeAnim.mFrame = 0.0f;
    mConsumeAnim.mLayout = NULL;
    mCautionOnOffAnim.mMode = 0;
    mCautionOnOffAnim.mIndex = -1;
    mCautionOnOffAnim.mFrame = 0.0f;
    mCautionOnOffAnim.mLayout = NULL;
    mCautionAnim.mMode = 0;
    mCautionAnim.mIndex = -1;
    mCautionAnim.mFrame = 0.0f;
    mCautionAnim.mLayout = NULL;
    mRate = 0.0f;
    mPrevRate = 0.0f;
    mIsActive = false;
    mIsCautionOn = false;
    mIsPowerUpWanted = false;
    mFollowTimer = -1;
    mProgressFrames = 0.0f;
    f32 x = data_006A640C;
    f32 x2 = data_006A6410;
    EventDelegate* eventDelegate = !&mEventReceiver.mDefaultDelegate ? NULL : &mEventReceiver.mDefaultDelegate;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (&mEventReceiver.mDefaultDelegate) {
        eventDelegate->mObject = (ActorBase*)this;
        (f32&)eventDelegate->mFunction = x;
        (f32&)eventDelegate->mAdjust = x2;
        field<s32>(eventDelegate, 0x0) = (s32)data_006F7B30;
    }
    mEventReceiver.mDelegate = eventDelegate;
    layout = new AnimLayout();
    (layout)->createPart(parent, name);
    mLayout = layout;
    mFlags |= 16;
    (layout)->createTracks(0xB);
    (layout)->addTrack(0, "In", NULL);
    (layout)->addTrack(1, "Progress", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Bar_00"))->cstr()));
    (layout)->addTrack(2, "Progress", ((nw::lyt::GroupContainer*)field<s32>(field<s32>(layout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_FollowInd_00"))->cstr()));
    (layout)->addTrack(3, "ColorConsume_Loop", NULL);
    (layout)->addTrack(4, "ColorConsume", NULL);
    (layout)->addTrack(5, "ColorFarlire", NULL);
    (layout)->addTrack(6, "Consume_Loop", NULL);
    (layout)->addTrack(7, "Consume", NULL);
    (layout)->addTrack(8, "Failure", NULL);
    (layout)->addTrack(9, "OnOffCaution", NULL);
    (layout)->addTrack(0xA, "Caution", NULL);
    mAppearAnim.mLayout = layout;
    mAppearAnim.mIndex = 0;
    mAppearAnim.mMode = 0;
    mProgressAnim.mLayout = layout;
    mProgressAnim.mIndex = 1;
    mProgressAnim.mMode = 0;
    s32 v28 = field<s32>(layout, 0xC);
    if ((u32)field<s32>(layout, 0x8) > 1) v28 += 0x38;
    field<u8>(v28, 0x28) = 1;
    mFollowAnim.mLayout = layout;
    mFollowAnim.mIndex = 2;
    mFollowAnim.mMode = 0;
    s32 v29 = field<s32>(layout, 0xC);
    if ((u32)field<s32>(layout, 0x8) > 2) v29 += 0x70;
    field<u8>(v29, 0x28) = 1;
    s16 index = mProgressAnim.mIndex;
    mProgressFrames = field<f32>((u32)field<s32>(layout, 0x8) > (u32)index ? field<s32>(layout, 0xC) + (index * 7 << 3) : field<s32>(layout, 0xC), 0x20);
    mColorLoopAnim.mLayout = layout;
    mColorLoopAnim.mIndex = 3;
    mColorLoopAnim.mMode = 0;
    mConsumeLoopAnim.mLayout = layout;
    mConsumeLoopAnim.mIndex = 6;
    mConsumeLoopAnim.mMode = 0;
    mColorAnim.mLayout = layout;
    mColorAnim.mIndex = 4;
    mColorAnim.mMode = 0;
    mConsumeAnim.mLayout = layout;
    mConsumeAnim.mIndex = 7;
    mConsumeAnim.mMode = 0;
    mCautionOnOffAnim.mLayout = layout;
    mCautionOnOffAnim.mIndex = 9;
    mCautionOnOffAnim.mMode = 0;
    mCautionAnim.mLayout = layout;
    mCautionAnim.mIndex = 0xA;
    mCautionAnim.mMode = 0;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Plus, "cState_Plus", &HangonGauge::enterPlus, &HangonGauge::executePlus, NULL);
    mStateMachine.registerState(cState_DownLoop, "cState_DownLoop", &HangonGauge::enterDownLoop, &HangonGauge::executeDownLoop, NULL);
    mStateMachine.registerState(cState_DownOnce, "cState_DownOnce", &HangonGauge::enterDownOnce, &HangonGauge::executeDownOnce, NULL);
    mStateMachine.registerState(cState_Minus, "cState_Minus", &HangonGauge::enterMinus, &HangonGauge::executeMinus, NULL);
    mStateMachine.registerState(cState_EventStart, "cState_EventStart", &HangonGauge::enterEventStart, &HangonGauge::executeEventStart, &HangonGauge::exitEventStart);
    mStateMachine.registerState(cState_MaskWait, "cState_MaskWait", NULL, &HangonGauge::executeMaskWait, NULL);
    mStateMachine.change(cState_Plus);
}

f32 PlayerMgr::getMagicRate()
{
    return mPlayer->mMagic->getRate();
}
