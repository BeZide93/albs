#include "Layout/ButtonWidget.hpp"

#include "Actor/EventPlayer.hpp"
#include "Layout/FileSelectButtonBase.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ButtonWidget::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ButtonWidget::connectTouchArea()
{
    AnimLayout* layout = mLayout;
    if (!layout) return;
    mTouchArea->connect(this, layout);
}

void ButtonWidget::init(const sead::SafeString& name, LayoutTextSearcher* textSearcher)
{
    LayoutWidget::init(name, textSearcher);
    AnimLayout* layout = mLayout;
    if (!layout) return;
    mTouchArea->connect(this, layout);
}

void FileSelectButtonBase::onHidden()
{
    mTouchArea->reset();
    mTouchArea->mFlags &= ~0x40;
    mIsKeyDecided = false;
    ButtonWidget::onHidden();
}

void ButtonWidget::onHidden()
{
    mIsDecided = false;
    mTouchArea->reset();
    mStateMachine.change(cState_Stanby);
}

ButtonWidget::ButtonWidget()
{
    mReleaseAnim.mMode = 0;
    mReleaseAnim.mIndex = -1;
    mReleaseAnim.mFrame = 0.0f;
    mReleaseAnim.mLayout = NULL;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mSelectAnim.mMode = 0;
    mSelectAnim.mIndex = -1;
    mSelectAnim.mFrame = 0.0f;
    mSelectAnim.mLayout = NULL;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mIsDecided = false;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Stanby, "cState_Stanby", &ButtonWidget::enterStanby, &ButtonWidget::executeStanby, NULL);
    mStateMachine.registerState(cState_Select, "cState_Select", &ButtonWidget::enterSelect, &ButtonWidget::executeSelect, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &ButtonWidget::enterDecide, &ButtonWidget::executeDecide, NULL);
    mStateMachine.change(cState_Stanby);
    mTouchArea = new TouchArea();
}

// updateWait of two of the children; a flag of theirs at A8 presses the button without a touch.
void FileSelectButtonBase::updateWait()
{
    if ((mTouchArea->mFlags & 8) != 0 && mTouchArea->mTouchFrames == 0 && mStateMachine.mState == cState_Stanby) playSE("SE_S_SELECT", NULL);
    if (mStateMachine.mState == cState_Decide && !mDecideAnim.isPlaying()) {
        mNextState = 0;
        return;
    }
    ButtonWidget::updateWait();
    if (!mIsDecided && mStateMachine.mState == cState_Decide) {
        mIsDecided = true;
        mTouchArea->mFlags &= ~0x40;
    }
    if (mIsKeyDecided && mStateMachine.mState == cState_Stanby && !mSelectAnim.isPlaying()) mStateMachine.change(cState_Decide);
}

// startIn of the same two children.
void FileSelectButtonBase::startIn()
{
    TouchArea* touchArea = mTouchArea;
    mIsKeyDecided = false;
    touchArea->mFlags &= ~2;
    mTouchAnim.stop();
    mSelectAnim.stop();
    mDecideAnim.stop();
    mStateMachine.change(cState_Stanby);
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags |= 64;
    InOutWidget::startIn();
}
