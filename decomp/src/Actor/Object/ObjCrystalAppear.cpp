#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjCrystal.hpp"
#include "Types.hpp"

void ObjCrystal::executeAppear()
{
    u16 appearDelay = mAppearDelay;
    if (appearDelay != 0) {
        s32 v = (appearDelay - 1) * 0x10000;
        mAppearDelay = (u32)v >> 16;
        if ((s32)((u32)v >> 16) == 0) {
            mModel->setVisible(true);
            mAnimator->mTracks->mSpeed = 1.0f;
        }
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void ObjCrystal::enterAppear()
{
    mAppearDelay = 0x3C;
}
