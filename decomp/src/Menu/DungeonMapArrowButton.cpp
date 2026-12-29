#include "Menu/DungeonMapArrowButton.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TouchButton::enableTouch()
{
    if ((u8)mStateMachine.mState != cState_Invalid) {
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags |= 64;
        mIsTouchEnabled = true;
    }
}

void TouchButton::enterPop()
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    if (!mIsPopInside) {
        playCancel();
        playOwnSE("SE_S_CANCEL", NULL, 0);
        return;
    }
    playDecide();
    playOwnSE("SE_S_DECIDE", NULL, 0);
    mIsDecideStarted = true;
}

void TouchButton::executeInvalid()
{

}

void DungeonMapArrowButton::onHidden()
{
    TouchButton::onHidden();
    disableTouch();
}

void TouchButton::disableTouch()
{
    if ((u8)mStateMachine.mState != cState_Invalid) {
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags &= ~64;
        mIsTouchEnabled = false;
    }
}

void DungeonMapArrowButton::updateWait()
{
    mIsRepeated = false;
    if (sEventMgr->mCurrent || (mTouchArea->mFlags & 8) == 0) {
        mRepeatTimer = 8;
    } else {
        s32 timer = mRepeatTimer - 1;
        mRepeatTimer = timer;
        if (timer == 0) {
            mIsRepeated = true;
            mRepeatTimer = 8;
            mHasRepeated = true;
        }
    }
    TouchButton::updateWait();
}

void DungeonMapArrowButton::startWait()
{
    enableTouch();
    mHasRepeated = false;
    mRepeatTimer = 8;
}

void DungeonMapArrowButton::playPush()
{
    mTouchAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 2;
    mTouchAnim.mMode = 3;
    mTouchAnim.play(1.0f);
    mEnableAnim.showLastFrame();
    mDisableAnim.stop();
}

void DungeonMapArrowButton::playCancel()
{
    mTouchAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 2;
    mTouchAnim.mMode = 1;
    mTouchAnim.play(1.0f);
    mEnableAnim.showLastFrame();
    mDisableAnim.stop();
}

void DungeonMapArrowButton::playDecide()
{
    mTouchAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 3;
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
    mEnableAnim.showLastFrame();
    mDisableAnim.stop();
}

void DungeonMapArrowButton::showIdle()
{
    mTouchAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 2;
    mTouchAnim.mMode = 1;
    mTouchAnim.play(1.0f);
    mEnableAnim.showLastFrame();
    mDisableAnim.stop();
    mHasRepeated = false;
}

void DungeonMapArrowButton::showInvalid()
{
    mTouchAnim.stop();
    mTouchAnim.mLayout = mLayout;
    mTouchAnim.mIndex = 2;
    mTouchAnim.mMode = 3;
    mTouchAnim.play(1.0f);
    mEnableAnim.stop();
    mDisableAnim.showLastFrame();
}

DungeonMapArrowButton::DungeonMapArrowButton(AnimLayout* parent, const sead::SafeString& name)
{
    AnimLayout* p2;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mEnableAnim.mMode = 0;
    mEnableAnim.mIndex = -1;
    mEnableAnim.mFrame = 0.0f;
    mEnableAnim.mLayout = NULL;
    mDisableAnim.mMode = 0;
    mDisableAnim.mIndex = -1;
    mDisableAnim.mFrame = 0.0f;
    mDisableAnim.mLayout = NULL;
    mMaskAnim.mMode = 0;
    mMaskAnim.mIndex = -1;
    mMaskAnim.mFrame = 0.0f;
    mMaskAnim.mLayout = NULL;
    mIsRepeated = false;
    mHasRepeated = false;
    mRepeatTimer = 8;
    mPriority = 0x81;
    p2 = new AnimLayout();
    (p2)->createPart(parent, name);
    mLayout = p2;
    mFlags |= 16;
    (p2)->createTracks(5);
    (p2)->addTrack(0, "Enable", NULL);
    (p2)->addTrack(1, "Disable", NULL);
    (p2)->addTrack(2, "TouchOnOff", NULL);
    (p2)->addTrack(3, "TouchDecide", NULL);
    (p2)->addTrack(4, "Mask", NULL);
    mEnableAnim.mLayout = p2;
    mEnableAnim.mIndex = 0;
    mEnableAnim.mMode = 0;
    mDisableAnim.mLayout = p2;
    mDisableAnim.mIndex = 1;
    mDisableAnim.mMode = 0;
    mMaskAnim.mLayout = p2;
    mMaskAnim.mIndex = 4;
    mMaskAnim.mMode = 0;
    connectTouchArea();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
}
