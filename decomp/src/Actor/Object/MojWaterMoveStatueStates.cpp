#include "Actor/Object/MojWaterMoveStatue.hpp"
#include "Types.hpp"

void MojWaterMoveStatue::executeWater()
{
    f32 x;
    mMovesFreely = true;
    mReleasesPlayer = true;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition = mStartPosition;
    mStateMachine.change(cState_Appear);
}

void MojWaterMoveStatue::executeAppear()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition = mStartPosition;
    mStateMachine.change(cState_Wait);
}

void MojWaterMoveStatue::executeRevert()
{
    f32 x;
    if (mFlowVelocity.x != 0.0f || mFlowVelocity.z != 0.0f || isAtTarget()) mStateMachine.change(cState_Wait);
}

void MojWaterMoveStatue::executeValley()
{
    f32 x;
    mMovesFreely = true;
    mReleasesPlayer = true;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition = mStartPosition;
    mStateMachine.change(cState_Appear);
}
