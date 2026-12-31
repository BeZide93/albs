#include "Actor/Enemy/EnemyRopeBaseStates.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyRopeBase.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/RandomSpread.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyRopeBase::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyRopeBase::enterFall()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    if ((u8)mStateMachine.mPrevState == cState_SwitchWait) {
        playAnim(3, -1, 0);
    } else {
        playAnim(0, -1, 0);
    }
    setAnimSpeed(0.0f);
    playSE(sead::SafeString("SE_Rope_FALL"), NULL);
}

void EnemyRopeBase::enterWait()
{
    f32 x;
    mEnemyFlags |= 128;
    s32 duration = toInt(getRandomSpread(getRandom(), 30.0f)) + 0x1E;
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyRopeBase::enterWalk()
{
    mEnemyFlags |= 128;
}

void EnemyRopeBase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Fall) return;
    mStateMachine.change(mLife <= 0 ? 7 : 3);
}

void EnemyRopeBase::executeRotateWait()
{
    s32 angleDiff;
    makeVector(&mVelocity, mAngle, mTurnSpeed);
    mVelocity.y = 0.0f;
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mValue = stepEaseOut(&easeOutAngle->mProgress, easeOutAngle->mFrom, easeOutAngle->mTo, easeOutAngle->mStep);
    s32 angle = mEaseOutAngle->getAngle();
    mAngle = angle;
    angleDiff = angle - mTargetAngle;
    if ((u32)absAngle(&angleDiff) < 0x2222222) {
        mVelocity = mWalkVelocity;
        setAnimSpeed(1.0f);
        mStateMachine.change(cState_Walk);
    }
}

void EnemyRopeBase::executeSwitchWait()
{
    bool isOn = isFlagOn(0);
    if (isOn) {
        f32 ground = sMapMgr->getGroundHeightAt(&mPosition, -1);
        f32 gravity = getGravity();
        mStateMachine.change(gravity > mPosition.y - ground ? 3 : 0);
        mEnemyFlags |= 0xB7;
    }
}

void EnemyRopeBase::executeFallAnimWait()
{
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyRopeBase::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyRopeBase::enterRotateWait()
{
    f32 x;
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    s32 targetAngle = mTargetAngle;
    easeOutAngle->mStartAngle = mAngle;
    easeOutAngle->mEndAngle = targetAngle;
    easeOutAngle->mFrom = 0.0f;
    easeOutAngle->mTo = 1.0f;
    easeOutAngle->mStep = 0.06666667f;
    easeOutAngle->mValue = 0.0f;
    easeOutAngle->mProgress = 0.0f;
    EaseOutAngle* easeOutAngle2 = mEaseOutAngle;
    easeOutAngle2->mValue = easeOutAngle2->mFrom;
    easeOutAngle2->mProgress = 0.0f;
    s32 targetAngle2 = mTargetAngle;
    if (!mIsRunning) {
        makeVector(&mVelocity, targetAngle2, 0.04f);
    } else {
        makeVector(&mVelocity, targetAngle2, 0.075f);
    }
    mWalkVelocity = mVelocity;
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    mTurnSpeed = __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ) * 0.5f;
    setAnimSpeed(0.5f);
}

void EnemyRopeBase::enterSwitchWait()
{
    playAnim(3, -1, 0);
    setAnimSpeed(1.0f);
    mEnemyFlags &= ~0xB7;
}

void EnemyRopeBase::enterFallAnimWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(3, -1, 0);
    setAnimSpeed(1.0f);
}
