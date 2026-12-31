#include "Actor/Enemy/EnemyNuranuru.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyNuranuru::enterDie()
{
    die(-1);
}

void EnemyNuranuru::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    s32 duration = (s32)getRandom()->getU32(0x28) + 0x3C;
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    playAnim(0, -1, 0);
}

void EnemyNuranuru::enterWalk()
{
    playAnim(1, -1, 0);
    s32 duration = (s32)getRandom()->getU32(0x3C) + 0x78;
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    u32 direction = getRandom()->getU32(4);
    mDirection = direction;
    makeVector(&mDirectionVector, direction << 0x1E, 1.0f);
    mDirectionVector.y = 0.0f;
    mDirectionVector.normalize();
}

void EnemyNuranuru::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 4 : 1);
}

void EnemyNuranuru::executeCreateBomb()
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f toTarget;
    f32 x;
    f32 y;
    f32 z;
    if (getAnim() == 2) {
        if (isAnimEnd()) {
            playAnim(3, -1, 0);
            vector = mPosition;
            vector2.setMul(mForward, 0.6f);
            y = vector2.y;
            z = vector2.z;
            vector3.x = vector2.x;
            vector3.y = y;
            vector3.z = z;
            vector.setSub(vector, vector3);
            spawnGrowingBomb(&vector, mAngle, 3, mId);
        }
    } else {
        s32 framesLeft = mStepTimer.mDuration - mStepTimer.mTime;
        if (framesLeft <= 1) framesLeft = 1;
        vector5 = mStepTarget;
        toTarget.setSub(vector5, mPosition);
        vector6 = toTarget;
        vector4.setMul(vector6, 1.0f / (f32)framesLeft);
        f32 y2 = vector4.y;
        f32 z2 = vector4.z;
        vector7.x = vector4.x;
        vector7.y = y2;
        vector7.z = z2;
        mPosition.setAdd(mPosition, vector7);
        u32 time = mStepTimer.mTime;
        if (time < mStepTimer.mDuration) mStepTimer.mTime = (s32)time + 1;
        if (isAnimEnd()) mStateMachine.change(cState_Walk);
    }
}

void EnemyNuranuru::enterReaction()
{

}

void EnemyNuranuru::exitCreateBomb(s32 next)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyNuranuru::enterCreateBomb()
{
    sead::Vector3f vector;
    sead::Vector3f step;
    f32 x;
    playAnim(2, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mAngleSpeed = 0;
    mStepTimer.mDuration = 6;
    mStepTimer.mRate = 0.16666667f;
    mStepTimer.mTime = 0;
    updateDirections();
    mStepTarget = mPosition;
    step.setMul(mForward, 0.3f);
    vector = step;
    mStepTarget.setAdd(mStepTarget, vector);
}
