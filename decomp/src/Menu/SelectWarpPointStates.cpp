#include "Menu/SelectWarpPointStates.hpp"

#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/SelectWarpPoint.hpp"
#include "Menu/SelectWarpPointArrow.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SelectWarpPoint::enterWait()
{
    mNameAnim.stop();
}

void SelectWarpPoint::executeTouchOut()
{
    if (!mNameAnim.isPlaying()) mStateMachine.change(cState_TouchIn);
}

void SelectWarpPoint::enterDecide()
{
    mNameAnim.finish();
    mDecideAnim.play(1.0f);
}

void SelectWarpPoint::executeScrollLeft()
{
    if (!mNameAnim.isPlaying()) {
        if (*mNextPointName.mStringTop == 0) {
            mStateMachine.change(cState_Wait);
        } else {
            copyText(&mPrevPointName, mPointName, -1);
            copyText(&mPointName, mNextPointName, -1);
            *((char16*)mNextPointName.mStringTop) = 0;
            enterScrollLeft();
        }
    }
    if (*mNextPointName.mStringTop == 0) return;
    mNameAnim.setRate(3.0f);
}

// While the last name still scrolls the same way, the new one waits in mNextPointName.
void SelectWarpPoint::showPoint(const sead::SafeString& file, const sead::SafeString& label, WarpPointScroll scroll)
{
    MessageInfo message;
    message.mIndex = -1;
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    if (sMessageMgr->getMessage(&message, file, label)) {
        if ((u8)mState == 0 && (u8)mNextState == 0) {
            message.copyText(&mPrevPointName);
            message.copyText(&mPointName);
            GameTextBox* leftNameText = mLeftNameText;
            s32 v5 = mPointName.calcLength();
            const char16* p = mPointName.cstr();
            leftNameText->setString(p, 0, (u16)v5);
            GameTextBox* rightNameText = mRightNameText;
            s32 v8 = mPointName.calcLength();
            const char16* p2 = mPointName.cstr();
            rightNameText->setString(p2, 0, (u16)v8);
            mNextState = 1;
            return;
        }
        if (scroll == cWarpPointScroll_Right) {
            SelectWarpPointArrow* rightArrow = mRightArrow;
            if ((u8)rightArrow->mStateMachine.mState != cState_ScrollLeft) rightArrow->mStateMachine.change(SelectWarpPointArrow::cState_OnAnim);
            s8 state = mStateMachine.mState;
            if (state == 0) {
                copyText(&mPrevPointName, mPointName, -1);
                message.copyText(&mPointName);
                mStateMachine.change(cState_ScrollRight);
                return;
            }
            if (state == 2) {
                copyText(&mPrevPointName, mPointName, -1);
                message.copyText(&mPointName);
                *((char16*)mNextPointName.mStringTop) = 0;
                mStateMachine.change(cState_ScrollRight);
                return;
            }
            if (state != 1 || *mNextPointName.mStringTop != 0) return;
        } else {
            if (scroll != cWarpPointScroll_Left) {
                copyText(&mPrevPointName, mPointName, -1);
                message.copyText(&mPointName);
                *((char16*)mNextPointName.mStringTop) = 0;
                mStateMachine.change(cState_TouchOut);
                return;
            }
            SelectWarpPointArrow* leftArrow = mLeftArrow;
            if ((u8)leftArrow->mStateMachine.mState != cState_ScrollLeft) leftArrow->mStateMachine.change(SelectWarpPointArrow::cState_OnAnim);
            s8 state2 = mStateMachine.mState;
            if (state2 == 0) {
                copyText(&mPrevPointName, mPointName, -1);
                message.copyText(&mPointName);
                mStateMachine.change(cState_ScrollLeft);
                return;
            }
            if (state2 == 1) {
                copyText(&mPrevPointName, mPointName, -1);
                message.copyText(&mPointName);
                *((char16*)mNextPointName.mStringTop) = 0;
                mStateMachine.change(cState_ScrollLeft);
                return;
            }
            if (state2 != 2 || *mNextPointName.mStringTop != 0) return;
        }
        message.copyText(&mNextPointName);
    }
}

void SelectWarpPoint::enterTouchIn()
{
    GameTextBox* leftNameText = mLeftNameText;
    s32 leftLength = mPointName.calcLength();
    const char16* leftName = mPointName.cstr();
    leftNameText->setString(leftName, 0, (u16)leftLength);
    GameTextBox* rightNameText = mRightNameText;
    s32 rightLength = mPointName.calcLength();
    const char16* rightName = mPointName.cstr();
    rightNameText->setString(rightName, 0, (u16)rightLength);
    mNameAnim.finish();
    mNameAnim.mLayout = mLayout;
    mNameAnim.mIndex = 5;
    mNameAnim.mMode = 0;
    mNameAnim.play(1.0f);
}

void SelectWarpPoint::executeScrollRight()
{
    if (!mNameAnim.isPlaying()) {
        if (*mNextPointName.mStringTop == 0) {
            mStateMachine.change(cState_Wait);
        } else {
            copyText(&mPrevPointName, mPointName, -1);
            copyText(&mPointName, mNextPointName, -1);
            *((char16*)mNextPointName.mStringTop) = 0;
            enterScrollRight();
        }
    }
    if (*mNextPointName.mStringTop == 0) return;
    mNameAnim.setRate(3.0f);
}

void SelectWarpPoint::enterTouchOut()
{
    mNameAnim.finish();
    mNameAnim.mLayout = mLayout;
    mNameAnim.mIndex = 4;
    mNameAnim.mMode = 0;
    mNameAnim.play(1.0f);
}
