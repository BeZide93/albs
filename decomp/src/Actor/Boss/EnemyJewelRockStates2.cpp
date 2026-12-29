#include "Actor/Boss/EnemyJewelRockStates2.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyJewelRockMask.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/ObjJewelRockBullet.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Object/MojJewelRockCandle.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

void EnemyJewelRock::exitRun(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    setAnimSpeed(1.0f);
}

void EnemyJewelRock::enterDie()
{
    f32 x;
    changeAnim(7, -1, 0);
    setMaterialAnimSpeed(1.0f);
    mJointCallback.mChestYaw = 0;
    mJointCallback.mTailYaw = 0;
    mEnemyFlags &= ~0x84;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~8;
    mParts.enableBodies(0);
    mEvent.startDie();
    mEvent.setActorsActive(cActorId_MojJewelRockCandle);
    mEvent.setActorsActive(cActorId_ObjJewelRockBullet);
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x14 = at->x;
    f32 y = at->y;
    mCameraTarget.z = at->z;
    mCameraTarget.x = x14;
    mCameraTarget.y = y;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    rotateOffset(&mTargetPosition, &sEnemyJewelRockDieCameraOffset);
    mTargetPosition.setAdd(mTargetPosition, mPosition);
    fadeOutCandles(2);
}

void EnemyJewelRock::enterRun()
{
    s32 v2;
    mMoveSpeed = 0.0f;
    if (isLit()) {
        v2 = 3;
    } else {
        v2 = 4;
    }
    playAnim(v2, -1, 0);
}

void EnemyJewelRock::executePreBark()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (isAnimEnd()) mStateMachine.change(7);
}

void EnemyJewelRock::executeShiftEd()
{
    applyGravity(&mVelocity.y, true, getGravity());
    bool hasDarkEffects = mHasDarkEffects;
    if (isAnimEnd()) {
        u32 time = mShiftEndTimer.mTime;
        if (mShiftEndTimer.mDuration > time) {
            mShiftEndTimer.mTime = (s32)time + 1;
        } else {
            mHasDarkEffects = true;
            if (!hasDarkEffects) updateDarkEffects();
            u32 time2 = mShiftTimer.mTime;
            if (mShiftTimer.mDuration > time2) {
                mShiftTimer.mTime = (s32)time2 + 1;
            } else {
                mEvent.end();
                if (mEvent.update()) mStateMachine.change(0);
            }
        }
    }
}

void EnemyJewelRock::executeShiftSt()
{
    applyGravity(&mVelocity.y, true, getGravity());
    s32 isCameraThere = chaseRate(&mCameraTarget, mTargetPosition, 0.5f, 0.08f, 0.3f);
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.update();
    if (isCameraThere != 0) {
        changeAnim(0x12, -1, 0);
        if (isAnimEnd()) mStateMachine.change(0xC);
    }
}

EnemyJewelRockPart::EnemyJewelRockPart()
{

}

// One bullet ahead and more to both sides: three with the mask, five without.
void EnemyJewelRock::shootBullets()
{
    s32 sideAngle2;
    sead::Vector3f position;
    s32 angle;
    s32 sideAngle;
    s32 id;
    f32 x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    position.x = mPosition.x;
    position.y = y;
    position.z = z;
    position.y = y + 4.0f;
    angle = mAngle;
    id = mId;
    spawnJewelRockBullet(&position, &angle, &id);
    s32 v3 = (mJewelParts[0].mLife <= 0 ? 5 : 3) - 1;
    s32 i = 0;
    s32 pairNum = (s32)(v3 + ((u32)v3 >> 0x1F)) >> 1;
    f32 x5 = (f32)sEnemyJewelRockBulletSpread * (1.0f / (f32)pairNum * 0.5f);
    s32 step = toInt(x5);
    if ((f32)step != x5 && !(0.0f <= x5)) step--;
    if (pairNum > 0) {
        do {
            s32 offset = step * (i + 1);
            sideAngle = angle + offset;
            spawnJewelRockBullet(&position, &sideAngle, &id);
            sideAngle2 = angle - offset;
            spawnJewelRockBullet(&position, &sideAngle2, &id);
            i++;
        } while (pairNum > i);
    }
}

void EnemyJewelRock::exitBark(s32 next)
{
    mEnemyFlags |= 128;
}

void EnemyJewelRock::exitBite(s32 next)
{
    mBiteAttack->mIsEnabled = false;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

void EnemyJewelRock::exitFall(s32 next)
{
    sCameraMgr->shake(7);
}

void EnemyJewelRock::exitHide(s32 next)
{

}

void EnemyJewelRock::exitLand(s32 next)
{
    sSoundMgr->restartLocationBgm();
    mEvent.clearActorsActive(cActorId_MojJewelRockCandle);
    BossEvent::startFight();
    mEvent.mCameraMode = cBossCameraMode_Fixed;
    mEnemyFlags |= 128;
}

void EnemyJewelRock::enterBark()
{
    sead::Vector3f vector;
    playAnim(6, -1, 0);
    sCameraMgr->shake(2);
    mEnemyFlags &= ~128;
    getPartPosition(&vector, 0);
}

void EnemyJewelRock::enterBite()
{
    mHitCount = 0;
    mMoveSpeed = 0.0f;
    playAnim(0xF, -1, 0);
}

void EnemyJewelRock::enterFall()
{
    mPosition.setAdd(mPosition, sEnemyJewelRockFallOffset);
    mVelocity.y = -1.2f;
    playAnim(9, -1, 0);
}

void EnemyJewelRock::enterHide()
{
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mMasks[0]->mModel->setVisible(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
    playAnim(0, -1, 0);
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~128;
}

void EnemyJewelRock::enterLand()
{
    playAnim(0xA, 1, 0);
    mEvent.endEntry();
}

void EnemyJewelRock::enterTail()
{
    playAnim(0xD, -1, 0);
}

void EnemyJewelRock::enterTurn()
{
    sead::Vector3f toTarget;
    sead::Vector3f difference;
    difference.setSub(mTargetPosition, mPosition);
    toTarget = difference;
    s32 targetAngle = angleOf(toTarget);
    mTargetAngle = targetAngle;
    playAnim(targetAngle - mAngle > 0 ? 1 : 2, -1, 0);
}

void EnemyJewelRock::enterWait()
{
    s8 prevState = mStateMachine.mPrevState;
    if (prevState == 0x12) {
        mStateMachine.mTimer = 0x1E;
    } else if (prevState == 5) {
        return;
    }
    changeAnim(0, -1, 0);
}

void EnemyJewelRock::executeInterval()
{
    if ((s32)mStateMachine.mTimer > 0x3C) mStateMachine.change(0x11);
}

void EnemyJewelRock::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != 0) return;
    mStateMachine.change(0);
}

// Runs along the square of a rail, now and then past a corner in the light; in the dark it goes on running.
void EnemyJewelRock::chooseRunTarget(bool isStart)
{
    f32 cornerDistance;
    f32 edgeDistance;
    s32 runsForward;
    s32 v15;
    f32 x9;
    f32 y;
    f32 z;
    f32 x;
    sead::Vector3f* vector3f = &mCorners[0];
    if (!isStart) {
        if (mRunCount < 4) {
            s32 cornerIndex = mCornerIndex;
            s32 corner = mRunsForward ? cornerIndex + 1 & 3 : (cornerIndex == 0 ? 3 : cornerIndex - 1);
            mCornerIndex = corner;
            mTargetPosition = vector3f[safeIndex(corner, 4)];
            bool v2 = isLit();
            if (!v2) goto LE2;
            if (mHasSkippedCorner) {
                mHasSkippedCorner = false;
                goto LE2;
            }
            bool v4 = checkChance(0x32);
            if (!v4) goto LE2;
            s32 cornerIndex2 = mCornerIndex;
            s32 nextCorner = mRunsForward ? cornerIndex2 + 1 & 3 : (cornerIndex2 == 0 ? 3 : cornerIndex2 - 1);
            mCornerIndex = nextCorner;
            if ((u32)nextCorner < 4) vector3f = &vector3f[nextCorner];
            mTargetPosition = *vector3f;
            mRunCount++;
            mHasSkippedCorner = true;
            goto LE2;
        }
        bool v7 = isLit();
        if (!v7) {
            if (mJewelParts[0].mLife <= 0 && mHeadDamage >= 0x18) mTurnsBack = checkChance(0x32);
            if (!mTurnsBack) {
                s32 cornerIndex3 = mCornerIndex;
                mCornerIndex = mRunsForward ? cornerIndex3 + 1 & 3 : (cornerIndex3 == 0 ? 3 : cornerIndex3 - 1);
                s32 cornerIndex4 = mCornerIndex;
                if ((u32)cornerIndex4 < 4) vector3f = &vector3f[cornerIndex4];
                mTargetPosition = *vector3f;
                mRunCount = 0;
                goto LE2;
            }
        }
        x9 = mRunStartPosition.x;
        y = mRunStartPosition.y;
        z = mRunStartPosition.z;
    } else {
        mRunCount = 0;
        if (mTurnsBack && !isLit()) {
            runsForward = !mRunsForward ? 1 : 0;
        } else {
            runsForward = checkChance(0x32);
        }
        mRunsForward = runsForward;
        cornerDistance = 0.0f;
        edgeDistance = 0.0f;
        f32 x10 = 3.40282347e38f;
        f32 x11 = mPosition.x;
        f32 z2 = mPosition.z;
        f32 x12 = x10;
        s32 nearestCorner = 4;
        for (s32 i = 0; i < 4; i++) {
            sead::Vector3f* vector3f2 = &vector3f[safeIndex(i, 4)];
            f32 x13 = x11 - vector3f2->x;
            f32 x14 = z2 - vector3f2->z;
            f32 distance = x13 * x13 + x14 * x14;
            if (distance < x12) {
                x12 = distance;
                nearestCorner = i;
            }
        }
        if (&cornerDistance) cornerDistance = x12;
        f32 x16 = mPosition.x;
        f32 z3 = mPosition.z;
        s32 nearestEdge = 4;
        for (s32 j = 0; j < 4; j++) {
            s32 v14 = (s32)((u8*)vector3f + 0x30);
            if ((u32)j < 4) v14 = v14 + j * 0xC;
            f32 x17 = x16 - field<f32>(v14, 0x0);
            f32 x18 = z3 - field<f32>(v14, 0x8);
            f32 distance2 = x17 * x17 + x18 * x18;
            if (distance2 < x10) {
                x10 = distance2;
                nearestEdge = j;
            }
        }
        if (&edgeDistance) edgeDistance = x10;
        if (!(cornerDistance < edgeDistance)) {
            sead::Vector3f* vector3f3 = &vector3f[safeIndex(nearestEdge, 4) + 4];
            f32 x20 = vector3f3->x;
            f32 y2 = vector3f3->y;
            mRunStartPosition.z = vector3f3->z;
            mRunStartPosition.x = x20;
            mRunStartPosition.y = y2;
            if (mRunsForward) nearestEdge = nearestEdge + 1 & 3;
            v15 = nearestEdge;
            mCornerIndex = nearestEdge;
        } else {
            sead::Vector3f* vector3f4 = &vector3f[safeIndex(nearestCorner, 4)];
            f32 x21 = vector3f4->x;
            f32 y3 = vector3f4->y;
            mRunStartPosition.z = vector3f4->z;
            mRunStartPosition.x = x21;
            mRunStartPosition.y = y3;
            bool v16 = mRunsForward;
            v15 = v16 ? nearestCorner + 1 & 3 : (nearestCorner == 0 ? 3 : nearestCorner - 1);
            mCornerIndex = v15;
        }
        if ((u32)v15 < 4) vector3f = &vector3f[v15];
        x9 = vector3f->x;
        y = vector3f->y;
        z = vector3f->z;
    }
    mTargetPosition.x = x9;
    mTargetPosition.y = y;
    mTargetPosition.z = z;
LE2:;
    s32 runCount = mRunCount + 1;
    mRunCount = runCount;
    if (runCount > 5) mRunCount = 5;
}
