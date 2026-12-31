#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojQuicksand.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Collision/CollisionBody.hpp"
#include "Types.hpp"

void MojQuicksand::enterWait()
{
    if (mAnimator) {
        AnimRequest animRequest(0, 0xA, false);
        if (mAnimator->playIfChanged(&animRequest)) {
            AnimTrack* tracks = mAnimator->mTracks;
            f32 endFrame = tracks->mEndFrame;
            if (tracks->mFrame != endFrame) {
                tracks->mFrame = endFrame;
                tracks->mIsFrameSet = true;
            }
        }
    }
    if (mStartMaterialAnimator) {
        AnimRequest animRequest2(0, 0xA, false);
        if (mStartMaterialAnimator->playIfChanged(&animRequest2)) {
            AnimTrack* tracks2 = mStartMaterialAnimator->mTracks;
            f32 endFrame2 = tracks2->mEndFrame;
            if (tracks2->mFrame != endFrame2) {
                tracks2->mFrame = endFrame2;
                tracks2->mIsFrameSet = true;
            }
        }
    }
    CollisionBody* collisionBody = mCollisionBody;
    mIsShown = true;
    if (collisionBody) collisionBody->mIsEnabled = true;
}

void MojQuicksand::executePreAppear()
{
    u32 time = mAppearDelay.mTime;
    if (time < mAppearDelay.mDuration) {
        mAppearDelay.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Appear);
}

void MojQuicksand::enterAppear()
{
    Animator* animator = mAnimator;
    mIsShown = true;
    if (animator) {
        AnimRequest animRequest(0, 0xA, false);
        mAnimator->play(&animRequest);
        mAnimator->mTracks->mSpeed = 1.0f;
    }
    if (mStartMaterialAnimator) {
        AnimRequest animRequest2(0, 0xA, false);
        mStartMaterialAnimator->play(&animRequest2);
        mStartMaterialAnimator->mTracks->mSpeed = 1.0f;
    }
    CollisionBody* collisionBody = mCollisionBody;
    if (collisionBody) collisionBody->mIsEnabled = true;
}
