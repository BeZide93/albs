#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Types.hpp"

void TalkWindow::executeBtnIn()
{
    AnimLayout* layout = mLayout;
    s16 index = mButtonAnim->mIndex;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mTalkStateMachine.change(cState_BtnWait);
}
