#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjJewelMask.hpp"
#include "Types.hpp"

void ObjJewelMask::executeBreak()
{
    ActorModel* model = mModel;
    f32 alpha = model->mAlpha;
    if (alpha != 0.0f) {
        f32 newAlpha = alpha - mFadeSpeed;
        if (newAlpha < 0.0f) newAlpha = 0.0f;
        model->mAlpha = newAlpha;
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mIsDead = true;
    }
}

void ObjJewelMask::executeCrack()
{
    AnimTrack* tracks = mMaterialAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    u32 time = mWaitTimer.mTime;
    if (mWaitTimer.mDuration > time) {
        mWaitTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Break);
}

void ObjJewelMask::executeErase()
{

}
