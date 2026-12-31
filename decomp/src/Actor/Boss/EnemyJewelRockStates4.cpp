#include "Actor/Boss/EnemyJewelRockStates4.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyJewelRockState.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MojJewelRockCandle.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

void EnemyJewelRock::executeDie()
{
    bool v = isAnimEnd();
    if (v) changeAnim(8, -1, 0);
    chaseRate(&mCameraTarget, mTargetPosition, 0.5f, 0.08f, 0.3f);
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.mCameraMode = cBossCameraMode_Target;
    s32 isOver = mEvent.updateDie();
    u32 v9 = mEvent.mExplosionTimer.mTime;
    u32 v10 = mEvent.mExplosionTimer.mDuration;
    s32 enemyFlags = mEnemyFlags;
    s32 v11 = v9 < v10 ? enemyFlags | 1 : enemyFlags & ~1;
    mEnemyFlags = v11;
    mEnemyFlags = v9 < v10 ? v11 | 2 : v11 & ~2;
    mParts.showShadows(v9 < v10 ? 1 : 0);
    if (isOver != 0) mEnemyFlags |= 0x2000;
}

void EnemyJewelRock::executeRun()
{
    sead::Vector3f front;
    sead::Vector3f toTarget;
    sead::Vector3f difference;
    f32 x;
    s32 isFast;
    f32 maxSpeed;
    f32 acceleration;
    f32 newSpeed;
    applyGravity(&mVelocity.y, true, getGravity());
    bool isShaking = sCameraMgr->isShaking();
    if (!isShaking) sCameraMgr->shake(1);
    if (mJewelParts[0].mLife <= 0 && !isLit()) {
        isFast = 1;
    } else {
        isFast = 0;
    }
    s32 isLastRun = mRunCount > 4 ? 1 : 0;
    difference.setSub(mTargetPosition, mPosition);
    toTarget = difference;
    s32 targetAngle = angleOf(toTarget);
    mTargetAngle = targetAngle;
    chaseRate(&mAngle, targetAngle, sEnemyJewelRockRunMinStep, field<s32>(isFast != 0 ? (void*)&sEnemyJewelRockFastRunMaxStep : (void*)&sEnemyJewelRockRunMaxStep, 0x0), 0.2f);
    if (isFast != 0) {
        maxSpeed = 0.3f;
        acceleration = 0.02f;
    } else {
        acceleration = 0.01f;
        maxSpeed = 0.1f;
    }
    if (isLastRun != 0) {
        if (isFast == 0) {
            acceleration = 0.01f;
            maxSpeed = 0.080000006f;
        } else {
            maxSpeed = 0.24000001f;
            acceleration = 0.012f;
        }
    }
    f32 moveSpeed = mMoveSpeed;
    f32 x18 = maxSpeed;
    if (!(moveSpeed < x18)) {
        if (!(moveSpeed > x18)) goto L5D;
        newSpeed = moveSpeed - acceleration;
        if (!(newSpeed <= maxSpeed) && !(newSpeed > moveSpeed)) goto L5C;
    } else {
        newSpeed = moveSpeed + acceleration;
        if (!(maxSpeed <= newSpeed) && !(moveSpeed > newSpeed)) goto L5C;
    }
    mMoveSpeed = maxSpeed;
    goto L5D;
L5C:;
    mMoveSpeed = newSpeed;
L5D:;
    setVelocity(mAngle, mMoveSpeed);
    f32 reach = 1.0f;
    setAnimSpeed(reach);
    if (mCanWeaken && mJewelParts[0].mLife <= 0 && mHeadDamage >= 0x18 && isLit() && !mHasWeakened) {
        mStateMachine.change(0xE);
        return;
    }
    if (mJewelParts[0].mLife <= 0 && mHeadDamage >= 0x18 && !isLit()) reach = 2.0f;
    rotateOffset(&front, &sEnemyJewelRockRunOffset);
    front.setAdd(front, mPosition);
    f32 x37 = front.x - mTargetPosition.x;
    f32 x38 = front.z - mTargetPosition.z;
    if (x37 * x37 + x38 * x38 < reach * reach) {
        if (isLastRun == 0) {
            chooseRunTarget(false);
            return;
        }
        mStateMachine.change(0);
    }
}

void EnemyJewelRock::executeBark()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (!sCameraMgr->isShaking()) sCameraMgr->shake(2);
    if ((s32)mStateMachine.mTimer > 0x18) {
        putOutCandles(true);
        fadeOutCandles(1);
    }
    if (isAnimEnd()) mStateMachine.change(0);
}

void EnemyJewelRock::executeBite()
{
    f32 x;
    f32 speed;
    s32 framesLeft;
    f32* p;
    applyGravity(&mVelocity.y, true, getGravity());
    s32 frame = toInt(getAnimFrame());
    if (frame != 0x25) {
        if ((u32)(frame - 0x26) > 0xB) {
            if (frame == 0x41) {
                speed = -0.12f;
                goto L2F;
            }
            if ((u32)(frame - 0x42) > 0xC) {
                mMoveSpeed = 0.0f;
                goto L30;
            }
            framesLeft = 0x4E - frame;
            p = &mMoveSpeed;
            if (framesLeft > 1) goto L26;
        } else {
            framesLeft = 0x31 - frame;
            p = &mMoveSpeed;
            if (framesLeft > 1) goto L26;
        }
        framesLeft = 1;
    L26:;
        f32 p2 = *p;
        *p = p2 + (0.0f - p2) * (1.0f / (f32)framesLeft);
        goto L30;
    }
    speed = 0.12f;
L2F:;
    mMoveSpeed = speed;
L30:;
    setVelocity(mAngle, mMoveSpeed);
    CollisionShape* biteShape = mBiteShape;
    s32 joint = mModel->findJoint("mouse_2");
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[joint];
    f32 m = matrix34f->m[1][3];
    f32 m2 = matrix34f->m[2][3];
    biteShape->mPosition.x = matrix34f->m[0][3];
    biteShape->mPosition.y = m;
    biteShape->mPosition.z = m2;
    field<f32>(biteShape, 0x58) = 1.65f;
    biteShape->update();
    if (!isAnimFrame(45.0f)) {
        if (isAnimFrame(70.0f)) mBiteAttack->mIsEnabled = false;
    } else {
        sead::Vector3f* vector3f = &mBiteAttack->mAttr.mAttackDirection;
        makeVector(vector3f, mAngle, 1.0f);
        vector3f->y = 0.0f;
        mBiteAttack->mIsEnabled = true;
    }
    if (isAnimEnd()) mStateMachine.change(0);
}

void EnemyJewelRock::executeFall()
{
    f32 x;
    f32 y;
    mEvent.updateEntry();
    if (!isOnGround()) {
        y = mVelocity.y;
        f32 y2 = mPosition.y;
        if (!(y > 0.0f)) y = -y;
        if (!(y > y2)) return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition.y = 0.0f;
    mStateMachine.change(0x12);
}

void EnemyJewelRock::executeHide()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    if (mHasAppearStarted) {
        u32 time = mAppearTimer.mTime;
        if (mAppearTimer.mDuration > time) {
            mAppearTimer.mTime = (s32)time + 1;
        } else {
            if (mShakeCount >= 3) goto L25;
            sCameraMgr->shake(1);
            mAppearTimer.mDuration = 0x3C;
            mAppearTimer.mRate = 0.016666668f;
            mAppearTimer.mTime = 0;
            mShakeCount++;
        }
    }
    if (mShakeCount < 3) goto L31;
L25:;
    if (isAnyCandleLit()) {
        mStateMachine.change(16);
        return;
    }
L31:;
    s32 litCandleNum = mLitCandleNum;
    if (litCandleNum < 2) {
        if (litCandleNum >= 1) {
            u32 time2 = mAppearTimer.mTime;
            if (time2 < mAppearTimer.mDuration) {
                mAppearTimer.mTime = (s32)time2 + 1;
            } else if (mShakeCount < 3) {
                sCameraMgr->shake(1);
                mAppearTimer.mDuration = 0x5A;
                mAppearTimer.mRate = 0.011111111f;
                mAppearTimer.mTime = 0;
                mShakeCount++;
            }
        }
    } else {
        if (!mHasAppearStarted) {
            sSoundMgr->prepareBossBgm(0x3C);
            sead::Vector3f* at = sCameraMgr->getAt();
            f32 x17 = at->x;
            f32 y = at->y;
            mCameraTarget.z = at->z;
            mCameraTarget.x = x17;
            mCameraTarget.y = y;
            mEvent.mCameraMode = cBossCameraMode_Target;
            mEvent.mCameraTarget = &mCameraTarget;
            mEvent.startEntry(-1, -1);
            mEvent.setActorsActive(cActorId_MojJewelRockCandle);
            mTargetPosition.setAdd(mPosition, sEnemyJewelRockAppearCameraOffset);
            mAppearTimer.mDuration = 0x3C;
            mAppearTimer.mRate = 0.016666668f;
            mAppearTimer.mTime = 0;
            mShakeCount = 0;
            mHasAppearStarted = true;
            vector2.x = 1.0f;
            vector2.y = 0.5f;
            vector2.z = 1.0f;
            vector.x = 0.0f;
            vector.y = 0.2f;
            vector.z = 0.0f;
            MassPot::setShadows(cActorId_MassPotSkull, &vector2, &vector);
            return;
        }
        s32 isCameraThere = chaseRate(&mCameraTarget, mTargetPosition, 0.5f, 0.05f, 0.2f);
        mEvent.mCameraTarget = &mCameraTarget;
        mEvent.mCameraMode = cBossCameraMode_Target;
        mEvent.updateEntry();
        if (isCameraThere != 0) igniteCandles();
    }
}

void EnemyJewelRock::executeLand()
{
    if (isAnimEnd() && mEvent.updateEntry()) mStateMachine.change(0);
}

void EnemyJewelRock::executeTail()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (bits(getAnimFrame()) + (s32)(s32)0xC0000000 == 0x1100000) shootBullets();
    if (isAnimEnd()) mStateMachine.change(0);
}

void EnemyJewelRock::executeTurn()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (mCanWeaken && mJewelParts[0].mLife <= 0 && mHeadDamage >= 0x18 && isLit() && !mHasWeakened) {
        mStateMachine.change(0xE);
        return;
    }
    if (chaseRate(&mAngle, mTargetAngle, sEnemyJewelRockTurnMinStep, sEnemyJewelRockTurnMaxStep, 0.2f)) mStateMachine.change(mNextState);
}

void EnemyJewelRock::executeWait()
{
    s32 b40[10];
    sead::Vector3f* playerPosition;
    bool v = isAnimEnd();
    if (v) changeAnim(0, -1, 0);
    applyGravity(&mVelocity.y, true, getGravity());
    s32 life = mJewelParts[0].mLife;
    u32 timer = mStateMachine.mTimer;
    s32 waitFrames = life <= 0 ? 0x1E : 0x3C;
    if (waitFrames < (s32)timer) {
        if (life > 0) {
            bool v6 = checkChance(0x32);
            if (v6) {
                playerPosition = Actor::getPlayerPosition();
                s32 sEnemyJewelRockTailMaxAngle2 = sEnemyJewelRockTailMaxAngle;
                ((sead::Vector3f*)((s32)b40 + 0x1C))->setSub(*playerPosition, mPosition);
                copy<3>((void*)((s32)b40 + 16), (void*)((s32)b40 + 0x1C));
                s32 v8 = angleOf(*(sead::Vector3f*)((s32)b40 + 16));
                field<s32>(b40, 0x4) = mAngle - v8;
                s32 v10 = absAngle((s32*)((s32)b40 + 4));
                if ((u32)v10 < (u32)sEnemyJewelRockTailMaxAngle2) goto L9D;
                goto L98;
            }
        } else if ((u8)mStateMachine.mPrevState != 0xD && isLit()) {
            f32 lifeRate3 = getLifeRate();
            if (lifeRate3 <= 0.5f && !mHasBarkedAtHalfLife) {
                mHasBarkedAtHalfLife = true;
            } else {
                if (mCanWeaken && mJewelParts[0].mLife <= 0 && mHeadDamage >= 0x18 && !mHasWeakened) {
                    mStateMachine.change(0xE);
                    return;
                }
                if (mJewelParts[0].mLife > 0 || mHeadDamage < 0x18 || mLitTimer.mDuration > mLitTimer.mTime || !checkChance(0x32)) {
                    bool v13 = checkChance(0x1E);
                    if (!v13) goto LA3;
                    playerPosition = Actor::getPlayerPosition();
                    s32 sEnemyJewelRockBareTailMaxAngle2 = sEnemyJewelRockBareTailMaxAngle;
                    ((sead::Vector3f*)((s32)b40 + 0x14))->setSub(*playerPosition, mPosition);
                    copy<3>(b40, (void*)((s32)b40 + 0x14));
                    s32 v19 = angleOf(*(sead::Vector3f*)b40);
                    field<s32>(b40, 0x20) = mAngle - v19;
                    s32 v21 = absAngle((s32*)((s32)b40 + 32));
                    if ((u32)v21 < (u32)sEnemyJewelRockBareTailMaxAngle2) goto L9D;
                    goto L98;
                }
            }
            startMove(Actor::getPlayerPosition(), cEnemyJewelRockState_PreBark);
            return;
        }
    LA3:;
        chooseRunTarget(true);
        startMove(&mTargetPosition, cEnemyJewelRockState_Run);
        return;
    L9D:;
        startMove(playerPosition, cEnemyJewelRockState_TailSt);
        return;
    L98:;
        mStateMachine.change(3);
    }
}
