#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyZazakku.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Types.hpp"

void EnemyZazakku::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        if (mLife > 0) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 offsetX = mPosition.x - playerPosition->x;
            f32 offsetZ = mPosition.z - playerPosition->z;
            if (offsetX * offsetX + offsetZ * offsetZ > 156.25f) {
                mStateMachine.change(cState_Wait);
                return;
            }
            s8 prevState = mStateMachine.mPrevState;
            if (prevState == 3 || prevState == 2) {
                mStateMachine.change(cState_ChasePlayer);
                return;
            }
            mStateMachine.change(cState_FindPlayer);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyZazakku::executeFindPlayer()
{
    sead::Vector3f target;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x;
    target.y = y;
    walkToward(&target, 0x2222222, mSpeed);
    if (isAnimEnd()) mStateMachine.change(cState_ChasePlayer);
}

void EnemyZazakku::enterAppear()
{
    f32 x;
    f32 z;
    mEnemyFlags |= 0x33;
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0xA, -1, 0);
    setAnimSpeed(0.0f);
    f32 x5 = mPosition.x;
    z = mPosition.z;
    f32 x6 = mPosition.y + 6.5f;
    mPrevPosition.x = x5;
    mPrevPosition.y = x6;
    mPrevPosition.z = z;
    mPosition.y = x6;
    mAppearPosition.x = x5;
    mAppearPosition.y = x6;
    mAppearPosition.z = z;
    mModel->mAlpha = 0.0f;
}

void EnemyZazakku::executeChasePlayer()
{
    Segment3f path;
    f32 progress;
    sead::Vector3f target;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x;
    target.y = y;
    mSpeed = 0.03f;
    walkToward(&target, 0x2222222, 0.03f);
    u32 time = mStateTimer.mTime;
    if (time >= mStateTimer.mDuration) {
        f32 offsetX = mPosition.x - target.x;
        f32 offsetZ = mPosition.z - target.z;
        if (offsetX * offsetX + offsetZ * offsetZ > 156.25f) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateTimer.mDuration = 0xB4;
        mStateTimer.mRate = 0.0055555557f;
        mStateTimer.mTime = 0;
    } else {
        mStateTimer.mTime = (s32)time + 1;
        s32 npcTimer = mNpcTimer;
        if (npcTimer != 0) {
            mNpcTimer = npcTimer - 1;
            if (npcTimer != 1) goto L70;
            Actor* targetNpc = getTargetNpc();
            if (targetNpc) {
                path.mStart = mPosition;
                f32 x12 = targetNpc->mPosition.x;
                f32 y2 = targetNpc->mPosition.y;
                path.mEnd.z = targetNpc->mPosition.z;
                path.mEnd.x = x12;
                path.mEnd.y = y2;
                f32 pathDistanceSq = calcSegmentDistanceSq(Actor::getPlayerPosition(), &path, &progress);
                f32 pathRate = progress;
                if (0.0f < pathRate && pathRate < 1.0f) {
                    f32 playerAvoidDistance = mPlayerAvoidDistance;
                    if (pathDistanceSq < playerAvoidDistance * playerAvoidDistance) {
                        mNpcTimer = 0x1E;
                        goto L70;
                    }
                }
            }
            if (mNpcTimer != 0) goto L70;
        }
        Actor* visibleNpc = getTargetNpc();
        if (visibleNpc && canSee(&visibleNpc->mPosition, 2.5f)) {
            mStateMachine.change(cState_ChaseNpc);
            return;
        }
    }
L70:;
    avoidOthers();
}

void EnemyZazakku::enterFindNpc()
{
    f32 x;
    mJointCallback.mTargetId = mTargetNpcId;
    mJointCallback.mMode = 2;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    changeAnim(4, -1, 0);
}

void EnemyZazakku::enterCatchNpc()
{
    sead::Vector3f offset;
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    changeAnim(0xB, -1, 0);
    Actor* targetNpc = getTargetNpc();
    if (targetNpc) {
        offset.setSub(targetNpc->mPosition, mPosition);
        mTargetAngle = angleOf(offset);
    }
    mEnemyFlags &= ~128;
}

void EnemyZazakku::enterChaseNpc()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.03f;
    changeAnim(3, -1, 0);
    mStateTimer.mDuration = 0xB4;
    mStateTimer.mRate = 0.0055555557f;
    mStateTimer.mTime = 0;
    mPlayerAvoidDistance = sPadMgr->mRandom.getF32() * 1.0f + 3.5f;
    mNpcTimer = 0;
    mMinNpcDistanceSq = 3.40282347e38f;
}

void EnemyZazakku::enterReaction()
{

}

void EnemyZazakku::enterFindPlayer()
{
    f32 x;
    mJointCallback.mTargetId = 0;
    mJointCallback.mMode = 2;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    changeAnim(4, -1, 0);
}
