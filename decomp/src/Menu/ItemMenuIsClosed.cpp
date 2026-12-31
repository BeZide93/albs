#include "Menu/ItemMenuIsClosed.hpp"

#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemMenu.hpp"
#include "Types.hpp"

bool ItemMenu::isClosed()
{
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 3 && !mIsOpening) {
        s16 index = unk1B8.mIndex;
        AnimLayout* layout = mLayout;
        if (index >= 0) {
            AnimLayoutTrack* tracks = layout->mTracks;
            if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
            if (tracks->mIsPlaying) return false;
        }
        return true;
    }
    return false;
}

bool ItemMenu::isReady()
{
    s8 state = mStateMachine.mState;
    if (state == 1 || state == 3) {
        s16 index = unk1B8.mIndex;
        AnimLayout* layout = mLayout;
        if (index >= 0) {
            s32 trackNum = layout->mTrackNum;
            AnimLayoutTrack* animLayoutTrack = (u32)trackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
            if (animLayoutTrack->mIsPlaying) {
                AnimLayoutTrack* tracks = layout->mTracks;
                if ((u32)trackNum > (u32)index) tracks = &tracks[index];
                if (tracks->mPrevFrame != tracks->mFrame) return false;
            }
        }
        return true;
    }
    return false;
}
