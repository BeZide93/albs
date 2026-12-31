#include "Menu/SRCRecordPanelStates.hpp"

#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/SRCRecordPanel.hpp"
#include "Types.hpp"

void SRCRecordPanel::executeFinish()
{
    if (!mIsOpened) {
        AnimLayout* layout = mLayout;
        AnimLayoutTrack* tracks = layout->mTracks;
        if ((u32)layout->mTrackNum > 1) tracks = (AnimLayoutTrack*)((u8*)tracks + 0x38);
        if (tracks->mFrame == 0.0f) {
            mIsOpened = true;
            mLoopAnim.showFirstFrame();
        }
    }
}

void SRCRecordPanel::enterOpen()
{
    mOpenAnim.play(1.0f);
}
