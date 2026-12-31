#include "Actor/Enemy/EnemyPawn.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPawnMode.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitKind.hpp"
#include "Field/Course.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

EnemyReaction* EnemyBase::setHammerShockGravity(f32 gravity)
{
    EnemyReaction* reaction = mReaction;
    reaction->setHammerShockGravity(gravity);
    return reaction;
}

// Asked by EnemyPawn, which then falls only where there is no ground around it.
bool isInIceDungeon()
{
    StageMgr* sStageMgr2 = sStageMgr;
    return sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_DungeonIce ? 1 : 0;
}

f32 EnemyPawn::getDamageRate(HitInfo* hit)
{
    return hit->mKind == cHitKind_Hammer ? 0.34f : 1.0f;
}

void EnemyPawn::enterReaction()
{

}

void EnemyPawn::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    s8 kind = damage->mKind;
    if ((u32)((u8)reaction - 0x15) > 7) {
        if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3 || reaction == cRT_Boyoyon || reaction == cRT_AttackBack || kind == 7 || kind == 0 || kind == 6) {
            playAnim(1, -1, 0);
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mAngleSpeed = 0;
        }
    } else {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mAngleSpeed = 0;
        playAnim(2, -1, 0);
    }
    PlayerMgr** p = &sPlayerMgr;
    if (kind == 5) {
        (*p)->startSwordRecoil(&mPosition, false, 0.6f);
        playSE(sead::SafeString("SE_PL_Sword_HIT_EN_BOUNCE"), NULL);
        return;
    }
    if (kind == 8) {
        if (mLife > 0) {
            (*p)->startHammerRecoil(&mPosition, 0.6f);
            playSE(sead::SafeString("SE_PL_Sword_HIT_EN_BOUNCE"), NULL);
        }
    } else if (kind == 0xB || kind == 0xC) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        p = NULL;
        mAngleSpeed = (s32)p;
    }
}

void EnemyPawn::calc()
{
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    stopFall(&mVelocity.y);
    move();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyPawn::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyPawn::executeWalk()
{
    sead::Vector3f toTarget2;
    sead::Vector3f target;
    sead::Vector3f toTarget;
    f32 z;
    f32 x;
    f32 x2;
    s32 targetAngle;
    EnemyPawnMode mode = mMode;
    if (mode != cEnemyPawnMode_Chase) {
        if (mode == cEnemyPawnMode_Return) {
            if (!isPlayerInRange(6.0f, 0.0f)) {
                f32 x15 = mStartPosition.x - mPosition.x;
                f32 x16 = mStartPosition.z - mPosition.z;
                if (x15 * x15 + x16 * x16 >= 32.0f) goto L59;
                goto L58;
            }
        } else {
            if (mode != cEnemyPawnMode_Stroll) goto L59;
            if (!isPlayerInRange(6.0f, 0.0f)) {
                if (isOnWall()) goto L58;
                f32 x21 = mTargetPosition.x - mPosition.x;
                f32 x22 = mTargetPosition.z - mPosition.z;
                if (x21 * x21 + x22 * x22 >= 0.2f) goto L59;
                goto L58;
            }
        }
        mMode = cEnemyPawnMode_Chase;
        goto L59;
    }
    x = mStartPosition.x - mPosition.x;
    x2 = mStartPosition.z - mPosition.z;
    if (x * x + x2 * x2 > 64.0f && !isPlayerInRange(8.0f, 0.0f)) mMode = cEnemyPawnMode_Return;
    if (isPlayerInRange(8.0f, 0.0f)) goto L59;
L58:;
    mMode = cEnemyPawnMode_ChooseTarget;
L59:;
    EnemyPawnMode newMode = mMode;
    f32 accel = 0.0035f;
    f32 speedMax = 0.025f;
    if (newMode == cEnemyPawnMode_Chase) {
        accel = 0.00455f;
        speedMax = 0.0325f;
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        target.x = playerPosition->x;
        target.y = playerPosition->y;
        target.z = playerPosition->z;
    } else {
        if (newMode == cEnemyPawnMode_Return) {
            f32 x25 = mStartPosition.x;
            target.x = x25;
            target.y = mStartPosition.y;
            z = mStartPosition.z;
            target.z = z;
            f32 x26 = x25 - mPosition.x;
            f32 x27 = z - mPosition.z;
            if (x26 * x26 + x27 * x27 >= 1.0f) goto LA7;
        } else {
            if (newMode != cEnemyPawnMode_Stroll) {
                if (newMode != cEnemyPawnMode_ChooseTarget) goto LA7;
                makeVector(&target, getRandom()->getU32((s32)(s32)0xFF49F49F), 6.4f);
                target.y = 0.0f;
                target.setAdd(target, mStartPosition);
                mTargetPosition = target;
                mMode = cEnemyPawnMode_Stroll;
                goto LA7;
            }
            f32 x28 = mTargetPosition.x;
            target.x = x28;
            target.y = mTargetPosition.y;
            f32 z2 = mTargetPosition.z;
            target.z = z2;
            f32 x29 = x28 - mPosition.x;
            f32 x30 = z2 - mPosition.z;
            if (x29 * x29 + x30 * x30 >= 1.0f) goto LA7;
        }
        accel = 0.0021000002f;
    }
LA7:;
    toTarget.setSub(target, mPosition);
    f32 z3 = toTarget.z;
    f32 x43 = toTarget.x;
    if (z3 == 0.0f && x43 == 0.0f) {
        targetAngle = 0;
    } else if (!(z3 >= 0.0f)) {
        if (!(x43 >= 0.0f)) {
            if (!(z3 <= x43)) {
                targetAngle = (s32)(s32)0xC0000000 - atanTable(z3 / x43);
            } else {
                targetAngle = atanTable(x43 / z3) + (s32)(s32)0x80000000;
            }
        } else if (!(-z3 >= x43)) {
            targetAngle = atanTable(-z3 / x43) + 0x40000000;
        } else {
            targetAngle = (s32)(s32)0x80000000 - atanTable(x43 / -z3);
        }
    } else if (!(x43 >= 0.0f)) {
        if (!(z3 >= -x43)) {
            targetAngle = atanTable(z3 / -x43) + (s32)(s32)0xC0000000;
        } else {
            targetAngle = -atanTable(-x43 / z3);
        }
    } else if (!(z3 >= x43)) {
        targetAngle = 0x40000000 - atanTable(z3 / x43);
    } else {
        targetAngle = atanTable(x43 / z3);
    }
    s32 angle = mAngle;
    s32 turnSpeed = toInt((f32)(targetAngle - angle) * 0.05f);
    mAngleSpeed = turnSpeed;
    makeVector(&toTarget2, angle + turnSpeed, accel);
    toTarget2.y = 0.0f;
    mVelocity.setMul(mVelocity, 0.9f);
    mVelocity.setAdd(mVelocity, toTarget2);
    f32* p = &mVelocity.y;
    applyGravity(p, true, getGravity());
    f32 x81 = mVelocity.x;
    f32 z4 = mVelocity.z;
    f32 speed = __builtin_sqrtf(x81 * x81 + z4 * z4);
    if (speed > 0.0f && speed > speedMax) {
        p = &mVelocity.x;
        ((sead::Vector3f*)p)->setMul(*(sead::Vector3f*)p, speedMax / speed);
    }
}

EnemyPawn::EnemyPawn(ActorParam* param)
    : EnemyBase(param, &sEnemyPawnParam)
{
    mStateMachine.mOwner = NULL;
    mMode = cEnemyPawnMode_Stroll;
    mKind = 0;
    createAnim(5);
    for (s32 i = 0; i < 5; i++) {
        addAnim(i, sEnemyPawnAnimNames[i]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyPawnMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    updateModel(NULL, 0);
    s32 pawnKind = (u8)(u16)param->mArgs[1];
    mKind = pawnKind;
    if (pawnKind == 0) {
        setMaterialAnimFrame(0.0f);
        updateMaterialAnim(0);
    } else if (pawnKind == 1) {
        setLife(mLife << 1);
        setMaterialAnimFrame(1.0f);
        updateMaterialAnim(0);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyPawn::enterWalk, &EnemyPawn::executeWalk, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyPawn::enterReaction, &EnemyPawn::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyPawn::enterDie, &EnemyPawn::executeDie, NULL);
    mStateMachine.change(cState_Walk);
    mEnemyFlags |= 0x8000;
    setDieKnockBack(3, -1, -1, -1.0f, -1.0f, -1, false, (u32)-1 >> 0x11);
    mStunAnim = 4;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setLaunchAnim(2, -1);
    setHammerShockGravity(0.023f);
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mFlags = bodyShape->mFlags & ~0x700 | 0x200;
    if (isInIceDungeon()) mFallChecksAround = true;
}

EnemyPawn::~EnemyPawn()
{

}

f32 EnemyPawn::getAttackRate(bool isFirst)
{
    return mKind == 1 ? 2.0f : 1.0f;
}
