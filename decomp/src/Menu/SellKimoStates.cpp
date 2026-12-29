#include "Menu/SellKimoStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Input/Pad.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/SelectButtonBase.hpp"
#include "Menu/SellKimo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void SellKimo::enterBtnIn()
{
    mButtonsOutAnim.mLayout = mLayout;
    mButtonsOutAnim.mIndex = 2;
    mButtonsOutAnim.mMode = 2;
    mButtonsOutAnim.play(1.0f);
    mMessageAnim.play(1.0f);
    showMessage(-1);
}

void SellKimo::executeDecideAnim()
{
    SelectButtonBase* selected = mSelected;
    s32 isSelectedReady = vcall<s32>(selected, 0x40);
    if (isSelectedReady != 0 && mButtonsOutAnim.isDone()) {
        SelectButtonBase* prevSelected = mPrevSelected;
        if (!prevSelected || vcall<s32>(prevSelected, 0x40) != 0) {
            s32 priority = (s8)mSelected->mTouchArea->mPriority;
            if (priority >= 3) {
                requestOut();
                mIsCanceled = priority == 3 ? 1 : 0;
            } else {
                mStateMachine.change(cState_DecideWait);
                mMessageAnim.play(1.0f);
                showMessage((s8)mSelected->mTouchArea->mPriority);
            }
            mPrevSelected = NULL;
        }
    }
}

void SellKimo::executeDecideWait()
{
    u8 cursorPlaces;
    s32 shift;
    s32 place;
    s32 maxPlace;
    SelectButtonBase* selectButtonBase;
    SelectButtonBase* prevSelected;
    SelectButtonBase* selected = mSelected;
    s32 isFixed = vcall<s32>(selected, 0x58);
    if (isFixed == 0) {
        SelectButtonBase* selected2 = mSelected;
        s32 isIdle = vcall<s32>(selected2, 0x54);
        if (isIdle != 0) {
            mStateMachine.change(cState_BtnIn);
            mFlags |= 128;
        }
        u8 padIndex = mPadIndex;
        Pad* pad = &sPadMgr->mPads[padIndex];
        if ((s32)(pad->mBase.mPadHold & 0x330000) == 0) {
            mPrevSelected = getButtonAtCursor();
            u32 pressed = pad->mBase.mPadTrig;
            if ((s32)(pressed & 0x440000) == 0) {
                if ((s32)(pressed & 0x880000) == 0) goto L63;
                cursorPlaces = mCursorPlaces;
                shift = cursorPlaces >> 6 << 1;
                place = (lsr(cursorPlaces, shift) & 3) + 1;
                maxPlace = (u8)((s32)(cursorPlaces >> 6) == 0 ? mKindNum - 1 : 1);
                if (place < 0) goto L33;
                if (place <= maxPlace) goto L49;
            } else {
                cursorPlaces = mCursorPlaces;
                shift = cursorPlaces >> 6 << 1;
                place = (lsr(cursorPlaces, shift) & 3) - 1;
                maxPlace = (u8)((s32)(cursorPlaces >> 6) == 0 ? mKindNum - 1 : 1);
                if (place < 0) goto L33;
                if (place <= maxPlace) goto L49;
            }
            place = 0;
            goto L49;
        L33:;
            place = maxPlace;
        L49:;
            mCursorPlaces = cursorPlaces & ~lsl(3, shift) | lsl(place & 3, shift);
            selectButtonBase = getButtonAtCursor();
            prevSelected = mPrevSelected;
            mSelected = selectButtonBase;
            if (selectButtonBase != prevSelected) {
                vcall<void>(prevSelected, 0x4C);
                SelectButtonBase* selected3 = mSelected;
                vcall<void>(selected3, 0x48);
                mMessageAnim.play(1.0f);
                showMessage((s8)mSelected->mTouchArea->mPriority);
            }
        L63:;
            mPrevSelected = NULL;
        }
    }
}

void SellKimo::executeSelectWait()
{
    s32 newCursor;
    u8 cursorPlaces3;
    s32 row;
    SelectButtonBase* buttonAtCursor2;
    SelectButtonBase* prevSelected;
    void** shownButton = mShownButtons.mPtrs;
    void** shownButtonsEnd = &shownButton[mShownButtons.mPtrNum];
    if (shownButton != shownButtonsEnd) {
        for (;;) {
            void* ptrs2 = *shownButton;
            s32 isPressed = vcall<s32>(ptrs2, 0x3C);
            if (isPressed != 0) break;
            shownButton = &shownButton[1];
            if (shownButton == shownButtonsEnd) goto L1C;
        }
        SelectButtonBase* selected = mSelected;
        if ((s32)selected != (s32)*shownButton) {
            mPrevSelected = selected;
            mSelected = (SelectButtonBase*)*shownButton;
        }
        mStateMachine.change(cState_DecideAnim);
        return;
    }
L1C:;
    u8 padIndex = mPadIndex;
    Pad* pad = &sPadMgr->mPads[padIndex];
    mPrevSelected = getButtonAtCursor();
    u32 pressed = pad->mBase.mPadTrig;
    if ((s32)(pressed & 0x110000) == 0) {
        if ((s32)(pressed & 0x220000) == 0) {
            if ((s32)(pressed & 0x440000) == 0) {
                if ((s32)(pressed & 0x880000) == 0) goto L70;
                u8 cursorPlaces = mCursorPlaces;
                s32 shift = cursorPlaces >> 6 << 1;
                s32 place = (lsr(cursorPlaces, shift) & 3) + 1;
                s32 maxPlace = (u8)((s32)(cursorPlaces >> 6) == 0 ? mKindNum - 1 : 1);
                if (place >= 0) maxPlace = maxPlace < place ? 0 : place;
                newCursor = cursorPlaces & ~lsl(3, shift) | lsl(maxPlace & 3, shift);
                goto L53;
            }
            u8 cursorPlaces2 = mCursorPlaces;
            s32 shift2 = cursorPlaces2 >> 6 << 1;
            s32 place2 = (lsr(cursorPlaces2, shift2) & 3) - 1;
            s32 maxPlace2 = (u8)((s32)(cursorPlaces2 >> 6) == 0 ? mKindNum - 1 : 1);
            if (place2 < 0) {
                place2 = maxPlace2;
            } else if (maxPlace2 < place2) {
                place2 = 0;
            }
            newCursor = cursorPlaces2 & ~lsl(3, shift2) | lsl(place2 & 3, shift2);
            goto L53;
        }
        cursorPlaces3 = mCursorPlaces;
        row = (s32)(cursorPlaces3 >> 6) + 1;
        if (row < 0) goto L2E;
        if (row <= 1) goto L3C;
    } else {
        cursorPlaces3 = mCursorPlaces;
        row = (s32)(cursorPlaces3 >> 6) - 1;
        if (row < 0) goto L2E;
        if (row <= 1) goto L3C;
    }
    row = 0;
    goto L3C;
L2E:;
    row = 1;
L3C:;
    newCursor = cursorPlaces3 & ~0xC0 | row << 6;
L53:;
    mCursorPlaces = newCursor;
    buttonAtCursor2 = getButtonAtCursor();
    prevSelected = mPrevSelected;
    mSelected = buttonAtCursor2;
    if (buttonAtCursor2 != prevSelected) {
        mStateMachine.change(cState_SelectChange);
        return;
    }
L70:;
    mPrevSelected = NULL;
}

void SellKimo::executeSelectChange()
{
    SelectButtonBase* selected = mSelected;
    if (vcall<s32>(selected, 0x40) != 0) {
        SelectButtonBase* prevSelected = mPrevSelected;
        if (vcall<s32>(prevSelected, 0x40) != 0) {
            mFlags |= 128;
            SelectButtonBase* selected2 = mSelected;
            if (vcall<s32>(selected2, 0x54) == 0) {
                mStateMachine.change(cState_DecideWait);
                return;
            }
            mStateMachine.change(cState_SelectWait);
        }
    }
}
