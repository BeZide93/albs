#include "Actor/Boss/EnemyDeguRockStates5.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Enemy/AttackCollider.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyDeguRock::exitLowerMoveToTarget(s32 next)
{
    mEruptionAttack->disable();
    xlink::EventELink* event = mEruptionEffect.mEvent;
    if (event && event->mId == mEruptionEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    mIsFireOut = false;
}

void EnemyDeguRock::exitOpeningLookMaguma(s32 next)
{

}

void EnemyDeguRock::exitPrepareHeadAttack(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

void EnemyDeguRock::exitStraightStepAfter(s32 next)
{

}

void EnemyDeguRock::enterLowerNoFireMoveToTarget()
{
    enterLowerMoveToTarget();
}

void EnemyDeguRock::enterLowerMoveToTarget()
{
    s32 handle[3];
    f32 x;
    s8 targetPoint = mTargetPoint;
    s32 v = targetPoint * 3;
    s32 point = (s32)((u8*)this + v * 4 + 0x900);
    mTargetPosition.x = field<f32>(this, v * 4 + 0x900);
    mTargetPosition.y = field<f32>(point, 0x4);
    mTargetPosition.z = field<f32>(point, 0x8);
    mEruptionScale.x = 0.1f;
    mEruptionScale.y = 0.1f;
    mEruptionScale.z = 0.1f;
    mSwimSpeed = 0.0f;
    mPosition.y = 0.0f;
    if ((u8)mStateMachine.mState == cState_LowerMoveToTarget) {
        playAnim(2, 6, 0);
        if (!mEventPlayer.mEffects) {
            mEruptionEffect.mEvent = NULL;
            mEruptionEffect.mId = 0;
        } else {
            xlink::EventELink* event = mEruptionEffect.mEvent;
            if (event && event->mId == mEruptionEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Eruption");
            mEruptionEffect = (*(xlink::HandleELink*)handle);
        }
    } else {
        playAnim(1, 6, 0);
    }
    mIsFireOut = false;
    mFireOutTimer.mDuration = 0;
    mFireOutTimer.mRate = 0.0f;
    mFireOutTimer.mTime = 0;
}

void EnemyDeguRock::enterOpeningLookMaguma()
{
    f32 x;
    f32 y;
    mEnemyFlags &= ~16;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelOffset.y = -2.5f;
    mPosition.y = -6.0f;
    sead::Vector3f* at = sCameraMgr->getAt();
    x = at->x;
    y = at->y;
    mCameraStartAt.z = at->z;
    mCameraStartAt.x = x;
    mCameraStartAt.y = y;
}

void EnemyDeguRock::enterPrepareHeadAttack()
{
    sead::Vector3f vector;
    sead::Vector3f step2;
    sead::Vector3f toTarget;
    sead::Vector3f direction;
    s32 angleDiff;
    sead::Vector3f step;
    f32 z;
    f32 x;
    f32 y;
    playAnim(0x13, 6, 0);
    unkC34 = 0.0f;
    mTargetNeckStretch = 0.0f;
    mIsHeadWallChecked = false;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mHeadAttackTarget.x = playerPosition->x;
    mHeadAttackTarget.y = playerPosition->y;
    mHeadAttackTarget.z = playerPosition->z;
    toTarget.setSub(mHeadAttackTarget, mPosition);
    z = toTarget.z;
    direction.x = toTarget.x;
    direction.z = z;
    direction.y = 0.0f;
    direction.normalize();
    s32 targetAngle = angleOf(direction);
    angleDiff = mAngle - targetAngle;
    if ((u32)absAngle(&angleDiff) < 0x11C71C60) {
        f32 animFrameMax3 = getAnimFrameMax();
        mHeadAttackTurnSpeed = toInt((f32)(targetAngle - mAngle) / animFrameMax3);
    } else if (targetAngle - mAngle <= 0) {
        mHeadAttackTurnSpeed = toInt(-((f32)0x11C71C60 / getAnimFrameMax()));
    } else {
        mHeadAttackTurnSpeed = toInt((f32)0x11C71C60 / getAnimFrameMax());
    }
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    f32 dx = mJointCallback.mHeadPosition.x - mHeadAttackTarget.x;
    f32 dz = mJointCallback.mHeadPosition.z - mHeadAttackTarget.z;
    if (__builtin_sqrtf(dx * dx + dz * dz) > 8.2f) {
        step.setMul(direction, 1.0f);
        y = step.y;
        f32 z2 = step.z;
        vector.x = step.x;
        vector.y = y;
        vector.z = z2;
        step2.setDiv(vector, getAnimFrameMax());
        f32 z3 = step2.z;
        mVelocity.x = step2.x;
        mVelocity.z = z3;
    }
}

void EnemyDeguRock::enterStraightStepAfter()
{
    playAnim(0xF, 1, 0);
    sCameraMgr->shake(1);
}

void EnemyDeguRock::executePrepareCarapaceAttack()
{
    f32 newSpinRate;
    f32 x;
    if ((s32)mSpinStartTimer.mTime == 0x1E) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        mSpinTargetPosition.x = playerPosition->x;
        mSpinTargetPosition.y = playerPosition->y;
        mSpinTargetPosition.z = playerPosition->z;
    }
    if (getAnim() == 16) {
        if (isAnimEnd()) playAnim(0x11, 1, 0);
    } else {
        u32 time = mSpinStartTimer.mTime;
        if (mSpinStartTimer.mDuration > time) mSpinStartTimer.mTime = (s32)time + 1;
        f32 spinRate = mSpinRate;
        f32 spinRateDiff = 1.0f - spinRate;
        if (spinRateDiff > 0.011111111f) {
            newSpinRate = spinRate + 0.011111111f;
        } else {
            if (!(spinRateDiff < -0.011111111f)) {
                mSpinRate = 1.0f;
                goto L2B;
            }
            newSpinRate = spinRate - 0.011111111f;
        }
        mSpinRate = newSpinRate;
    L2B:;
        mAngle = toInt(mSpinRate * 178956976.0f) + mAngle;
        if (mSpinStartTimer.mTime >= mSpinStartTimer.mDuration) mStateMachine.change(cState_CarapaceAttack);
    }
}

// A shape update that does nothing.
void EnemyDeguRock::updateNoShape()
{

}
