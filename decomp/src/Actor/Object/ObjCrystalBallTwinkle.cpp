#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjCrystalBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"

void ObjCrystalBall::enterTwinkle()
{
    AnimRequest request(1, 0, false);
    mAnimator->play(&request);
}

void ObjCrystalBall::executeTwinkleReset()
{
    AnimTrack* track = mAnimator->mTracks;
    if (track->mIsLoop) return;
    if (!(track->mSpeed >= 0.0f)) {
        if (!(track->mFrame <= 0.0f)) return;
    } else if (track->mFrame != track->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_Wait);
}

void ObjCrystalBall::executeTwinkleStart()
{
    AnimTrack* track = mAnimator->mTracks;
    if (track->mIsLoop) return;
    if (!(track->mSpeed >= 0.0f)) {
        if (!(track->mFrame <= 0.0f)) return;
    } else if (track->mFrame != track->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_Twinkle);
}

void ObjCrystalBall::enterTwinkleEnd()
{
    AnimRequest request(2, 0, false);
    mAnimator->play(&request);
}

void ObjCrystalBall::enterTwinkleLow()
{
    AnimRequest request(4, 0, false);
    mAnimator->play(&request);
}

void ObjCrystalBall::enterTwinkleReset()
{
    AnimRequest request(3, 0, false);
    mAnimator->play(&request);
}

void ObjCrystalBall::enterTwinkleStart()
{
    AnimRequest request(0, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
}
