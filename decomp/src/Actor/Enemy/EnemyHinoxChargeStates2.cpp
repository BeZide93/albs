#include "Actor/Enemy/EnemyHinoxChargeStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyHinoxCharge.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/RandomSpread.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyHinoxCharge::enterFall()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
    setAnimSpeed(0.0f);
    playSE(sead::SafeString("SE_EN_FALL"), NULL);
}

void EnemyHinoxCharge::enterWait()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mEnemyFlags |= 128;
    s32 frames = toInt(getRandomSpread(getRandom(), 10.0f)) + 0xA;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyHinoxCharge::enterWalk()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 2;
    mEnemyFlags |= 128;
    playAnim(mWalkAnim, -1, 0);
    setAnimSpeed(1.0f);
    mWalkStartPosition = mPosition;
    mEaseOutAngle.mFrom = 0.3f;
    mEaseOutAngle.mTo = 1.0f;
    mEaseOutAngle.mStep = 0.05f;
    mEaseOutAngle.mValue = 0.3f;
    mEaseOutAngle.mProgress = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mTargetPosition.x = playerPosition->x;
    mTargetPosition.y = playerPosition->y;
    mTargetPosition.z = playerPosition->z;
}

void EnemyHinoxCharge::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Fall) return;
    mStateMachine.change(mLife <= 0 ? 7 : 4);
}

void EnemyHinoxCharge::enterRunEd()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyHinoxCharge::enterRunSt()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(2, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyHinoxCharge::executeRotateWait()
{
    s32 angleDiff;
    mEaseOutAngle.mValue = stepEaseOut(&mEaseOutAngle.mProgress, mEaseOutAngle.mFrom, mEaseOutAngle.mTo, mEaseOutAngle.mStep);
    s32 angle = mEaseOutAngle.getAngle();
    mAngle = angle;
    makeVector(&mVelocity, angle, mTurnSpeed);
    mVelocity.y = 0.0f;
    angleDiff = mAngle - mTargetAngle;
    if ((u32)absAngle(&angleDiff) < 0x2222222) {
        mVelocity = mWalkVelocity;
        mStateMachine.change(cState_RunSt);
    }
}

void EnemyHinoxCharge::enterStandby()
{

}

void EnemyHinoxCharge::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyHinoxCharge::enterRotateWait()
{
    f32 x;
    s32 targetAngle = mTargetAngle;
    mEaseOutAngle.mStartAngle = mAngle;
    mEaseOutAngle.mEndAngle = targetAngle;
    mEaseOutAngle.mFrom = 0.0f;
    mEaseOutAngle.mValue = 0.0f;
    mEaseOutAngle.mProgress = 0.0f;
    mEaseOutAngle.mTo = 1.0f;
    mEaseOutAngle.mStep = 0.05f;
    s32 targetAngle2 = mTargetAngle;
    makeVector(&mRunVelocity, targetAngle2, 0.14f);
    makeVector(&mVelocity, targetAngle2, 0.04f);
    mWalkVelocity = mVelocity;
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    mTurnSpeed = __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ) * 0.5f;
    s32 turnAngle = mTargetAngle - mStartAngle;
    f32 turnDegrees = (f32)(u32)turnAngle * 8.381903e-8f;
    if (turnAngle < 0) turnDegrees -= 360.0f;
    if (!(turnDegrees > 0.0f)) {
        playAnim(6, 0x18, 0);
        return;
    }
    playAnim(5, 0x18, 0);
}

void EnemyHinoxCharge::executeRunEdPreRotate()
{
    if (isAnimEnd()) mStateMachine.change(cState_RotateWait);
}

void EnemyHinoxCharge::enterRunEdPreRotate()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, -1, 0);
    setAnimSpeed(1.0f);
}
