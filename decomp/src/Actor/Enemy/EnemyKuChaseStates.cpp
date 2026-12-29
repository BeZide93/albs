#include "Actor/Enemy/EnemyKuChaseStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKuChase.hpp"
#include "Actor/TagRupeeAppear.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyKuChase::executeChase()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f target2;
    sead::Vector3f vector;
    sead::Vector3f target;
    sead::Vector3f move;
    sead::Vector3f toTarget;
    f32 y;
    f32 x;
    f32 x24;
    f32 x25;
    f32 x26;
    F3 q1;
    f32 landShadowScale = mLandShadowScale;
    mLandShadowScale = landShadowScale + (1.0f - landShadowScale) * 0.1f;
    if (!isInWater()) {
        mWaterFrames = 0;
    } else {
        s32 waterFrames = mWaterFrames + 1;
        mWaterFrames = waterFrames;
        if (waterFrames > 4 && isWaterAhead()) mStateMachine.change(cState_ToWaterSt);
    }
    if (mChaseTimer.mTime < mChaseTimer.mDuration) {
        vector.setAdd(*Actor::getPlayerPosition(), mTargetOffset);
        target = vector;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x13 = mPosition.x;
        f32 z = mPosition.z;
        f32 deltaX = x13 - playerPosition->x;
        f32 deltaZ = z - playerPosition->z;
        if (deltaX * deltaX + deltaZ * deltaZ >= 1.0f) {
            f32 targetDeltaX = x13 - target.x;
            f32 targetDeltaZ = z - target.z;
            if (targetDeltaX * targetDeltaX + targetDeltaZ * targetDeltaZ >= 1.0f) {
                f32 startDeltaX = x13 - mStartPosition.x;
                f32 startDeltaZ = z - mStartPosition.z;
                if (startDeltaX * startDeltaX + startDeltaZ * startDeltaZ > 169.0f) goto L57;
                if (mTargetTimer.mTime < mTargetTimer.mDuration) goto L69;
                mTargetTimer.mDuration = 0xF;
                mTargetTimer.mRate = 0.06666667f;
                mTargetTimer.mTime = 0;
            }
            q1 = chooseTargetOffset();
            x24 = q1.v[0];
            x25 = q1.v[1];
            x26 = q1.v[2];
            mTargetOffset.x = x24;
            mTargetOffset.y = x25;
            mTargetOffset.z = x26;
        L69:;
            u32 time = mChaseTimer.mTime;
            if (time < mChaseTimer.mDuration) mChaseTimer.mTime = (s32)time + 1;
            u32 time2 = mTargetTimer.mTime;
            if (time2 < mTargetTimer.mDuration) mTargetTimer.mTime = (s32)time2 + 1;
            vector2.setAdd(*Actor::getPlayerPosition(), mTargetOffset);
            y = vector2.y;
            f32 z2 = vector2.z;
            target2.x = vector2.x;
            target2.y = y;
            target2.z = z2;
            vector3.setSub(target2, mPosition);
            f32 y2 = vector3.y;
            f32 z3 = vector3.z;
            toTarget.x = vector3.x;
            toTarget.y = y2;
            toTarget.z = z3;
            approach(&mAngle, angleOf(toTarget), 0.1f);
            f32 newSpeed = mSpeed * 1.0015f;
            mSpeed = newSpeed;
            if (newSpeed > 0.044f) newSpeed = 0.044f;
            mSpeed = newSpeed;
            makeVector(&mVelocity, mAngle, newSpeed);
            move = mVelocity;
            if (isInWater()) move.setMul(move, 0.4f);
            mPosition.setAdd(mPosition, move);
            lookAtPlayer();
            return;
        }
    }
L57:;
    mStateMachine.change(cState_Return);
}

void EnemyKuChase::executeReturn()
{
    sead::Vector3f move2;
    sead::Vector3f toStart;
    sead::Vector3f move;
    f32 x;
    bool isWet = isInWater();
    if (!isWet) {
        mWaterFrames = isWet;
    } else {
        s32 waterFrames = mWaterFrames + 1;
        mWaterFrames = waterFrames;
        if (waterFrames > 4 && isWaterAhead()) mStateMachine.change(cState_ToWaterSt);
    }
    move.setSub(mStartPosition, mPosition);
    toStart = move;
    approach(&mAngle, angleOf(toStart), 0.1f);
    makeVector(&mVelocity, mAngle, mSpeed);
    move2 = mVelocity;
    if (isInWater()) move2.setMul(move2, 0.4f);
    mPosition.setAdd(mPosition, move2);
    if ((s32)mStateMachine.mTimer > 0x14) {
        f32 deltaX = mPosition.x - mStartPosition.x;
        f32 deltaZ = mPosition.z - mStartPosition.z;
        if (deltaX * deltaX + deltaZ * deltaZ < 9.0f && isInWater() && getAnim() != 2) mStateMachine.change(cState_ToWaterSt);
    }
    lookAtPlayer();
}

void EnemyKuChase::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    ActorBase*** args = (ActorBase***)(u16)mArgs[1];
    if ((u32)(s32)args == (u32)1) {
        ActorMgr* sActorMgr2 = sActorMgr;
        args = &sActorMgr2->mTable.mEnd;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** args2 = *args;
        while (actors != args2) {
            ActorBase* actors2 = *actors;
            args = (ActorBase***)data_00726620;
            actors2 = sead::DynamicCast<TagRupeeAppear>(actors2);
            if (actors2) {
                field<s32>(actors2, 0x320) = bits(mPosition.x);
                field<s32>(actors2, 0x324) = bits(mPosition.y);
                args = (ActorBase***)bits(mPosition.z);
                field<s32>(actors2, 0x328) = (s32)args;
            }
            actors = &actors[1];
        }
    }
}

void EnemyKuChase::enterWait()
{
    f32 x;
    mTargetHeadAngle = 0;
    mEnemyFlags &= ~0x84;
    s32 frames = (s32)getRandom()->getU32(0x1E) + 0x3C;
    mWaitTimer.mDuration = frames;
    if (frames == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mWaitTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mVelocity.y = getGroundVelocityY();
    changeAnim(3, 0, 0);
    setAnimFrame(getAnimFrameMax());
    setAnimSpeed(0.0f);
    mLandShadowScale = 0.01f;
}

void EnemyKuChase::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Wait) return;
    mStateMachine.change(mLife <= 0 ? 8 : 5);
}

void EnemyKuChase::lookAtPlayer()
{
    s32 difference;
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 headAngle;
    vector.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = vector;
    s32 playerAngle = angleOf(toPlayer);
    difference = playerAngle - mAngle;
    if ((u32)absAngle(&difference) >= 0x3C71C6E0) {
        headAngle = 0;
    } else {
        s32 difference3 = difference;
        if (difference3 < -0x3C71C6E0) {
            difference = -0x3C71C6E0;
        } else if (0x3C71C6E0 < difference3) {
            difference = 0x3C71C6E0;
        }
        headAngle = difference;
    }
    mTargetHeadAngle = headAngle;
}

void EnemyKuChase::enterChase()
{
    s32 v;
    F3 q1;
    mSpeed = 0.04f;
    mChaseTimer.mDuration = 0xC8;
    mChaseTimer.mRate = 0.005f;
    mChaseTimer.mTime = 0;
    mTargetTimer.mDuration = 0xF;
    mTargetTimer.mRate = 0.06666667f;
    mTargetTimer.mTime = 0;
    mVelocity.y = getGravity();
    q1 = chooseTargetOffset();
    f32 x = q1.v[0];
    f32 x2 = q1.v[1];
    f32 x3 = q1.v[2];
    mTargetOffset.x = x;
    mTargetOffset.y = x2;
    mTargetOffset.z = x3;
    playAnim(1, -1, 0);
    mWaterFrames = 0;
}

void EnemyKuChase::executeToFieldEd()
{
    if (isAnimEnd()) mStateMachine.change(cState_Chase);
}

void EnemyKuChase::executeToFieldSt()
{
    if (!isAnimEnd()) {
        mPosition.setAdd(mPosition, mVelocity);
        return;
    }
    mStateMachine.change(cState_ToFieldEd);
}

void EnemyKuChase::executeToWaterEd()
{
    if ((s32)mStateMachine.mTimer > 0x14) {
        f32 landShadowScale = mLandShadowScale;
        mLandShadowScale = landShadowScale + (0.01f - landShadowScale) * 0.1f;
        mEnemyFlags &= ~0x84;
    }
    if (!isAnimEnd()) {
        mPosition.setAdd(mPosition, mVelocity);
        return;
    }
    mStateMachine.change(cState_Wait);
}

void EnemyKuChase::executeToWaterSt()
{
    mTargetHeadAngle = 0;
    if (isAnimEnd()) mStateMachine.change(cState_ToWaterEd);
}
