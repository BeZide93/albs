#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Hud/DoButton.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DoButton::executeValid()
{
    s32 buttonFlags;
    if ((mButtonFlags & 1) == 0) {
        PlayerActionKind actionKind = sPlayerMgr->getActionKind();
        if (actionKind == cPlayerAction_None || (mButtonFlags & 4) != 0) {
            mStateMachine.change(cState_Invalidate);
            return;
        }
        if (mAction == actionKind) return;
        mAction = actionKind;
        mChangeAnim.play(1.0f);
        buttonFlags = mButtonFlags | 1;
    } else {
        s16 index = mChangeAnim.mIndex;
        AnimLayout* layout = mLayout;
        if (index >= 0) {
            s32 trackNum = layout->mTrackNum;
            AnimLayoutTrack* animLayoutTrack2 = (u32)trackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
            if (animLayoutTrack2->mIsPlaying) {
                AnimLayoutTrack* tracks = layout->mTracks;
                if ((u32)trackNum > (u32)index) tracks = &tracks[index];
                if (bits(tracks->mFrame) + (s32)(s32)0xC0000000 != 0xC00000) return;
                updateText();
                return;
            }
        }
        mChangeAnim.stop();
        buttonFlags = mButtonFlags & ~1;
    }
    mButtonFlags = buttonFlags;
    return;
}
