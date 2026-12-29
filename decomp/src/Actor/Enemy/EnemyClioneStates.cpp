#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyClione.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyClione::executeChase()
{
    f32 x;
    f32 y;
    s32 isTimeUp;
    turnTo(Actor::getPlayerPosition(), 0x38E38E3, 0.1f);
    s32 strokePhase = mStrokePhase;
    s32 isStrokeEnd = strokePhase + 0x1111112 < strokePhase ? 1 : 0;
    mStrokePhase = strokePhase + 0x1111112;
    s32 moveAngle = chooseMoveAngle(isStrokeEnd);
    s32 strokePhase2 = mStrokePhase;
    f32* strokeTable = &sSinCosTable[((u32)strokePhase2 >> 0x18) * 4];
    f32 speed = (*strokeTable + strokeTable[1] * ((f32)(u32)(strokePhase2 & 0xFFFFFF) * 5.9604645e-8f)) * mStrokeSpeed;
    f32* angleTable = &sSinCosTable[((u32)moveAngle >> 0x18) * 4];
    f32 cosBase = angleTable[2];
    f32 cosStep = angleTable[3];
    mVelocity.x = (*angleTable + angleTable[1] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    mVelocity.y = 0.0f;
    mVelocity.z = (cosBase + cosStep * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    y = mPosition.y;
    f32 targetY = mStartPosition.y + 4.0f;
    f32 oldY = y;
    f32 step = (targetY - y) * 0.1f;
    if (!(step > 0.0f)) step = -step;
    if (step < 0.005f) {
        step = 0.005f;
    } else if (step > 0.02f) {
        step = 0.02f;
    }
    f32 currentY = y;
    if (!(currentY < targetY)) {
        if (!(currentY > targetY)) goto L65;
        y = currentY - step;
        if (!(y <= targetY) && !(y > currentY)) goto L65;
    } else {
        y = currentY + step;
        if (!(targetY <= y) && !(currentY > y)) goto L65;
    }
    y = targetY;
L65:;
    mVelocity.y = y - oldY;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 toPlayerX = playerPosition->x - mPosition.x;
    f32 toPlayerY = playerPosition->y - mPosition.y;
    f32 toPlayerZ = playerPosition->z - mPosition.z;
    if (toPlayerX * toPlayerX + toPlayerY * toPlayerY + toPlayerZ * toPlayerZ <= 100.0f) {
        u32 time = mChaseTimer.mTime;
        u32 duration = mChaseTimer.mDuration;
        u32 v6 = duration;
        if (time < v6) {
            duration = (s32)time + 1;
            isTimeUp = 0;
        } else {
            isTimeUp = 1;
        }
        s32 startsBomb = isTimeUp & isStrokeEnd;
        if ((time >= v6) == 0) mChaseTimer.mTime = duration;
        if (startsBomb != 0) mStateMachine.change(cState_BombSt);
    } else {
        mStateMachine.change(cState_GoHome);
    }
}

// Aims at a point some way along an ellipse around the player, so that it keeps circling.
s32 EnemyClione::chooseMoveAngle(bool isNewStroke)
{
    sead::Vector3f center;
    sead::Vector3f fromCenter;
    sead::Vector3f target;
    f32 distance;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 playerX = playerPosition->x;
    f32 playerZ = playerPosition->z;
    center.y = playerPosition->y;
    center.x = playerX;
    center.z = playerZ;
    center.y = mStartPosition.y;
    fromCenter.setSub(mPosition, center);
    fromCenter.z *= 1.6f;
    s32 angle = angleOf(fromCenter);
    f32 fromCenterX = fromCenter.x;
    f32 fromCenterZ = fromCenter.z;
    s32 circleAngle = angle;
    if (isNewStroke) {
        mStrokePhase = 0;
        f32 strokeSpeed = 0.05f;
        f32 random = getRandom()->getF32() * 1.0f;
        if (!(random <= 0.0f)) strokeSpeed = random >= 1.0f ? 0.075f : strokeSpeed + 0.025000002f * random;
        mStrokeSpeed = strokeSpeed;
        if ((circleAngle & 0x20000000) == 0) {
            mIsCirclingBackward = true;
        } else {
            mIsCirclingBackward = false;
        }
    }
    if (__builtin_sqrtf(fromCenterX * fromCenterX + fromCenterZ * fromCenterZ) < 4.75f) {
        distance = 4.95f;
    } else {
        f32 random2 = getRandom()->getF32();
        s32 distancePhase = mDistancePhase + toInt(random2 * 1.0f * 47721856.0f);
        mDistancePhase = distancePhase;
        f32* table = &sSinCosTable[((u32)distancePhase >> 0x18) * 4];
        distance = 4.75f;
        f32 distanceRate = (*table + table[1] * ((f32)(u32)(distancePhase & 0xFFFFFF) * 5.9604645e-8f) + 1.0f) * 0.5f;
        if (!(distanceRate <= 0.0f)) distance = distanceRate >= 1.0f ? 6.75f : distance + 2.0f * distanceRate;
    }
    bool isCirclingBackward = mIsCirclingBackward;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = distance;
    rotateY(&target, isCirclingBackward ? circleAngle + (s32)(s32)0xFE93E93F : circleAngle + 0x16C16C1);
    target.z *= 0.625f;
    fromCenter.z *= 0.625f;
    target.setSub(target, fromCenter);
    return angleOf(target);
}

void EnemyClione::executeAppear()
{
    ActorModel* model = mModel;
    if (model) {
        f32 alpha = 1.0f;
        u32 time = mAppearTimer.mTime;
        u32 duration = mAppearTimer.mDuration;
        if (duration > time) {
            u32 v = duration;
            s32 v2 = 0;
            if ((s32)v != v2) {
                v = (s32)time + 1;
                v2 = 0;
            }
            if ((s32)v == v2) {
                alpha = 0.0f;
            } else {
                v = duration;
                v2 = (s32)time + 1;
            }
            mAppearTimer.mTime = (s32)time + 1;
            if (v > (u32)v2) alpha = (f32)(u32)((s32)time + 1) * mAppearTimer.mRate;
        }
        model->mAlpha = alpha;
    }
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyClione::executeBombEd()
{
    if (isAnimEnd()) mStateMachine.change(cState_Chase);
}

void EnemyClione::executeBombSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_BombEd);
}

void EnemyClione::executeGoHome()
{
    sead::Vector3f target;
    f32 newY;
    f32 startY = mStartPosition.y;
    f32 startZ = mStartPosition.z;
    target.x = mStartPosition.x;
    target.y = startY;
    target.z = startZ;
    f32 currentY = mPosition.y;
    f32 targetY = startY + 4.0f;
    f32 step = (targetY - currentY) * 0.1f;
    if (!(step > 0.0f)) step = -step;
    f32 clampedStep = step;
    f32 x4 = step;
    if (x4 < 0.3f) {
        clampedStep = 0.3f;
    } else if (x4 > 0.3f) {
        clampedStep = 0.3f;
    }
    if (!(currentY < targetY)) {
        if (!(currentY > targetY)) goto L31;
        newY = currentY - clampedStep;
        if (!(newY <= targetY) && !(newY > currentY)) goto L30;
    } else {
        newY = currentY + clampedStep;
        if (!(targetY <= newY) && !(currentY > newY)) goto L30;
    }
    mPosition.y = targetY;
    goto L31;
L30:;
    mPosition.y = newY;
L31:;
    target.y = mPosition.y;
    walkTo(&target, 0x38E38E3, 0.05f, 0.1f);
    f32 toHomeX = target.x - mPosition.x;
    f32 toHomeZ = target.z - mPosition.z;
    if (toHomeX * toHomeX + toHomeZ * toHomeZ >= 0.010000001f) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 toPlayerX = playerPosition->x - mPosition.x;
        f32 toPlayerY = playerPosition->y - mPosition.y;
        f32 toPlayerZ = playerPosition->z - mPosition.z;
        if (toPlayerX * toPlayerX + toPlayerY * toPlayerY + toPlayerZ * toPlayerZ <= 42.25f) {
            if ((u8)mStateMachine.mState == cState_Wait) {
                mStateMachine.change(cState_BombSt);
                return;
            }
            mStateMachine.change(cState_Chase);
        }
    } else {
        mStateMachine.change(cState_Wait);
    }
}

void EnemyClione::enterDie()
{
    die(-1);
}

void EnemyClione::enterHide()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, 0, 0);
    setAnimSpeed(0.0f);
    mEnemyFlags &= ~3;
}

void EnemyClione::enterWait()
{
    changeAnim(1, -1, 0);
}

void EnemyClione::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Hide) return;
    mStateMachine.change(mLife <= 0 ? 8 : 2);
}

void EnemyClione::enterChase()
{
    changeAnim(1, -1, 0);
    chooseMoveAngle(true);
    f32 random = getRandom()->getF32() * 1.0f;
    f32 duration = 30.0f;
    if (!(random <= 0.0f)) duration = random >= 1.0f ? 60.0f : duration + duration * random;
    s32 durationFrames = toUInt(duration);
    mChaseTimer.mDuration = durationFrames;
    if (durationFrames == 0) {
        mChaseTimer.mRate = 0.0f;
    } else {
        mChaseTimer.mRate = 1.0f / (f32)(u32)durationFrames;
    }
    mChaseTimer.mTime = 0;
}

void EnemyClione::exitAppear(s32 next)
{
    mVelocity.y = 0.0f;
}

void EnemyClione::enterAppear()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, 0, 0);
    setAnimSpeed(1.0f);
    mAppearTimer.mDuration = 0x1E;
    mAppearTimer.mRate = 0.033333335f;
    mAppearTimer.mTime = 0;
    mEnemyFlags |= 3;
}

void EnemyClione::enterBombEd()
{
    f32 x;
    playAnim(3, 0, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    f32 random = getRandom()->getF32();
    spawnBomb(&mJointCallback.mHeadPosition, mAngle, 3, mId, random * 2.0f + 2.0f);
    f32 speed2 = getRandom()->getF32() * 2.0f + 2.0f;
    u32 angle2 = getRandom()->getU32();
    spawnBomb(&mJointCallback.mHeadPosition, angle2, 3, mId, speed2);
    f32 speed3 = getRandom()->getF32() * 2.0f + 2.0f;
    u32 angle3 = getRandom()->getU32();
    spawnBomb(&mJointCallback.mHeadPosition, angle3, 3, mId, speed3);
}

void EnemyClione::enterBombSt()
{
    f32 x;
    playAnim(2, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyClione::enterGoHome()
{
    f32 x;
    changeAnim(1, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyClione::enterReaction()
{

}
