#include "Actor/Enemy/EnemyLynelStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyLynel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/ObjLynelFire.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Something solid lies between the Lynel and the target.
bool EnemyLynel::isWayBlocked(sead::Vector3f* target)
{
    s32 start[3];
    s32 end[3];
    s32 query[11];
    s32 x;
    if ((u32)(sStageMgr->mLocation.mCourse - 0x18) <= 2) return false;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    field<f32>(start, 0x0) = mPosition.x;
    field<f32>(start, 0x4) = y;
    field<f32>(start, 0x8) = z;
    x = bits(target->x);
    s32 y2 = bits(target->y);
    field<s32>(end, 0x8) = bits(target->z);
    field<s32>(end, 0x0) = x;
    field<s32>(end, 0x4) = y2;
    field<f32>(start, 0x4) = y + 0.01f;
    field<f32>(end, 0x4) = flt(y2) + 0.01f;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x78;
    field<s32>(query, 0x20) = (s32)start;
    return sCollisionMgr->checkLine((SweepQuery*)query, 0x3F);
}

void EnemyLynel::executeBlaze()
{
    sead::Matrix34f matrix;
    sead::Vector3f toPlayer2;
    s32 b64;
    sead::Vector3f toPlayer;
    sead::Vector3f nosePosition;
    s32 headAngle;
    s32 toLeft;
    s32 toRight;
    f32 x;
    f32 y;
    u32 time;
    u32 time2;
    u8 blazeStep = mBlazeStep;
    if (blazeStep == 0) {
        if (!isAnimEnd()) goto L52;
        mBlazeStep = 1;
    } else if (blazeStep != 1) {
        if (blazeStep != 2) goto L86;
        if (!isAnimEnd()) goto L52;
        chooseState();
        goto L52;
    }
    time = mBlazeTimer.mTime;
    if (time < mBlazeTimer.mDuration) {
        mBlazeTimer.mTime = (s32)time + 1;
    } else {
        mBlazeTimer.mDuration = 5;
        mBlazeTimer.mRate = 0.2f;
        mBlazeTimer.mTime = 0;
        b64 = mId;
        ObjLynelFire::create(&mMouthPosition, mFireAngle, &b64, mFirePitch, 0, 0);
    }
    time2 = mStateTimer.mTime;
    if (time2 < mStateTimer.mDuration) {
        mStateTimer.mTime = (s32)time2 + 1;
        new (&matrix) sead::SafeString("SE_Lynel_FRAME");
        playSE2(sead::SafeString("SE_Lynel_FRAME"), NULL);
    } else {
        changeAnim(8, -1, 0);
        mBlazeStep = 2;
        new (&matrix) sead::SafeString("SE_Lynel_FRAME_FINISH");
        playSE(sead::SafeString("SE_Lynel_FRAME_FINISH"), NULL);
    }
L52:;
    if (mBlazeStep == 1) {
        if (!Actor::isPlayerScaled()) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 heightDiff = playerPosition->y - mPosition.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff <= 1.0f) {
                s32 frame = sSceneMgr->mFrame;
                s32 v13 = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)frame * (u32)0x49249249)) >> 32) >> 1;
                if (frame + (v13 - (v13 << 3)) != 0) goto L83;
            }
        }
        if (Actor::isPlayerScaled() || isWayBlocked(Actor::getPlayerPosition())) {
            mStateMachine.change(cState_Wait);
            return;
        }
    }
L83:;
    if (mBlazeStep == 2) return;
L86:;
    toPlayer = *&sead::Vector3f::zero;
    f32 x30 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    nosePosition.z = sead::Vector3f::zero.z;
    nosePosition.x = x30;
    nosePosition.y = y;
    s32 noseJoint = mNoseJoint;
    nn::math::MTX34Copy(&matrix, &mModel->mSkeletonState->mMatrices[noseJoint]);
    nosePosition.x = matrix.m[0][3];
    nosePosition.y = matrix.m[1][3];
    nosePosition.z = matrix.m[2][3];
    toPlayer2.setSub(*Actor::getPlayerPosition(), nosePosition);
    s32 angle = getAngle(toPlayer2.x, toPlayer2.z);
    mTargetAngle = angle;
    headAngle = angle - mAngle;
    s32 sEnemyLynelHeadAngleMax2 = sEnemyLynelHeadAngleMax;
    clampAngle(&headAngle, -sEnemyLynelHeadAngleMax2, sEnemyLynelHeadAngleMax2);
    s32 headAngle2 = headAngle;
    mTargetHeadAngle = headAngle2;
    if (chaseRate(&mJointCallback.mAngle, headAngle2, 0xB60B60, 0x38E38E3, 0.4f)) {
        toLeft = mJointCallback.mAngle - -sEnemyLynelHeadAngleMax;
        s32 v17 = absAngle(&toLeft);
        if ((u32)sEnemyLynelHeadLimitMargin <= (u32)v17) {
            toRight = mJointCallback.mAngle - sEnemyLynelHeadAngleMax;
            s32 v18 = absAngle(&toRight);
            if ((u32)sEnemyLynelHeadLimitMargin <= (u32)v18) {
                if (mBlazeStep == 0) return;
                changeAnim(6, -1, 0);
                return;
            }
        }
        chaseRate(&mAngle, mTargetAngle, sEnemyLynelBlazeTurnMin, sEnemyLynelBlazeTurnMax, 0.08f);
        if (mBlazeStep != 0) changeAnim(7, -1, 0);
    }
}

void EnemyLynel::executeSearch()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    f32 x;
    toPlayer = *&sead::Vector3f::zero;
    toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
    mTargetAngle = getAngle(toPlayer2.x, toPlayer2.z);
    if (!turnToTarget(true)) return;
    chooseState();
}

void EnemyLynel::enterDie()
{
    die(-1);
}

void EnemyLynel::enterFind()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    s32 headAngle[2];
    f32 x;
    toPlayer = *&sead::Vector3f::zero;
    toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 angle = getAngle(toPlayer2.x, toPlayer2.z);
    field<s32>(headAngle, 0x0) = angle - mAngle;
    s32 sEnemyLynelHeadAngleMax2 = sEnemyLynelHeadAngleMax;
    clampAngle((s32*)headAngle, -sEnemyLynelHeadAngleMax2, sEnemyLynelHeadAngleMax2);
    mTargetAngle = field<s32>(headAngle, 0x0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(3, -1, 0);
}

void EnemyLynel::enterMove()
{
    sead::Vector3f target2;
    sead::Vector3f target;
    u32 v = sGlobalRandom->getU32(0x5A);
    mTargetAngle = (v * 0x5B05B << 5) + mAngle + (s32)(s32)0xE0000020;
    f32 homeX = mHomePosition.x - mPosition.x;
    f32 homeZ = mHomePosition.z - mPosition.z;
    if (homeX * homeX + homeZ * homeZ >= 30.25f) {
        if (isWayBlocked(&mHomePosition)) mHomePosition = mPosition;
    } else {
        target.x = 0.0f;
        target.y = 0.1f;
        target.z = 5.5f;
        rotateY(&target, mTargetAngle);
        target.setAdd(target, mPosition);
        if (isWayBlocked(&target)) {
            target2.setSub(mHomePosition, mPosition);
            mTargetAngle = getAngle(target2.x, target2.z);
        }
    }
    unk978 = 0;
    s32 frames = toUInt(100.0f + getRandom()->getF32() * 1.0f * 100.0f);
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    changeAnim(1, -1, 0);
}

void EnemyLynel::enterWait()
{
    f32 x;
    if (!checkChance(0x32)) {
        mLookStep = 2;
    } else {
        mLookStep = 0;
    }
    mSeesPlayer = false;
    s32 frames = toUInt(50.0f + getRandom()->getF32() * 1.0f * 50.0f);
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
}

void EnemyLynel::executeReaction()
{
    disableAttack();
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        mIsReacting = false;
        if (mLife > 0) {
            mStateMachine.change(!mThrowsFireBalls ? 5 : 3);
            enableAttack();
            return;
        }
        mStateMachine.change(cState_Die);
    }
}
