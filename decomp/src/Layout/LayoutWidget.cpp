#include "Layout/LayoutWidget.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Hud/ItemShortCut.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/DungeonMapFloorButton.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/ItemPanelTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void LayoutWidget::requestOut()
{
    mNextState = (u8)mState != 3 || (u8)mNextState != 3 ? 2 : 4;
}

void LayoutWidget::startWait()
{
    mFlags &= ~4;
}

void LayoutWidget::onHidden()
{
    AnimLayout* layout = mLayout;
    if (layout) layout->stopAll();
    mFlags |= 4;
}

LayoutWidget::LayoutWidget()
{
    mLayout = NULL;
    mFlags |= 4;
}

void ItemPanel::enterIdle()
{
    mEmptyAnim.mLayout = mLayout;
    mEmptyAnim.mIndex = 3;
    mEmptyAnim.mMode = 0;
    if (!mIsSelected) {
        mEmptyAnim.showFirstFrame();
        mIcon.setSelected(0);
        return;
    }
    mEmptyAnim.showLastFrame();
    mIcon.setSelected(1);
}

s32 ItemIcon::setSelected(s32 isSelected)
{
    if (isSelected == 0) {
        mOnOffAnim.showFirstFrame();
    } else {
        mOnOffAnim.showLastFrame();
    }
    ((LayoutWidget&)*this).updateLayout();
    mOnOffAnim.stop();
    AnimLayout* p = LayoutWidget::mLayout;
    p->mFlags |= 8;
    return (s32)&p->mFlags;
}

void ItemPanel::executeIdle()
{
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) return;
    if (touchArea->mTouchFrames != 0) return;
    mStateMachine.change(cState_Push);
}

void ItemButton::executeChange()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_OffIdle);
}

void ItemButton::executeOnIdle()
{
    if (mItem == -1) return;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) return;
    if (touchArea->mTouchFrames != 0) return;
    mStateMachine.change(cState_OnPush);
}

void ItemButton::executeOnPush()
{
    if ((mTouchArea->mFlags & 8) != 0) return;
    mStateMachine.change(cState_OnIdle);
}

void ItemButton::executePushOn()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_OnIdle);
}

void ItemButton::executeBarWait()
{

}

void ItemButton::executeDisable()
{

}

void ItemButton::exitSet(s32 next)
{
    if (!mAnim.isPlaying()) return;
    mAnim.finish();
    mAnim.stop();
}

void ItemButton::enterSet()
{
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 16;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void ItemButton::executeOffIdle()
{
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) != 0 && touchArea->mTouchFrames == 0) {
        ItemShortCut* itemShortCut = sMenuMgr->mItemShortCut;
        ItemMenu* menu = mMenu;
        if (!menu->mIsOpening && (u8)menu->mStateMachine.mState == cState_OffIdle && sEventMgr->isFlagOn(0x383) && sMenuMgr && itemShortCut && func_00576874((S_00576874*)itemShortCut) != 0 && sMenuMgr->isItemSelectionDone()) mStateMachine.change(cState_BarIn);
    }
}

void ItemButton::enterOffIdle()
{
    s32 v3;
    LayoutAnim* layoutAnim;
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags |= 64;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 8;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    if (!sEventMgr->isFlagOn(0x383)) {
        v3 = 0;
        mModeAnim.mLayout = mLayout;
        layoutAnim = &mModeAnim;
        mModeAnim.mIndex = 0xA;
    } else {
        v3 = 0;
        mModeAnim.mLayout = mLayout;
        layoutAnim = &mModeAnim;
        mModeAnim.mIndex = 0xB;
    }
    layoutAnim->mMode = v3;
    layoutAnim->play(1.0f);
}

void DungeonMapFloorButton::executeCheckOff()
{
    TouchArea* touchArea2;
    u16 flags;
    TouchArea* touchArea = mTouchArea;
    if ((touchArea->mFlags & 8) == 0) {
        touchArea2 = mTouchArea;
        flags = touchArea2->mFlags;
        if ((flags & 16) != 0) goto L14;
    } else if (touchArea->mTouchFrames != 0) {
        touchArea2 = mTouchArea;
        flags = touchArea2->mFlags;
        if ((flags & 16) != 0) goto L14;
    } else {
        mTouchOffAnim.stop();
        mTouchOnAnim.play(1.0f);
        touchArea2 = mTouchArea;
        flags = touchArea2->mFlags;
        if ((flags & 16) != 0) goto L14;
    }
    if ((flags & 32) == 0) return;
    mTouchOnAnim.stop();
    mTouchOffAnim.play(1.0f);
    mTouchArea->reset();
    return;
L14:;
    mIsDecided = true;
    touchArea2->reset();
}

void DungeonMapFloorButton::executeCheckOnAnim()
{
    s16 index = mDecideAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    s16 index2 = mTouchDecideAnim.mIndex;
    if (index2 >= 0) {
        AnimLayoutTrack* tracks = layout->mTracks;
        if ((u32)layout->mTrackNum > (u32)index2) tracks = &tracks[index2];
        if (tracks->mIsPlaying) return;
    }
    mStateMachine.change(cState_CheckOn);
}

void DungeonMapFloorButton::enterCheckOn()
{
    mIsDecided = false;
    mCheckOffAnim.stop();
    mTouchOnAnim.stop();
    mTouchOffAnim.stop();
    mTouchDecideAnim.stop();
    mDecideAnim.showLastFrame();
    mSelectedLoopAnim.play(1.0f);
}

void DungeonMapFloorButton::executeCheckOffAnim()
{
    s16 index = mCheckOffAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_CheckOff);
}

void DungeonMapFloorButton::enterCheckOff()
{
    mCheckOffAnim.showLastFrame();
    mTouchOffAnim.stop();
    mTouchOnAnim.stop();
    mDecideAnim.stop();
    mTouchDecideAnim.stop();
    mSelectedLoopAnim.stop();
    if (!mIsTouchDisabled) {
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags |= 2;
        mTouchArea->reset();
        TouchArea* touchArea2 = mTouchArea;
        touchArea2->mFlags |= 64;
    }
    mIsDecided = false;
}

s32 LayoutWidget::playSE(const sead::SafeString& name, SoundHandle* handle)
{
    return sSoundMgr->playPanePositionSE(name, this, handle);
}

s32 func_00576874(S_00576874* a0)
{
    s32 v2;
    if (a0->unkD == 0 && a0->unkE == 0 && sMenuMgr->areButtonsShown()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool MenuMgr::areButtonsShown()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return (s32)mainSystemBase;
    return mainSystemBase->areButtonsShown();
}
