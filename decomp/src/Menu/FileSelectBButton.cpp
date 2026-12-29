#include "Layout/ButtonWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/CompareText.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void FileSelectBButton::updateWait()
{
    mIsDecideStart = false;
    mIsDecideEnd = false;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) != 0 && touchArea->mTouchFrames == 0 && (u8)mStateMachine.mState == 0) playSE(sead::SafeString("SE_S_SELECT"), NULL);
    if ((u8)mStateMachine.mState == 2 && !mDecideAnim.isPlaying()) {
        TouchArea* touchArea2 = mTouchArea;
        mIsKeyDecided = false;
        mIsDecideEnd = true;
        touchArea2->mFlags &= ~2;
        mStateMachine.change(cState_Stanby);
        TouchArea* touchArea3 = mTouchArea;
        touchArea3->mFlags |= 64;
        return;
    }
    ButtonWidget::updateWait();
    if (!mIsDecided && (u8)mStateMachine.mState == 2) {
        TouchArea* touchArea4 = mTouchArea;
        mIsDecided = true;
        mIsDecideStart = true;
        touchArea4->mFlags &= ~64;
    }
    if (mIsKeyDecided && (u8)mStateMachine.mState == 0 && !mSelectAnim.isPlaying()) mStateMachine.change(cState_Decide);
}

FileSelectBButton::FileSelectBButton(AnimLayout* parent, const sead::SafeString& name)
{
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mWaitInOutAnim.mMode = 0;
    mWaitInOutAnim.mIndex = -1;
    mWaitInOutAnim.mFrame = 0.0f;
    mWaitInOutAnim.mLayout = NULL;
    mIsKeyDecided = false;
    mIsDecideStart = false;
    mIsDecideEnd = false;
    AnimLayout* newLayout = new AnimLayout();
    void* layout = newLayout;
    (newLayout)->createPart(parent, name);
    mLayout = (AnimLayout*)layout;
    mFlags |= 16;
    ((AnimLayout*)layout)->createTracks(8);
    ((AnimLayout*)layout)->addTrack(0, "In", NULL);
    ((AnimLayout*)layout)->addTrack(1, "TouchOn", NULL);
    ((AnimLayout*)layout)->addTrack(2, "KeyOn", NULL);
    s32 isOtherButton = 1;
    if (!name.isEqual("L_SetName_00")) isOtherButton = 0;
    if (isOtherButton == 0) {
        ((AnimLayout*)layout)->addTrack(3, "DecideOut", NULL);
    } else {
        ((AnimLayout*)layout)->addTrack(3, "Decide", NULL);
    }
    ((AnimLayout*)layout)->addTrack(4, "Out", NULL);
    ((AnimLayout*)layout)->addTrack(5, "InWait", NULL);
    ((AnimLayout*)layout)->addTrack(6, "Wait", NULL);
    ((AnimLayout*)layout)->addTrack(7, "OutWait", NULL);
    mInLayout = (AnimLayout*)layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = (AnimLayout*)layout;
    mOutAnim = 4;
    mOutMode = 0;
    mReleaseAnim.mLayout = (AnimLayout*)layout;
    mReleaseAnim.mIndex = 1;
    mReleaseAnim.mMode = 1;
    mTouchAnim.mLayout = (AnimLayout*)layout;
    mTouchAnim.mIndex = 1;
    mTouchAnim.mMode = 3;
    mSelectAnim.mLayout = (AnimLayout*)layout;
    mSelectAnim.mIndex = 2;
    mSelectAnim.mMode = 0;
    mDecideAnim.mLayout = (AnimLayout*)layout;
    mDecideAnim.mIndex = 3;
    mDecideAnim.mMode = 0;
    mWaitAnim.mLayout = (AnimLayout*)layout;
    mWaitAnim.mIndex = 6;
    mWaitAnim.mMode = 0;
    connectTouchArea();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
}
