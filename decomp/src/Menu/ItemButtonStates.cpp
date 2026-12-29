#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Hud/ShortCutInput.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemButton::exitHide(s32 next)
{
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 64;
    if (mItem == -1) return;
    mIcon.setItemVisible(1);
}

void ItemButton::enterHide()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mIcon.setItemVisible(0);
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 7;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void ItemButton::enterOpen()
{
    LayoutAnim* anim;
    if (!sEventMgr->isFlagOn(0x383)) {
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 0xC;
        anim = &mAnim;
        mAnim.mMode = 0;
    } else {
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 0xD;
        anim = &mAnim;
        mAnim.mMode = 0;
    }
    anim->play(1.0f);
}

void ItemButton::enterSlot()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
}

void ItemButton::executeBarDecide()
{
    if (isWindowClicked(sWindowFocusMgr, NULL)) {
        if (!sMenuMgr->isItemSelectBalloonTouched()) {
            if (field<s32>(sWindowFocusMgr, 0x10) >= 0x42C40000) {
                ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
                if (itemShortCut) field<u16>(itemShortCut, 0x122) = 0x78;
                mStateMachine.change(cState_BarTap);
            }
        } else {
            sMenuMgr->decideItemSelectBalloon();
            mStateMachine.change(cState_BarWait);
        }
    }
}

void ItemButton::enterBarIn()
{
    sead::Vector2f balloonPosition;
    f32 x;
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    AnimLayout* layout = mLayout;
    mTouchStartY = layout->mLayout->mRootPane->mGlobalMtx.m[1][3] + 3.0f;
    sead::Matrix34f* matrix = &layout->mLayout->mRootPane->mGlobalMtx;
    s32 isY = !mIsY ? 0 : 1;
    balloonPosition.x = matrix->m[0][3] - 3.0f;
    balloonPosition.y = matrix->m[1][3];
    sMenuMgr->showItemSelectBalloon(&balloonPosition, isY);
}

void ItemButton::enterBarOut()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 5;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    sMenuMgr->closeItemSelectBalloon();
}

void ItemButton::enterBarTap()
{
    s32 input;
    f32 offset = field<f32>(sWindowFocusMgr, 0x14) - mTouchStartY;
    if (offset < 12.0f) {
        if ((u32)bits(offset) < (u32)(s32)(s32)0xC1400000) {
            mScrollTopAnim.showFirstFrame();
            mScrollBottomAnim.showFirstFrame();
            input = 0;
        } else {
            mScrollTopAnim.showFirstFrame();
            mScrollBottomAnim.showLastFrame();
            input = 2;
        }
    } else {
        mScrollTopAnim.showLastFrame();
        mScrollBottomAnim.showFirstFrame();
        input = 1;
    }
    ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
    if (itemShortCut) itemShortCut->queueStep((ShortCutInput)input);
    mTapFrames = 0;
    playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_ON"), NULL);
}

void ItemButton::enterChange()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xE;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void ItemButton::enterOnIdle()
{
    LayoutAnim* anim;
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 64;
    if (!mIcon.isItemVisible()) {
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 7;
        anim = &mAnim;
        mAnim.mMode = 0;
    } else {
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 6;
        anim = &mAnim;
        mAnim.mMode = 0;
    }
    anim->play(1.0f);
}

void ItemButton::enterOnPush()
{

}

void ItemButton::enterPushOn()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void ItemButton::enterBarWait()
{

}

void ItemButton::enterDisable()
{
    mIsEnabled = false;
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~64;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 9;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    mModeAnim.stop();
}
