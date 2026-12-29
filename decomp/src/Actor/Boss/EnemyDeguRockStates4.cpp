#include "Actor/Boss/EnemyDeguRockStates4.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Boss/EnemyDeguRockStates2.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/AttackCollider.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitChecker.hpp"
#include "Collision/HitCheckerCheck.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyDeguRock::exitBackStepAfter(s32 next)
{
    mAttacksAfterBackStep = true;
}

void EnemyDeguRock::exitSideStepAfter(s32 next)
{

}

void EnemyDeguRock::exitTurnStepAfter(s32 next)
{
    mJointCallback.mLooksAtPlayer = false;
}

void EnemyDeguRock::enterBackStepAfter()
{
    playAnim(0xF, 1, 0);
    sCameraMgr->shake(1);
}

void EnemyDeguRock::enterSideStepAfter()
{
    playAnim(0xF, 1, 0);
    sCameraMgr->shake(1);
}

void EnemyDeguRock::enterTurnStepAfter()
{
    playAnim(0xF, 1, 0);
    sCameraMgr->shake(1);
    mJointCallback.mLooksAtPlayer = true;
}

void EnemyDeguRock::executeLowerNoFireMoveToTarget()
{
    executeLowerMoveToTarget();
}

void EnemyDeguRock::executeLowerMoveToTarget()
{
    s32 bb0[27];
    s32 isErupting;
    u32 fireOutTime;
    u32 fireOutFrames;
    s32 targetY;
    s32 targetZ;
    s32 targetX;
    f32 newSpeed;
    sead::Vector3f* playerPosition2;
    f32 playerDx;
    f32 playerDz;
    f32 swimSpeed3;
    f32 newSwimSpeed;
    s32 angle;
    f32 swimSpeed4;
    f32* sinCos;
    f32 x46;
    f32 scaleDistance;
    f32 x44;
    f32 x45;
    f32 y = mDefaultBodySize.y;
    f32 x = mDefaultBodySize.z * 0.75f;
    mBodySize.x = mDefaultBodySize.x * 0.75f;
    mBodySize.y = y;
    mBodySize.z = x;
    if ((u8)mStateMachine.mState == cState_LowerMoveToTarget) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        targetX = bits(playerPosition->x);
        targetY = bits(playerPosition->y);
        targetZ = bits(playerPosition->z);
    } else {
        targetY = bits(mTargetPosition.y);
        targetZ = bits(mTargetPosition.z);
        targetX = bits(mTargetPosition.x);
    }
    field<s32>(bb0, 0x2C) = targetX;
    field<s32>(bb0, 0x30) = targetY;
    field<s32>(bb0, 0x34) = targetZ;
    ((sead::Vector3f*)bb0)->setSub(*(sead::Vector3f*)((s32)bb0 + 0x2C), mPosition);
    copy<3>((void*)((s32)bb0 + 0x38), bb0);
    field<s32>(bb0, 0x8) = angleOf(*(sead::Vector3f*)((s32)bb0 + 0x38));
    f32 dx = mPosition.x - field<f32>(bb0, 0x2C);
    f32 dz = mPosition.z - field<f32>(bb0, 0x34);
    f32 distance = __builtin_sqrtf(dx * dx + dz * dz);
    f32 offsetY = mModelOffset.y;
    mModelOffset.y = offsetY + (-2.5f - offsetY) * 0.03f;
    field<f32>(bb0, 0x44) = 0.0f;
    field<f32>(bb0, 0x48) = 5.0f;
    field<f32>(bb0, 0x4C) = 0.0f;
    f32 scaleY = mEruptionScale.y;
    field<f32>(bb0, 0x50) = 0.0f;
    field<f32>(bb0, 0x54) = 5.0f + scaleY * 13.0f;
    field<f32>(bb0, 0x58) = 0.0f;
    sead::Matrix34f* matrix34f = &mModel->mViewMatrix;
    transformPoint((sead::Vector3f*)((s32)bb0 + 32), matrix34f, (sead::Vector3f*)((s32)bb0 + 0x44));
    transformPoint((sead::Vector3f*)((s32)bb0 + 0x5C), matrix34f, (sead::Vector3f*)((s32)bb0 + 0x50));
    if ((u8)mStateMachine.mState == cState_LowerMoveToTarget) {
        u32 timer = mStateMachine.mTimer;
        if ((s32)timer >= 0x1E) {
            isErupting = 1;
            if (mIsFireOut) goto LA9;
            if ((s32)timer < 0x50) goto L122;
            moveCapsule(mEruptionHitChecker, (sead::Vector3f*)((s32)bb0 + 32), (sead::Vector3f*)((s32)bb0 + 0x5C), mEruptionScale.x);
            if (!mEruptionHitChecker->check()) goto LA6;
            mNoDamageTimer.mDuration = 0x3C;
            mNoDamageTimer.mRate = 0.016666668f;
            mNoDamageTimer.mTime = 0;
            playSE(sead::SafeString("SE_DeguRock_FireSplash_Shouka"), NULL);
            xlink::EventELink* event = mEruptionEffect.mEvent;
            if (event && event->mId == mEruptionEffect.mId) {
                event->mFlags = event->mFlags & ~0x44 | 8;
                event->killEmitterSet();
            }
            mEruptionAttack->disable();
            xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
            if (effectUser) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)bb0 + 8), effectUser, "IceHit");
            mIsFireOut = true;
            mFireOutTimer.mDuration = 0x60;
            mFireOutTimer.mRate = 0.010416667f;
            mFireOutTimer.mTime = 0;
            return;
        }
    }
    isErupting = 0;
LA6:;
    if (mIsFireOut) goto LA9;
    if (isErupting == 0) {
        if (distance < 0.5f) {
            startLowerWait(-1);
            return;
        }
        approach(&mAngle, field<s32>(bb0, 0x8), 0.015f);
        f32 swimSpeed = mSwimSpeed;
        if (distance >= 3.0f) {
            mSwimSpeed = swimSpeed + (0.075f - swimSpeed) * 0.03f;
            goto L15B;
        }
        newSwimSpeed = swimSpeed + (0.02f - swimSpeed) * 0.3f;
        goto L14B;
    }
L122:;
    playerPosition2 = Actor::getPlayerPosition();
    playerDx = playerPosition2->x - mPosition.x;
    playerDz = playerPosition2->z - mPosition.z;
    if (__builtin_sqrtf(playerDx * playerDx + playerDz * playerDz) > 1.2f) {
        approach(&mAngle, field<s32>(bb0, 0x8), 0.1f);
        f32 swimSpeed2 = mSwimSpeed;
        mSwimSpeed = swimSpeed2 + (0.085f - swimSpeed2) * 0.03f;
        goto L15B;
    }
    swimSpeed3 = mSwimSpeed;
    newSwimSpeed = swimSpeed3 + (0.01f - swimSpeed3) * 0.03f;
L14B:;
    mSwimSpeed = newSwimSpeed;
L15B:;
    angle = mAngle;
    sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
    swimSpeed4 = mSwimSpeed;
    mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * swimSpeed4;
    mVelocity.z = (sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * swimSpeed4;
    if (isErupting == 0) {
        mEruptionAttack->disable();
        goto L1A6;
    }
    ((sead::Vector3f*)((s32)bb0 + 16))->setSub(sead::Vector3f::ones, mEruptionScale);
    x44 = field<f32>(bb0, 0x10);
    x45 = field<f32>(bb0, 0x14);
    x46 = field<f32>(bb0, 0x18);
    scaleDistance = __builtin_sqrtf(x44 * x44 + x45 * x45 + x46 * x46);
    if (scaleDistance <= 0.05f) {
        mEruptionScale = *&sead::Vector3f::ones;
    } else {
        f32 x48 = 1.0f / scaleDistance;
        field<f32>(bb0, 0x10) = x44 * x48;
        field<f32>(bb0, 0x14) = x45 * x48;
        field<f32>(bb0, 0x18) = x46 * x48;
        mEruptionScale.setMulAdd(0.05f, *(sead::Vector3f*)((s32)bb0 + 16), mEruptionScale);
    }
    mEruptionAttack->enableCapsule((sead::Vector3f*)((s32)bb0 + 32), (sead::Vector3f*)((s32)bb0 + 0x5C), mEruptionScale.x * 1.3f);
    if (mFireTimer.mTime < mFireTimer.mDuration) goto L1A6;
    startLowerWait(0xA);
    goto L1A6;
LA9:;
    fireOutTime = mFireOutTimer.mTime;
    fireOutFrames = mFireOutTimer.mDuration;
    if (fireOutTime < fireOutFrames) {
        fireOutTime = (s32)fireOutTime + 1;
        mFireOutTimer.mTime = fireOutTime;
    }
    if (fireOutTime >= fireOutFrames) {
        mFireTimer.mDuration = 0;
        mFireTimer.mRate = 0.0f;
        mFireTimer.mTime = 0;
        startLowerWait(0);
    } else {
        if ((s32)fireOutFrames != 0 && (s32)fireOutTime != 0 && (f32)(u32)fireOutTime * mFireOutTimer.mRate >= 0.35f) {
            f32 swimSpeed5 = mSwimSpeed;
            f32 speedStep = (0.01f - swimSpeed5) * 0.015f;
            if (!(0.0f < speedStep)) speedStep = -speedStep;
            if (speedStep < 0.001f) {
                speedStep = 0.001f;
            } else if (speedStep > 3.40282347e38f) {
                speedStep = 3.40282347e38f;
            }
            if (!(swimSpeed5 < 0.01f)) {
                if (!(swimSpeed5 > 0.01f)) goto LFE;
                newSpeed = swimSpeed5 - speedStep;
                if (newSpeed <= 0.01f || newSpeed > swimSpeed5) goto LD5;
            } else {
                newSpeed = swimSpeed5 + speedStep;
                if (0.01f <= newSpeed || swimSpeed5 > newSpeed) goto LD5;
            }
            mSwimSpeed = newSpeed;
            goto LFE;
        LD5:;
            mSwimSpeed = 0.01f;
        }
    LFE:;
        s32 angle2 = mAngle;
        f32* sinCos2 = &sSinCosTable[((u32)angle2 >> 0x18) * 4];
        f32 swimSpeed6 = mSwimSpeed;
        mVelocity.x = (*sinCos2 + sinCos2[1] * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f)) * swimSpeed6;
        mVelocity.z = (sinCos2[2] + sinCos2[3] * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f)) * swimSpeed6;
    }
L1A6:;
    mPosition.y = 0.0f;
}

void EnemyDeguRock::executeOpeningLookMaguma()
{
    mModelOffset.y = -2.5f;
    mPosition.y = -6.0f;
    f32 cameraX = mPosition.x + sEnemyDeguRockOpeningCameraOffset.x;
    mCameraAt.x = cameraX;
    f32 cameraY = mCameraStartAt.y + sEnemyDeguRockOpeningCameraOffset.y;
    mCameraAt.y = cameraY;
    f32 cameraZ = mPosition.z + sEnemyDeguRockOpeningCameraOffset.z;
    mCameraAt.z = cameraZ;
    mShakenCameraAt.z = cameraZ;
    mShakenCameraAt.x = cameraX;
    mShakenCameraAt.y = cameraY;
    mEvent.updateEntry();
    if ((s32)mStateMachine.mTimer > 0x96) mStateMachine.change(cState_OpeningFloat);
}

void EnemyDeguRock::executePrepareHeadAttack()
{
    sead::Vector3f toTarget;
    f32 distance;
    sead::Vector3f offset;
    if (!mIsHeadWallChecked) {
        mIsHeadWallChecked = true;
        offset.setSub(mHeadAttackTarget, mJointCallback.mHeadPosition);
        toTarget = offset;
        s32 targetAngle = angleOf(toTarget);
        LineHit hit;
        distance = 8.2f;
        if (checkWall(targetAngle, &hit, &distance) && hit.mRate <= 0.45f) {
            startCounterattack();
            return;
        }
    }
    mAngle = mHeadAttackTurnSpeed + mAngle;
    if (isAnimEnd()) mStateMachine.change(cState_HeadAttack);
}

void EnemyDeguRock::executeStraightStepAfter()
{
    if (isAnimEnd()) {
        mWavesNeck = true;
        mStateMachine.change(cState_PrepareHeadAttack);
    }
}

void EnemyDeguRock::exitCarapaceAttack(s32 next)
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mHeadAttackNum = 0;
    disableAttack();
}

void EnemyDeguRock::exitOpeningEndWait(s32 next)
{
    mEvent.clearActorsActive(cActorId_584);
    BossEvent::startFight();
    mEnemyFlags |= 16;
}

void EnemyDeguRock::enterCarapaceAttack()
{
    sead::Vector3f toTarget;
    sead::Vector3f offset;
    f32 x;
    sCameraMgr->shake(1);
    offset.setSub(mSpinTargetPosition, mPosition);
    toTarget = offset;
    s32 targetAngle = angleOf(toTarget);
    mSpinMoveAngle = (getRandom()->getU32(4) * 0x5B05B << 5) + targetAngle + (s32)(s32)0xFE93E940;
    mSpinMoveTimer.mDuration = 0x168;
    mSpinMoveTimer.mRate = 0.0027777778f;
    mSpinMoveTimer.mTime = 0;
    mSpinRate = 1.0f;
    mTargetSpinMoveRate = 1.0f;
    mSpinMoveRate = 0.0f;
    s32 spinMoveAngle = mSpinMoveAngle;
    f32* sinCos = &sSinCosTable[((u32)spinMoveAngle >> 0x18) * 4];
    mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(spinMoveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.23f;
    mVelocity.z = (sinCos[2] + sinCos[3] * ((f32)(u32)(spinMoveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.23f;
    mHeadHitNum = 0;
    enableAttack();
    changeAnim(0x11, 1, 0);
    mSpinEndTimer.mDuration = 0x10E;
    mSpinEndTimer.mRate = 0.0037037036f;
    mSpinEndTimer.mTime = 0;
}

void EnemyDeguRock::enterHotBlastAttack()
{
    sead::Vector3f scale;
    f32 x;
    sCameraMgr->shake(2);
    AttackCollider* hotBlastAttack = mHotBlastAttack;
    f32 diameter = mCollisionRadius * 2.0f;
    scale.x = diameter;
    scale.y = 1.0f;
    scale.z = diameter;
    hotBlastAttack->enable(&mPosition, &scale, 0, 0);
    CollisionShape* shape = mHotBlastAttack->mShape;
    s32 flags = shape->mFlags | 8;
    shape->mFlags = flags;
    mHotBlastAttack->mShape->mFlags = flags | 0x20000;
    mHotBlastAttack->mShape->mFlags = flags | 0x22000;
    playAnim(0x18, 6, 0);
}

void EnemyDeguRock::enterOpeningEndWait()
{
    mEvent.endEntry();
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
}

void EnemyDeguRock::executeJumpToUpperEndWait()
{
    if (mEvent.update()) mStateMachine.change(cState_Wait);
}

void EnemyDeguRock::executeOpeningEruptFinish()
{
    StateMachine<EnemyDeguRock>* stateMachine;
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    mShakenCameraAt = mCameraAt;
    mCameraShakePhase += 0x2AAAAA80;
    f32 shakeSize = mCameraShakeSize - 0.005f;
    if (shakeSize < 0.0f) shakeSize = 0.0f;
    mCameraShakeSize = shakeSize;
    mEvent.updateEntry();
    if (getAnim() == 6) {
        stateMachine = (StateMachine<EnemyDeguRock>*)isAnimEnd();
        if (stateMachine) changeAnim(0, 6, 0);
    } else {
        stateMachine = &mStateMachine;
        if ((s32)mStateMachine.mTimer > mEruptAnimFrames) stateMachine->change(cState_OpeningEndWait);
    }
}

void EnemyDeguRock::executeCarapaceAttackAfter()
{
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyDeguRock::exitHeadAttackAfter(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

void EnemyDeguRock::exitOpeningFloating(s32 next)
{

}

void EnemyDeguRock::exitPrepareBackStep(s32 next)
{

}

void EnemyDeguRock::exitPrepareHotBlast(s32 next)
{

}

void EnemyDeguRock::exitPrepareSideStep(s32 next)
{

}

void EnemyDeguRock::exitPrepareTurnStep(s32 next)
{
    mJointCallback.mLooksAtPlayer = false;
}

void EnemyDeguRock::executeHotBlastAttackAfter()
{
    s32 backAngleDiff;
    sead::Vector3f toPlayer;
    sead::Vector3f offset;
    if (isAnimEnd()) {
        offset.setSub(*Actor::getPlayerPosition(), mPosition);
        toPlayer = offset;
        s32 playerAngle = angleOf(toPlayer);
        backAngleDiff = mAngle - playerAngle + (s32)(s32)0x80000000;
        if ((u32)absAngle(&backAngleDiff) >= 0x40000000) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_PrepareCarapaceAttack);
        unkBC8 = 0;
        playSE(sead::SafeString("SE_DeguRock_SPIN_START"), NULL);
    }
}

void EnemyDeguRock::enterHeadAttackAfter()
{
    playAnim(0x15, 1, 0);
}

void EnemyDeguRock::enterOpeningFloating()
{
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    playAnim(0, 6, 0);
}

void EnemyDeguRock::enterPrepareBackStep()
{
    playAnim(0xD, 6, 0);
}

void EnemyDeguRock::enterPrepareHotBlast()
{
    playAnim(0x16, 6, 0);
    mIsHotBlastDue = false;
}

void EnemyDeguRock::enterPrepareSideStep()
{
    sead::Vector3f offset4;
    sead::Vector3f offset3;
    s32 target2[3];
    s32 target1[5];
    sead::Vector3f offset1;
    sead::Vector3f offset2;
    sead::Vector3f offset;
    f32 x;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    offset.setSub(mPosition, *playerPosition);
    f32 x5 = offset.x;
    f32 y = offset.y;
    f32 z = offset.z;
    offset1.x = x5;
    offset1.y = y;
    offset1.z = z;
    offset2.x = x5;
    offset2.y = y;
    offset2.z = z;
    rotateY(&offset1, 0x15555540);
    rotateY(&offset2, -0x15555540);
    offset3.setAdd(*playerPosition, offset1);
    copy<3>(target1, &offset3);
    offset4.setAdd(*playerPosition, offset2);
    s32 y2 = bits(offset4.y);
    f32 x22 = offset4.x;
    f32 z2 = offset4.z;
    field<f32>(target2, 0x0) = x22;
    field<s32>(target2, 0x4) = y2;
    field<f32>(target2, 0x8) = z2;
    f32 x23 = mPosition.x;
    f32 z3 = mPosition.z;
    f32 dx1 = field<f32>(target1, 0x0) - x23;
    f32 dz1 = field<f32>(target1, 0x8) - z3;
    s32 isFirstFarther = __builtin_sqrtf(dx1 * dx1 + dz1 * dz1) > __builtin_sqrtf((x22 - x23) * (x22 - x23) + (z2 - z3) * (z2 - z3)) ? 1 : 0;
    s32 sideStepTarget = (s32)(isFirstFarther != 0 ? target1 : target2);
    unkC78 = isFirstFarther;
    mSideStepTarget.x = field<f32>(sideStepTarget, 0x0);
    mSideStepTarget.y = field<f32>(sideStepTarget, 0x4);
    mSideStepTarget.z = field<f32>(sideStepTarget, 0x8);
    playAnim(0xD, 6, 0);
}

void EnemyDeguRock::enterPrepareTurnStep()
{
    sead::Vector3f toPlayer;
    s32 angleDiff;
    sead::Vector3f offset;
    f32 x;
    s32 turnsInPlace;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mStepLookPosition.x = playerPosition->x;
    mStepLookPosition.y = playerPosition->y;
    mStepLookPosition.z = playerPosition->z;
    offset.setSub(mStepLookPosition, mPosition);
    toPlayer = offset;
    s32 playerAngle = angleOf(toPlayer);
    angleDiff = mAngle - playerAngle;
    if ((u32)absAngle(&angleDiff) < 0x2AAAAA80) {
        turnsInPlace = 1;
    } else {
        turnsInPlace = 0;
    }
    mTurnsInPlace = turnsInPlace;
    if (turnsInPlace == 0) playAnim(0xD, 6, 0);
    mJointCallback.mLooksAtPlayer = true;
}

void EnemyDeguRock::executePrepareStraightStep()
{
    if (isAnimEnd()) mStateMachine.change(cState_StraightStep);
}
