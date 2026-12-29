#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/GameOver.hpp"
#include "Types.hpp"

void GameOver::executeBtnIn()
{
    s16 index = mButtonAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mButtonAnim.stop();
    mStateMachine.change(cState_SelectCnt);
}
