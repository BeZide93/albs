#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/ButtonWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

void ButtonWidget::executeDecide()
{
    s16 index = mDecideAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mDecideAnim.stop();
    mStateMachine.change(cState_Stanby);
    mNextState = 0;
}

void ButtonWidget::executeSelect()
{
    TouchArea* touchArea = mTouchArea;
    u16 flags = touchArea->mFlags;
    if ((flags & 4) == 0 && (flags & 16) == 0) {
        if ((flags & 8) == 0) {
            if ((flags & 32) != 0) goto L19;
        } else {
            if (touchArea->mTouchFrames == 0) {
                mTouchAnim.play(1.0f);
                return;
            }
            if ((flags & 32) != 0) goto L19;
        }
        if ((flags & 2) != 0) return;
    L19:;
        touchArea->mFlags = flags & ~2;
        mSelectAnim.stop();
        mStateMachine.change(cState_Stanby);
        return;
    }
    mStateMachine.change(cState_Decide);
}
