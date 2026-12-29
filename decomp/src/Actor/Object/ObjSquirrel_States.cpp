#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjSquirrel.hpp"
#include "Types.hpp"

void ObjSquirrel::executeReturn()
{
    f32 x;
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (AnimTrack::isFramePassed(endFrame, tracks->mFrame, tracks->mPrevFrame, endFrame)) {
        if (!isPlayerInRange(4.0f, 0.0f)) {
            f32 dx = mReturnStart.x - mPosition.x;
            f32 dz = mReturnStart.z - mPosition.z;
            if (mReturnDistance <= __builtin_sqrtf(dx * dx + dz * dz)) mStateMachine.change(cState_Wait);
        } else {
            mStateMachine.change(cState_Escape);
        }
    }
}

void ObjSquirrel::executeSearch()
{
    if (mFlagNums[0] == 0) {
        if (!isPlayerInRange(4.0f, 0.0f)) goto L19;
    } else if (!isFlagOn(0)) {
        goto L19;
    }
    mStateMachine.change(cState_Escape);
    return;
L19:;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void ObjSquirrel::executeEscape()
{
    leaveWhenOutOfView();
}
