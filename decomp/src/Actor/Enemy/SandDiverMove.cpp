#include "Actor/Enemy/SandDiverMove.hpp"

#include "Actor/Enemy/SandDiver.hpp"
#include "Actor/Enemy/SandDiverState.hpp"
#include "Types.hpp"

void SandDiver::rise(s32 duration)
{
    SandDiverState state = mState;
    if (state == cSandDiverState_Under || state == cSandDiverState_Dive) {
        mTimer.mDuration = duration;
        mState = cSandDiverState_Rise;
        if (duration == 0) {
            mTimer.mRate = 0.0f;
        } else {
            mTimer.mRate = 1.0f / (f32)(u32)duration;
        }
        mTimer.mTime = 0;
    }
}

void SandDiver::dive(s32 duration)
{
    if (mState != cSandDiverState_Above || mSandPillarId != 0) return;
    mTimer.mDuration = duration;
    mState = cSandDiverState_Dive;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    onDiveStart();
}

void SandDiver::dive(s32 duration, f32 depth)
{
    if (mSandPillarId != 0) return;
    mMaxDepth = depth;
    mTimer.mDuration = duration;
    mState = cSandDiverState_Dive;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    onDiveStart();
}
