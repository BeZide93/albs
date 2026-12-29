#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojQuicksand.hpp"

void MojQuicksand::executeAppear()
{
    Animator* animator = mAnimator;
    if (!animator) return;
    AnimTrack* tracks = animator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_Wait);
}
