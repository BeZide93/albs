#include "Menu/MapScopeButtonParts.hpp"

#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Types.hpp"

void MapScopeButton::startWait()
{
    TouchArea* touchArea = mTouchArea;
    s32 touchPane = (s32)mTouchPane;
    touchArea->mPane = (nw::lyt::Pane*)touchPane;
    if (touchPane != 0) touchPane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = touchPane != 0 ? flags | 64 : flags & ~64;
    LayoutWidget::startWait();
}

void MapScopeButton::updateWait()
{
    ToggleButton::updateWait();
}

void MapScopeButton::startOut()
{
    TouchArea* touchArea = mTouchArea;
    s32 v = 0;
    touchArea->mPane = (nw::lyt::Pane*)v;
    if (v != 0) v = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = v != 0 ? flags | 64 : flags & ~64;
    ToggleButton::startOut();
}

void MapScopeButton::showOn()
{
    mShrinkAnim.stop();
    mTouchExtendAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.stop();
    mExtendAnim.showLastFrame();
}

void MapScopeButton::showOff()
{
    mExtendAnim.stop();
    mTouchExtendAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.stop();
    mShrinkAnim.showLastFrame();
}

bool MapScopeButton::isAnimPlaying()
{
    s16 index = mTouchExtendAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return true;
    }
    s16 index2 = mTouchShrinkAnim.mIndex;
    if (index2 >= 0) {
        AnimLayoutTrack* animLayoutTrack2 = (u32)layout->mTrackNum > (u32)index2 ? &layout->mTracks[index2] : layout->mTracks;
        if (animLayoutTrack2->mIsPlaying) return true;
    }
    return false;
}

void MapScopeButton::setTouchable(bool isTouchable)
{
    s32 v3;
    u16* flags;
    TouchArea* touchArea = mTouchArea;
    if (!isTouchable) {
        touchArea->reset();
        TouchArea* touchArea2 = mTouchArea;
        s32 v2 = 0;
        touchArea2->mPane = (nw::lyt::Pane*)v2;
        if (v2 != 0) v2 = 1;
        flags = &touchArea2->mFlags;
        if (v2 != 0) goto LC;
    } else {
        s32 touchPane = (s32)mTouchPane;
        touchArea->mPane = (nw::lyt::Pane*)touchPane;
        if (touchPane != 0) touchPane = 1;
        flags = &touchArea->mFlags;
        if (touchPane != 0) goto LC;
    }
    v3 = *flags & ~64;
    goto L11;
LC:;
    v3 = *flags | 64;
L11:;
    *flags = v3;
}

void MapScopeButton::playReleaseOn()
{
    mExtendAnim.stop();
    mShrinkAnim.stop();
    mTouchExtendAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.mMode = 2;
    mTouchAnim.play(1.0f);
}

void MapScopeButton::playPushOn()
{
    mExtendAnim.stop();
    mShrinkAnim.stop();
    mTouchExtendAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
}

void MapScopeButton::playReleaseOff()
{
    mExtendAnim.stop();
    mShrinkAnim.stop();
    mTouchExtendAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.mMode = 2;
    mTouchAnim.play(1.0f);
}

void MapScopeButton::playTurnOn()
{
    mExtendAnim.stop();
    mShrinkAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.stop();
    mTouchExtendAnim.play(1.0f);
}

void MapScopeButton::playPushOff()
{
    mExtendAnim.stop();
    mShrinkAnim.stop();
    mTouchExtendAnim.stop();
    mTouchShrinkAnim.stop();
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
}

void MapScopeButton::playTurnOff()
{
    mExtendAnim.stop();
    mShrinkAnim.stop();
    mTouchExtendAnim.stop();
    mTouchAnim.stop();
    mTouchShrinkAnim.play(1.0f);
}

MapScopeButton::MapScopeButton(AnimLayout* a1)
{
    LayoutAnim* layoutAnim;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mTouchExtendAnim.mMode = 0;
    mTouchExtendAnim.mIndex = -1;
    mTouchExtendAnim.mFrame = 0.0f;
    mTouchExtendAnim.mLayout = NULL;
    mTouchShrinkAnim.mMode = 0;
    mTouchShrinkAnim.mIndex = -1;
    mTouchShrinkAnim.mFrame = 0.0f;
    mTouchShrinkAnim.mLayout = NULL;
    mExtendAnim.mMode = 0;
    mExtendAnim.mFrame = 0.0f;
    mShrinkAnim.mMode = 0;
    mShrinkAnim.mFrame = 0.0f;
    mLayout = a1;
    mTouchPane = NULL;
    mFlags |= 0x18;
    mTouchAnim.mLayout = a1;
    mTouchAnim.mIndex = 6;
    mTouchAnim.mMode = 0;
    mTouchExtendAnim.mLayout = a1;
    mTouchExtendAnim.mIndex = 7;
    mTouchExtendAnim.mMode = 0;
    mTouchShrinkAnim.mLayout = a1;
    mTouchShrinkAnim.mIndex = 8;
    mTouchShrinkAnim.mMode = 0;
    mExtendAnim.mLayout = a1;
    mExtendAnim.mIndex = 9;
    mShrinkAnim.mLayout = a1;
    mShrinkAnim.mIndex = 0xA;
    mTouchArea->connect(this, NULL);
    mTouchPane = a1->findPane("B_BtnScope_00");
    TouchArea* touchArea = mTouchArea;
    s32 v4 = 0;
    if (v4 != 0) v4 = 1;
    touchArea->mPane = NULL;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = v4 != 0 ? flags | 64 : flags & ~64;
    turnOff(true);
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mFlags &= ~4;
        if (!mIsOn) {
            mShrinkAnim.stop();
            layoutAnim = &mExtendAnim;
        } else {
            mExtendAnim.stop();
            layoutAnim = &mShrinkAnim;
        }
        layoutAnim->showFirstFrame();
        mNextState = 3;
    }
}
