#include "Hud/ItemShortCut.hpp"
#include "Hud/ItemShortCutPanel.hpp"
#include "Hud/ShortCutInput.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

void ItemShortCut::executeUp()
{
    AnimLayout* layout = mLayout;
    s16 index = mScrollAnim.mIndex;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    if (!tracks->mIsLoop) {
        if (!(tracks->mRate >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        s32 cursor = (s8)((u8)mSelectedItem - 1);
        mSelectedItem = cursor;
        if (cursor < 0) mSelectedItem = mItemNum - 1;
        updatePanels();
        ItemShortCutPanel* panels = mPanels[4];
        panels->mScrollAnim.stop();
        panels->mScrollAnim.mLayout = panels->mLayout;
        panels->mScrollAnim.mIndex = 0;
        panels->mScrollAnim.mMode = 2;
        panels->mScrollAnim.play(1.0f);
        panels->mScrollAnim.finish();
        ItemShortCutPanel* panels2 = mPanels[5];
        panels2->mScrollAnim.stop();
        panels2->mScrollAnim.mLayout = panels2->mLayout;
        panels2->mScrollAnim.mIndex = 0;
        panels2->mScrollAnim.mMode = 0;
        panels2->mScrollAnim.play(1.0f);
        panels2->mScrollAnim.finish();
        mScrollAnim.showFirstFrame();
        if ((u16)mPanels[4]->mStateAnim.mIndex != 2 && mQueuedSteps < 0) {
            mQueuedSteps = 0;
        } else if ((u8)mQueuedSteps != 0) {
            goto L58;
        }
        mIsFast = false;
    L58:;
        playMoveSE();
        if ((mInput != cShortCutInput_Up || (u16)mRepeatDelay != 0 || (u16)mPanels[4]->mStateAnim.mIndex != 2) && mQueuedSteps >= 0) {
            mStateMachine.change(cState_Hold);
            return;
        }
        mStateMachine.change(cState_Up);
    }
}
