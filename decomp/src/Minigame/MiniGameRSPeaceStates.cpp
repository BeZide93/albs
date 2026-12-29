#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Minigame/MiniGameRSPeace.hpp"
#include "Types.hpp"

void MiniGameRSPeace::enterDie()
{
    die(-1);
}

void MiniGameRSPeace::enterMove()
{
    f32 x;
    mSpeed = 0.1f;
    changeAnim(1, 0, 0);
    s32 moveAngle = mMoveAngle;
    f32* p = &sSinCosTable[((u32)moveAngle >> 0x18) * 4];
    f32 speed = mSpeed;
    mVelocity.x = (*p + p[1] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    mVelocity.z = (p[2] + p[3] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
}

void MiniGameRSPeace::enterWait()
{
    s32 v = mDirection + (s32)(s32)0x80000000;
    mDirection = v;
    mAngle = 0;
    mMoveAngle = v + 0x20000000 & (s32)0xC0000000;
    changeAnim(0, 0, 0);
    mSpeed = 0.0f;
    mWaitTimer.mDuration = 0x3C;
    mWaitTimer.mRate = 0.016666668f;
    mWaitTimer.mTime = 0;
}

void MiniGameRSPeace::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 3 : 1);
}

void MiniGameRSPeace::enterReaction()
{

}
