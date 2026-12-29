#include "Actor/Enemy/EnemyDeadRockStates.hpp"

#include "Actor/Enemy/EnemyDeadRock.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyDeadRock::executeKyorokyoro()
{
    if ((s32)mStateMachine.mTimer >= 0x64) mStateMachine.change(cState_Turn);
}

void EnemyDeadRock::enterReaction()
{
    bool isSpinning = mIsSpinning;
    if (!isSpinning) {
        mAngleSpeed = isSpinning;
    } else {
        mAngleSpeed = -sEnemyDeadRockSpinSpeed;
        mSpinDeceleration = sEnemyDeadRockSpinDeceleration;
    }
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

void EnemyDeadRock::enterUniqueDie()
{
    sead::Vector3f vector;
    s32 v;
    F3 q1;
    mEnemyFlags |= 0x4000;
    q1 = takeHitWithoutReaction();
    f32 x = q1.v[0];
    f32 x2 = q1.v[1];
    f32 x3 = q1.v[2];
    vector.x = x;
    vector.y = x2;
    vector.z = x3;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.setMul(vector, 0.18f);
    mDieVelocity.x = 0.0f;
    mDieVelocity.y = 0.0f;
    mDieVelocity.z = 0.0f;
    mDieVelocity.setMul(vector, 0.0f);
    mDieTimer.mDuration = 0x28;
    mDieTimer.mRate = 0.025f;
    mDieTimer.mTime = 0;
    mDieTurnTimer.mDuration = 4;
    mDieTurnTimer.mRate = 0.25f;
    mDieTurnTimer.mTime = 0;
    mDieStartAngle = mAngle;
    playAnim(7, -1, 0);
    playMaterialAnim(2, 0);
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(1.0f);
    updateMaterialAnim(0);
    playSE(sead::SafeString("SE_EN_BREAK_STONE"), NULL);
}

void EnemyDeadRock::enterKyorokyoro()
{
    playAnim(3, 5, 0);
}

void EnemyDeadRock::executePetrifactionStop()
{
    if (mStateMachine.mTimer >= (u32)mPetrifiedFrames) mStateMachine.change(cState_PetrifactionShake);
}

void EnemyDeadRock::executePetrifactionShake()
{
    if (isAnimEnd()) {
        s32 v2 = (u8)(mShakeCount + 1);
        mShakeCount = v2;
        if ((u32)v2 < 7) {
            setAnimFrame(0.0f);
            return;
        }
        mStateMachine.change(cState_PetrifactionRevive);
    }
}

void EnemyDeadRock::executePetrifactionStart()
{
    if (isAnimEnd()) {
        mPetrifiedFrames = 0x12C;
        mStateMachine.change(cState_PetrifactionStop);
    }
}

void EnemyDeadRock::executePetrifactionRevive()
{
    if (bits(getAnimFrame()) + (s32)(s32)0xC0000000 == 0x1E00000) {
        changeHitAttr(mDefaultHitAttr);
        setShapeAttribute(mBodyShape, 0, 0, 1);
        setShapeAttribute(mBody2Shape, 0, 0, 1);
        mPetrifiedBody.mIsEnabled = false;
    }
    if (isAnimEnd()) mStateMachine.change(cState_Kyorokyoro);
}

void EnemyDeadRock::enterPetrifactionStop()
{
    playMaterialAnim(0, 0);
    setMaterialAnimFrame(1.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    mStateMachine.mTimer = 0;
}

void EnemyDeadRock::enterPetrifactionShake()
{
    playAnim(5, -1, 0);
    mShakeCount = 0;
}

void EnemyDeadRock::enterPetrifactionStart()
{
    changeHitAttr(mPetrifiedHitAttr);
    setShapeAttribute(mBodyShape, 5, 0, 1);
    setShapeAttribute(mBody2Shape, 5, 0, 1);
    mPetrifiedBody.mIsEnabled = true;
}
