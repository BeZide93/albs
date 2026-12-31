#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Input/ControllerBase.hpp"
#include "Input/Pad.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpChoices.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void WarpChoices::executeAddPoint()
{

}

void WarpChoices::enterWait()
{
    if ((u8)mStateMachine.mPrevState == cState_Invalid) showIcons();
    AnimTouchButton* backButton = mBackButton;
    if ((u8)backButton->mState == 0 && (u8)backButton->mNextState == 0) {
        mBackOutAnim.stop();
        mBackInAnim.play(1.0f);
        mBackButton->mNextState = 1;
    }
    AnimTouchButton* oKButton = mOKButton;
    if ((u8)oKButton->mState == 3 && (u8)oKButton->mNextState == 3) {
        mOKInAnim.stop();
        mOKOutAnim.play(1.0f);
        mOKButton->requestOut();
    }
    AnimTouchButton* cancelButton = mCancelButton;
    if ((u8)cancelButton->mState == 3 && (u8)cancelButton->mNextState == 3) {
        mCancelInAnim.stop();
        mCancelOutAnim.play(1.0f);
        mCancelButton->requestOut();
    }
    if (mIconNum == 0) {
        mInformationAnim.mLayout = mLayout;
        mInformationAnim.mIndex = 6;
        mInformationAnim.mMode = 0;
        mInformationAnim.play(1.0f);
    }
    mSelectedIcon = -1;
}

void WarpChoices::executeSelected()
{
    WarpButton* canceledButton;
    AnimTouchButton* cancelButton;
    s32 nextRepeatTimer;
    s16 selectedIcon3;
    s32 isTouched = 0;
    s32 index = isTouched;
    s32 newTimer = isTouched;
    for (;;) {
        if (mSelectedIcon != index) {
            TouchArea* touchArea = mButtons[safeIndex(index, 0xD)]->mTouchArea;
            if ((touchArea->mFlags & 8) != 0 && touchArea->mTouchFrames == 0) {
                for (s32 i = 0; i < 0xD; i++) {
                    if (index != i) {
                        WarpButton** p = &mButtons[safeIndex(i, 0xD)];
                        if ((*p)->mIsSelected) {
                            WarpButton* button = mButtons[safeIndex(i, 0xD)];
                            if (button->mIsSelected) button->mStateMachine.change(WarpButton::cState_Cancel);
                        }
                    }
                }
            }
            WarpButton** p2 = &mButtons[safeIndex(index, 0xD)];
            if (((*p2)->mTouchArea->mFlags & 16) != 0) {
                mBalloonIndex = 1 - mBalloonIndex;
                for (s32 j = 0; j < 0xD; j++) {
                    if (index != j) {
                        u8 balloonIndex = mBalloonIndex;
                        mButtons[safeIndex(j, 0xD)]->mBalloon = mBalloons[safeIndex(balloonIndex, 2)];
                    }
                }
                mSelectedIcon = index;
                playSelectSE(mButtons[safeIndex(index, 0xD)]);
                return;
            }
            WarpButton** p3 = &mButtons[safeIndex(index, 0xD)];
            if ((*p3)->mIsTouchCanceled) {
                s16 selectedIcon = mSelectedIcon;
                WarpButton* selectedButton = mButtons[safeIndex(selectedIcon, 0xD)];
                selectedButton->mScroll = 2;
                selectedButton->mStateMachine.change(WarpButton::cState_KeyOn);
            }
        } else {
            WarpButton** p4 = &mButtons[safeIndex(index, 0xD)];
            if ((u8)(*p4)->mStateMachine.mState == cState_FadeOutIcon) {
                mIsDecidedWithoutButton = true;
                s8 state = mStateMachine.mState;
                if (state != -1) {
                    StateMachine<WarpChoices>::Exit* exit = mStateMachine.mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v36 = field<s32>(exit, state * 8 + 0x4);
                        if ((v36 & 1) == 0 || v36 == 0) goto L2E;
                    }
                    (mStateMachine.mOwner->*exit[state])(3);
                }
            L2E:;
                EventPlayer* events = mStateMachine.mEvents;
                s32 state2 = (u8)mStateMachine.mState;
                mStateMachine.mState = 3;
                mStateMachine.mTimer = newTimer;
                mStateMachine.mPrevState = state2;
                if (events) {
                    const char* stateName = ((u32)field<s32>(this, 0xD0) > 3 ? (sead::SafeString*)(field<s32>(this, 0xD4) + 0x6C) : (sead::SafeString*)field<s32>(this, 0xD4))->cstr();
                    mStateMachine.mEvents->start(stateName);
                }
                s8 state3 = mStateMachine.mState;
                StateMachine<WarpChoices>::Enter* enter = mStateMachine.mEnter;
                s32 v41 = field<s32>(enter, state3 * 8);
                if (v41 == 0) {
                    s32 v42 = field<s32>(enter, state3 * 8 + 0x4);
                    if ((v42 & 1) == 0 || v42 == 0) return;
                }
                s32 v43 = (state3 << 3) + 4;
                s32 v44 = field<s32>(enter, v43);
                s32 v45 = (s32)((u8*)mStateMachine.mOwner + (v44 >> 1));
                if ((v44 & 1) != 0) {
                    v43 = field<s32>(v45, 0x0);
                    v41 = field<s32>(v41, v43);
                }
                ((void (*)(s32, s32))v41)(v45, v43);
                return;
            }
        }
        WarpButton** p5 = &mButtons[safeIndex(index, 0xD)];
        index++;
        if (((*p5)->mTouchArea->mFlags & 8) != 0) isTouched = 1;
        if (index < 0xD) continue;
        break;
        return;
    }
    u8 padIndex = mPadIndex;
    AnimTouchButton* oKButton = mOKButton;
    sead::ControllerBase* trig = &sPadMgr->mPads[padIndex].mBase;
    if (oKButton->mIsDecideStarted) {
        s16 selectedIcon6 = mSelectedIcon;
        mButtons[safeIndex(selectedIcon6, 0xD)]->mStateMachine.change(WarpButton::cState_WarpDecide);
        mStateMachine.change(cState_Pushed);
        return;
    }
    if ((oKButton->mTouchArea->mFlags & 8) != 0) {
        isTouched = 1;
        cancelButton = mCancelButton;
        if ((cancelButton->mTouchArea->mFlags & 8) != 0) return;
    } else {
        if (mCancelButton->mIsDecideStarted) {
            s16 selectedIcon5 = mSelectedIcon;
            canceledButton = mButtons[safeIndex(selectedIcon5, 0xD)];
            if (!canceledButton->mIsSelected) goto L128;
            goto LEA;
        }
        cancelButton = mCancelButton;
        if ((cancelButton->mTouchArea->mFlags & 8) != 0) return;
    }
    if ((u8)oKButton->mState == 3 && (u8)oKButton->mNextState == 3 && (s32)(trig->mPadTrig & 1) != 0 && isTouched == 0) {
        mIsDecidedWithoutButton = true;
        s16 selectedIcon2 = mSelectedIcon;
        mButtons[safeIndex(selectedIcon2, 0xD)]->mStateMachine.change(WarpButton::cState_WarpDecide);
        mStateMachine.change(cState_Pushed);
        return;
    }
    if ((u8)cancelButton->mState != 3 || (u8)cancelButton->mNextState != 3 || (s32)(trig->mPadTrig & 2) == 0 || isTouched != 0) {
        if ((s32)(trig->mPadHold & 0xFF0000) != 0 && isTouched == 0) {
            if (mRepeatTimer == 0 || (s32)(trig->mPadTrig & 0xFF0000) != 0) {
                bool isReady = sMenuMgr->isWarpPointReady();
                if (isReady) {
                    s32 next = findNextIcon();
                    if (next > -1) {
                        playSelectSE(mButtons[safeIndex(next, 0xD)]);
                        mSelectedIcon = next;
                        mBalloonIndex = 1 - mBalloonIndex;
                        for (s32 k = 0; k < 0xD; k++) {
                            if ((s16)next != k) {
                                u8 balloonIndex2 = mBalloonIndex;
                                mButtons[safeIndex(k, 0xD)]->mBalloon = mBalloons[safeIndex(balloonIndex2, 2)];
                            }
                        }
                        u8 padIndex2 = mPadIndex;
                        s32 scroll = 2;
                        Pad* pad = &sPadMgr->mPads[padIndex2];
                        u32 pressed = pad->mBase.mPadTrig;
                        if ((s32)(pressed & 0x990000) != 0 || ((s32)(pad->mBase.mPadHold & 0x990000) != 0 && mRepeatTimer == 0)) scroll = 0;
                        if ((s32)(pressed & 0x660000) != 0 || ((s32)(pad->mBase.mPadHold & 0x660000) != 0 && mRepeatTimer == 0)) scroll = 1;
                        s16 selectedIcon4 = mSelectedIcon;
                        WarpButton* nextButton = mButtons[safeIndex(selectedIcon4, 0xD)];
                        nextButton->mScroll = scroll;
                        nextButton->mStateMachine.change(WarpButton::cState_KeyOn);
                        for (s32 m = 0; m < 0xD; m++) {
                            if (mSelectedIcon != m) {
                                WarpButton** p6 = &mButtons[safeIndex(m, 0xD)];
                                if ((*p6)->mIsSelected) {
                                    WarpButton* shownButton = mButtons[safeIndex(m, 0xD)];
                                    if (shownButton->mIsSelected) shownButton->mStateMachine.change(WarpButton::cState_Cancel);
                                }
                            }
                        }
                    }
                }
                s32 repeatTimer = mRepeatTimer;
                if ((u32)repeatTimer <= 0xC) repeatTimer = 0xC;
                mRepeatTimer = repeatTimer;
                if (repeatTimer == 0) return;
            }
            nextRepeatTimer = mRepeatTimer - 1;
        } else {
            nextRepeatTimer = 0x14;
        }
        mRepeatTimer = nextRepeatTimer;
        return;
    }
    mIsDecidedWithoutButton = true;
    selectedIcon3 = mSelectedIcon;
    canceledButton = mButtons[safeIndex(selectedIcon3, 0xD)];
    if (!canceledButton->mIsSelected) goto L128;
LEA:;
    canceledButton->mStateMachine.change(WarpButton::cState_Cancel);
L128:;
    mSelectedIcon = -1;
    mStateMachine.change(cState_Pushed);
    mCancelButton->playSE(sead::SafeString("SE_S_WARP_CANCEL_DECIDE"), NULL);
}
