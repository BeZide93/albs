#include "Actor/Enemy/EnemyGoozeBaseStates.hpp"

#include "Actor/Enemy/EnemyGoozeBase.hpp"
#include "Math/DirectionVector.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/RandomSpread.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyGoozeBase::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyGoozeBase::enterWait()
{
    f32 x;
    s32 frames = toInt(getRandomSpread(getRandom(), 30.0f)) + 0x3C;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, 6, 0);
}

void EnemyGoozeBase::enterWalk()
{
    sead::Vector3f directionVector;
    sead::Vector3f walkVelocity;
    sead::Vector3f product;
    f32 x;
    mEnemyFlags |= 128;
    mDirection = getRandom()->getU32(4);
    mTimer.mDuration = 0xA0;
    mTimer.mRate = 0.00625f;
    mTimer.mTime = 0;
    s8 direction = mDirection;
    directionVector.x = 0.0f;
    directionVector.y = 0.0f;
    directionVector.z = 0.0f;
    getDirectionVector4(direction, &directionVector);
    product.setMul(directionVector, 0.08f);
    walkVelocity = product;
    copyXZ(&mVelocity, &walkVelocity);
    playAnim(1, -1, 0);
}

void EnemyGoozeBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Walk) {
        if (mLife > 0) {
            mExtraSphereMask &= ~1;
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyGoozeBase::enterReaction()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    setExtraSphere(&sEnemyGoozeReactionSphereOffset, 0, 0.8f);
}
