#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/NumberWidget.hpp"
#include "Input/Pad.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/KimoSelector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SellKimo.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern u8 data_006A6BA8[];
extern const char* sKimoSelectorGroupNames[8];

void KimoSelector::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void KimoSelector::startWait()
{
    LayoutWidget::startWait();
    mStateMachine.change(cState_Idle);
}

void KimoSelector::executeSelect()
{
    if ((mTouchArea->mFlags & 2) != 0) {
        u8 padIndex = mWindow->mPadIndex;
        Pad* pad = &sPadMgr->mPads[padIndex];
        u32 padTrig = pad->mBase.mPadTrig;
        if ((s32)(padTrig & 0x110000) == 0) {
            u32 padHold = pad->mBase.mPadHold;
            if ((s32)(padHold & 0x110000) == 0) {
                s32 v = padTrig & 0x220000;
                s32 v2 = 0;
                if (v == 0) {
                    v = padHold & 0x220000;
                    v2 = 0;
                }
                if (v != 0) {
                    mIsCountingUp = false;
                    mStateMachine.change(cState_Count);
                    return;
                }
                if ((s32)(padTrig & 1) != 0) {
                    mStateMachine.change(cState_Fixed);
                    playSE(sead::SafeString("SE_S_DECIDE"), NULL);
                    return;
                }
                if ((s32)(padTrig & 2) == 0) return;
                SellKimo* owner = mCancelDelegate.mOwner;
                if (owner) {
                    if (mCancelDelegate.mFunction[0] == 0) {
                        s32 function = mCancelDelegate.mFunction[1];
                        if ((function & 1) == 0 || function == 0) goto L4A;
                    }
                    pcall<void>(owner, (void*)mCancelDelegate.mFunction);
                }
            L4A:;
                playSE(sead::SafeString("SE_S_CANCEL"), NULL);
                return;
            }
        }
        mIsCountingUp = true;
        mStateMachine.change(cState_Count);
    }
}

void KimoSelector::press()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 2;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    mLoopAnim.play(0.0f);
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    mStateMachine.change(cState_ToSelect);
    playSE(sead::SafeString("SE_S_DECIDE_S"), NULL);
}

void KimoSelector::setSelected(s32 isSelected)
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 0;
    mButtonAnim.mMode = 0;
    if (isSelected == 0) {
        mButtonAnim.showFirstFrame();
        mLoopAnim.play(0.0f);
    } else {
        mButtonAnim.showLastFrame();
        mLoopAnim.play(1.0f);
    }
    TouchArea* touchArea = mTouchArea;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = isSelected != 0 ? flags | 2 : flags & ~2;
}

// When it starts, the number so far is kept, so that B can bring it back.
void KimoSelector::setChoosingNum(bool isChoosing)
{
    mIsChoosingNum = isChoosing;
    s8 state = mStateMachine.mState;
    if (isChoosing == 1) {
        mPrevNum = (u8)mNum;
        if (state == 0) mStateMachine.change(cState_Select);
    } else if (state == 2) {
        mStateMachine.change(cState_Idle);
    }
}

void KimoSelector::select()
{
    if (!mIsChoosingNum) {
        mButtonAnim.mLayout = mLayout;
        mButtonAnim.mIndex = 0;
        mButtonAnim.mMode = 0;
        mButtonAnim.play(1.0f);
    } else {
        mButtonAnim.mLayout = mLayout;
        mButtonAnim.mIndex = 2;
        mButtonAnim.mMode = 0;
        mButtonAnim.showLastFrame();
        mStateMachine.change(cState_Select);
    }
    mLoopAnim.play(0.0f);
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 2;
    playSE(sead::SafeString("SE_S_SELECT"), NULL);
}

void KimoSelector::executeToSelect()
{
    if (isReady()) mStateMachine.change(cState_Select);
}

void KimoSelector::enterCount()
{
    s32 v10;
    LayoutAnim* layoutAnim;
    s32 maxNum = mMaxNum;
    NumberWidget* numberWidget = mNumberWidget;
    s8 num = mNum;
    if (mIsCountingUp == 1) {
        s32 v = (s8)(num + 1);
        mNum = v;
        if (v >= 0) maxNum = maxNum < v ? 0 : v;
        mNum = maxNum;
        numberWidget->startCount(num, (s8)maxNum, 5);
        s8 maxNum2 = mMaxNum;
        if (maxNum2 == 0) {
            playSE(sead::SafeString("SE_S_COUNT_NG"), NULL);
        } else if (mNum != maxNum2) {
            playSE(sead::SafeString("SE_S_LIVER_BTN_UP_START"), NULL);
            mIsLimitReached = false;
        } else {
            playSE(sead::SafeString("SE_S_LIVER_BTN_UP_FIN"), NULL);
            mIsLimitReached = true;
        }
        v10 = 0;
        mButtonAnim.mLayout = mLayout;
        layoutAnim = &mButtonAnim;
        mButtonAnim.mIndex = 3;
    } else {
        s32 v11 = (s8)(num - 1);
        mNum = v11;
        if (v11 >= 0) maxNum = maxNum < v11 ? 0 : v11;
        mNum = maxNum;
        numberWidget->startCount(num, (s8)maxNum, 5);
        if ((u8)mMaxNum == 0) {
            playSE(sead::SafeString("SE_S_COUNT_NG"), NULL);
        } else if ((u8)mNum == 0) {
            playSE(sead::SafeString("SE_S_LIVER_BTN_DOWN_FIN"), NULL);
            mIsLimitReached = true;
        } else {
            playSE(sead::SafeString("SE_S_LIVER_BTN_DOWN_START"), NULL);
            mIsLimitReached = false;
        }
        v10 = 0;
        mButtonAnim.mLayout = mLayout;
        layoutAnim = &mButtonAnim;
        mButtonAnim.mIndex = 4;
    }
    layoutAnim->mMode = v10;
    layoutAnim->play(1.0f);
}

void KimoSelector::enterFixed()
{
    if ((mTouchArea->mFlags & 2) == 0) return;
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 7;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
}

void KimoSelector::deselect()
{
    if (!mIsChoosingNum) {
        mButtonAnim.mLayout = mLayout;
        mButtonAnim.mIndex = 0;
        mButtonAnim.mMode = 2;
        mButtonAnim.play(1.0f);
    } else {
        nw::lyt::Pane* upArrowPane = mUpArrowPane;
        if (upArrowPane) upArrowPane->mAlpha = 0;
        nw::lyt::Pane* downArrowPane = mDownArrowPane;
        if (downArrowPane) downArrowPane->mAlpha = 0;
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
    }
    mLoopAnim.play(0.0f);
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
}

void KimoSelector::enterSelect()
{

}

void KimoSelector::restoreNum()
{
    mNumberWidget->startCount(mNum, mPrevNum, 5);
    mNum = (u8)mPrevNum;
    mStateMachine.change(cState_Fixed);
}

void KimoSelector::executeIdle()
{
    if ((mTouchArea->mFlags & 2) == 0 || mLoopAnim.getRate() >= 1.0f || !isReady()) return;
    mLoopAnim.play(1.0f);
}

KimoSelector::KimoSelector(AnimLayout* parent, const sead::SafeString& name)
{
    mStateMachine.mOwner = NULL;
    mNumberWidget = new NumberWidget(2);
    mUpArrowPane = NULL;
    mDownArrowPane = NULL;
    mCancelDelegate.mOwner = NULL;
    copy<2>((void*)mCancelDelegate.mFunction, (void*)data_006A6BA8);
    mButtonAnim.mMode = 0;
    mButtonAnim.mIndex = -1;
    mButtonAnim.mFrame = 0.0f;
    mButtonAnim.mLayout = NULL;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    unk78.mMode = 0;
    unk78.mIndex = -1;
    unk78.mFrame = 0.0f;
    unk78.mLayout = NULL;
    mNum = 0;
    mPrevNum = -1;
    mMaxNum = 0;
    mIsCountingUp = false;
    mIsChoosingNum = false;
    mIsLimitReached = false;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Idle, "cState_Idle", NULL, &KimoSelector::executeIdle, NULL);
    mStateMachine.registerState(cState_ToSelect, "cState_ToSelect", NULL, &KimoSelector::executeToSelect, NULL);
    mStateMachine.registerState(cState_Select, "cState_Select", &KimoSelector::enterSelect, &KimoSelector::executeSelect, NULL);
    mStateMachine.registerState(cState_Count, "cState_Count", &KimoSelector::enterCount, &KimoSelector::executeCount, NULL);
    mStateMachine.registerState(cState_Fixed, "cState_Fixed", &KimoSelector::enterFixed, &KimoSelector::executeFixed, NULL);
    AnimLayout* p2 = new AnimLayout();
    void* newLayout = p2;
    (p2)->createPart(parent, name);
    mLayout = (AnimLayout*)newLayout;
    mFlags |= 16;
    ((AnimLayout*)newLayout)->createTracks(8);
    for (s32 i = 0; i < 8; i++) {
        const char* sKimoSelectorGroupNames2 = sKimoSelectorGroupNames[i];
        if (!sKimoSelectorGroupNames2) {
            ((AnimLayout*)newLayout)->addTrack(i, sKimoSelectorAnimNames[i], NULL);
        } else {
            ((AnimLayout*)newLayout)->addTrack(i, sKimoSelectorAnimNames[i], ((nw::lyt::GroupContainer*)field<s32>(field<s32>(newLayout, 0x0), 0x14))->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(sKimoSelectorGroupNames2))->cstr()));
        }
    }
    mLoopAnim.mLayout = (AnimLayout*)newLayout;
    mLoopAnim.mIndex = 1;
    mLoopAnim.mMode = 0;
    TouchArea* newTouchArea = new TouchArea();
    mTouchArea = newTouchArea;
    (newTouchArea)->connect(this, NULL);
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~1;
    mTouchArea->mButtons = 1;
    mNumberWidget->initialize((AnimLayout*)newLayout, sKimoSelectorNumberName);
    mUpArrowPane = ((AnimLayout*)newLayout)->findPane("P_ArrowT_00");
    mDownArrowPane = ((AnimLayout*)newLayout)->findPane("P_ArrowB_00");
    mNumberWidget->mPlaysSounds = false;
}

f32 LayoutAnim::getRate()
{
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) return ((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mRate;
    }
    return 0.0f;
}

bool KimoSelector::isReady()
{
    return mButtonAnim.isDone();
}

bool KimoSelector::isFixed()
{
    return (u8)mStateMachine.mState == cState_Fixed ? 1 : 0;
}

bool KimoSelector::isIdle()
{
    return (u8)mStateMachine.mState == cState_Idle ? 1 : 0;
}

bool KimoSelector::isPressed()
{
    s32 v = mTouchArea->mFlags & 4;
    if (v != 0) v = 1;
    return v;
}
