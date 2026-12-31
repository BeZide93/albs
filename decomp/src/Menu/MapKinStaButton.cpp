#include "Menu/MapKinStaButton.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void MapKinStaButton::startWait()
{
    setTouchable(true, false);
    LayoutWidget::startWait();
}

void MapKinStaButton::startOut()
{
    setTouchable(false, false);
    ToggleButton::startOut();
}

void MapKinStaButton::showOn()
{
    mOffAnim.stop();
    mTouchAnim.stop();
    mOnAnim.showLastFrame();
}

void MapKinStaButton::showOff()
{
    mOnAnim.stop();
    mTouchAnim.stop();
    mOffAnim.showLastFrame();
}

bool MapKinStaButton::isAnimPlaying()
{
    s16 index = mOnAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return true;
    }
    s16 index2 = mOffAnim.mIndex;
    if (index2 >= 0) {
        AnimLayoutTrack* animLayoutTrack2 = (u32)layout->mTrackNum > (u32)index2 ? &layout->mTracks[index2] : layout->mTracks;
        if (animLayoutTrack2->mIsPlaying) return true;
    }
    return false;
}

// Touchable only after event flag 3B6 is set, or if isForced.
void MapKinStaButton::setTouchable(bool isTouchable, bool isForced)
{
    u16* flags;
    s32 newFlags;
    if ((isTouchable | isForced) == 0) {
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 hasPane = 0;
        touchArea->mPane = (nw::lyt::Pane*)hasPane;
        if (hasPane != 0) hasPane = 1;
        flags = &touchArea->mFlags;
        if (hasPane != 0) goto L13;
    } else {
        if ((sEventMgr->isFlagOn(0x3B6) | isForced) == 0) return;
        TouchArea* touchArea2 = mTouchArea;
        s32 touchPane = (s32)mTouchPane;
        touchArea2->mPane = (nw::lyt::Pane*)touchPane;
        if (touchPane != 0) touchPane = 1;
        flags = &touchArea2->mFlags;
        if (touchPane != 0) goto L13;
    }
    newFlags = *flags & ~64;
    goto L18;
L13:;
    newFlags = *flags | 64;
L18:;
    *flags = newFlags;
}

void MapKinStaButton::playReleaseOn()
{
    mOnAnim.stop();
    mOffAnim.stop();
    mTouchAnim.mMode = 2;
    mTouchAnim.play(1.0f);
}

void MapKinStaButton::playPushOn()
{
    mOnAnim.stop();
    mOffAnim.stop();
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
}

void MapKinStaButton::playReleaseOff()
{
    mOnAnim.stop();
    mOffAnim.stop();
    mTouchAnim.mMode = 2;
    mTouchAnim.play(1.0f);
}

void MapKinStaButton::playTurnOn()
{
    mOffAnim.stop();
    mTouchAnim.stop();
    mOnAnim.play(1.0f);
}

void MapKinStaButton::playPushOff()
{
    mOnAnim.stop();
    mOffAnim.stop();
    mTouchAnim.mMode = 0;
    mTouchAnim.play(1.0f);
}

void MapKinStaButton::playTurnOff()
{
    mOnAnim.stop();
    mTouchAnim.stop();
    mOffAnim.play(1.0f);
}

MapKinStaButton::MapKinStaButton(AnimLayout* layout)
{
    LayoutAnim* layoutAnim;
    mTouchAnim.mMode = 0;
    mTouchAnim.mIndex = -1;
    mTouchAnim.mFrame = 0.0f;
    mTouchAnim.mLayout = NULL;
    mOnAnim.mMode = 0;
    mOnAnim.mIndex = -1;
    mOnAnim.mFrame = 0.0f;
    mOnAnim.mLayout = NULL;
    mOffAnim.mMode = 0;
    mOffAnim.mIndex = -1;
    mOffAnim.mFrame = 0.0f;
    mOffAnim.mLayout = NULL;
    mLayout = layout;
    mTouchPane = NULL;
    mFlags |= 0x18;
    mTouchAnim.mLayout = layout;
    mTouchAnim.mIndex = 0xB;
    mTouchAnim.mMode = 0;
    mOnAnim.mLayout = layout;
    mOnAnim.mIndex = 0xC;
    mOnAnim.mMode = 0;
    mOffAnim.mLayout = layout;
    mOffAnim.mIndex = 0xD;
    mOffAnim.mMode = 0;
    mTouchArea->connect(this, NULL);
    mTouchPane = layout->findPane("B_BtnKinSta_00");
    TouchArea* touchArea = mTouchArea;
    s32 hasPane = 0;
    if (hasPane != 0) hasPane = 1;
    touchArea->mPane = NULL;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
    turnOff(true);
    if ((u8)mState == 0 && (u8)mNextState == 0) {
        mFlags &= ~4;
        if (!mIsOn) {
            mOnAnim.stop();
            layoutAnim = &mOffAnim;
        } else {
            mOffAnim.stop();
            layoutAnim = &mOnAnim;
        }
        layoutAnim->showLastFrame();
        mNextState = 3;
    }
}
