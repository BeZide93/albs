#include "Layout/AnimTouchButton.hpp"

#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AnimTouchButton::startIn()
{
    TouchButton::startIn();
    s32 shortcutButtons = mShortcutButtons;
    if (shortcutButtons != 0) mTouchArea->mShortcutButtons = shortcutButtons;
}

bool AnimTouchButton::isAnimPlaying()
{
    s32 isPlaying;
    s16 index = mAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* track = layout->mTracks;
        if ((u32)layout->mTrackNum > (u32)index) track = &track[index];
        if (track->mIsPlaying) {
            isPlaying = 1;
            return isPlaying;
        }
    }
    isPlaying = 0;
    return isPlaying;
}

void AnimTouchButton::playPush()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void AnimTouchButton::playCancel()
{
    s16 index = mAnim.mIndex;
    if (index == 0) {
        if (isAnimPlaying() && (u8)mAnim.mMode != 2) mAnim.setRate(-mAnim.getRate());
    } else if (index != 1) {
        mAnim.stop();
        mAnim.mLayout = mLayout;
        mAnim.mIndex = 0;
        mAnim.mMode = 2;
        mAnim.play(1.0f);
    }
}

void AnimTouchButton::playDecide()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 1;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

void AnimTouchButton::showIdle()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0;
    mAnim.mMode = 2;
    mAnim.play(1.0f);
    mAnim.finish();
}

void AnimTouchButton::showInvalid()
{
    mAnim.stop();
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 2;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
}

AnimTouchButton::AnimTouchButton(AnimLayout* layout, const sead::SafeString& partName)
{
    AnimLayout* layoutMemory;
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mShortcutButtons = 0;
    layoutMemory = new AnimLayout();
    (layoutMemory)->createPart(layout, partName);
    mLayout = layoutMemory;
    mFlags |= 16;
    (layoutMemory)->createTracks(3);
    (layoutMemory)->addTrack(0, "TouchOnOff", NULL);
    (layoutMemory)->addTrack(1, "TouchDecide", NULL);
    (layoutMemory)->addTrack(2, "Disable", NULL);
    connectTouchArea();
}

void AnimTouchButton::onHidden()
{
    mTouchArea->mShortcutButtons = 0;
    TouchButton::onHidden();
}
