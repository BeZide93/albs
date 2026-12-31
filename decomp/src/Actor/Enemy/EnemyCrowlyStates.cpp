#include "Actor/Enemy/EnemyCrowlyStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyCrowly.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyCrowly::executeAttack()
{
    s32 string2[2];
    s32 string[2];
    f32 x;
    s32 step = mStep;
    u32 timer = (s32)data_006F5988;
    if (step == 0) {
        field<s32>(((sead::SafeString*)string), 0x0) = timer;
        ((sead::SafeString*)string)->mStringTop = "SE_Crowly_ATTACK_FLY";
        playSE2((*(sead::SafeString*)string), NULL);
        u32 time = mDiveTimer.mTime;
        if (time < mDiveTimer.mDuration) {
            timer = (s32)time + 1;
            mDiveTimer.mTime = timer;
        } else {
            mStep++;
            mVelocity.y = 0.0f;
            mClimbAcceleration = 0.00041666668f;
            playAnim(1, -1, 0);
            mStateMachine.mTimer = 0;
        }
    } else if (step == 1) {
        field<s32>(((sead::SafeString*)string2), 0x0) = timer;
        ((sead::SafeString*)string2)->mStringTop = "SE_Crowly_HOVERING";
        playSE2((*(sead::SafeString*)string2), NULL);
        mTargetDirection.setSub(*Actor::getPlayerPosition(), mPosition);
        mTargetDirection.y = 0.0f;
        mTargetDirection.normalize();
        s32 targetAngle = angleOf(mTargetDirection);
        chaseRate(&mAngle, targetAngle, 0x5B05B0, sEnemyCrowlyTurnMax, 0.06f);
        mAnim->mTracks->mSpeed = 0.5f * ((f32)(s32)mStateMachine.mTimer - 0.0f) / 50.0f + 0.5f;
        if (mPosition.y < mGroundHeight + 5.5f) mVelocity.y = mVelocity.y + mClimbAcceleration * 2.0f;
        mVelocity.x *= 0.97f;
        mVelocity.z *= 0.97f;
        if (!sPlayerMgr->isFallingIntoHole()) {
            timer = mStateMachine.mTimer;
            if (timer < 0x78) return;
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 homeToPlayerX = playerPosition->x - mStartPosition.x;
            f32 homeToPlayerZ = playerPosition->z - mStartPosition.z;
            if (homeToPlayerX * homeToPlayerX + homeToPlayerZ * homeToPlayerZ < 256.0f) {
                enterAttack();
                return;
            }
        }
        mStateMachine.change(cState_GoHome);
    }
}

void EnemyCrowly::executeGoHome()
{
    f32 x;
    f32 velocityY;
    s32 step = mStep;
    if (step == 0) {
        playSE2(sead::SafeString("SE_Crowly_HOVERING"), NULL);
        mTargetDirection.setSub(mStartPosition, mPosition);
        mTargetDirection.y = 0.0f;
        f32 distance = mTargetDirection.normalize();
        s32 targetAngle = angleOf(mTargetDirection);
        chaseRate(&mAngle, targetAngle, 0x5B05B0, sEnemyCrowlyTurnMax, 0.06f);
        mVelocity.x = mTargetDirection.x * 0.06f;
        mVelocity.z = mTargetDirection.z * 0.06f;
        if (mMovedDistanceSq >= 0.01f || !isOnWall()) {
            u16 wallClimbFrames = mWallClimbFrames;
            if (wallClimbFrames == 0) {
                velocityY = (mStartPosition.y - mPosition.y) * 0.08f;
            } else {
                mWallClimbFrames = wallClimbFrames - 1;
                velocityY = mVelocity.y + 0.01f;
            }
            mVelocity.y = velocityY;
        } else {
            mVelocity.y += 0.01f;
            mWallClimbFrames = 5;
        }
        if (distance < 0.06f) {
            mStep++;
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
            mVelocity.y = -0.033333335f;
            mStateMachine.mTimer = 0;
        }
    } else if (step == 1) {
        approachIn(&mAngle, mStartAngleY, 0x5A - mStateMachine.mTimer);
        if (mStateMachine.mTimer >= 0x5A) mStateMachine.change(cState_Wait);
    }
}

void EnemyCrowly::enterDie()
{
    die(-1);
}

void EnemyCrowly::executeHovering()
{
    playSE2(sead::SafeString("SE_Crowly_HOVERING"), NULL);
    mAnim->mTracks->mSpeed = 0.5f * ((f32)(s32)mStateMachine.mTimer - 0.0f) / 50.0f + 0.5f;
    if (mPosition.y < mGroundHeight + 5.5f) mVelocity.y = mVelocity.y + mClimbAcceleration * 2.0f;
    mTargetDirection.setSub(*Actor::getPlayerPosition(), mPosition);
    mTargetDirection.y = 0.0f;
    mTargetDirection.normalize();
    s32 targetAngle = angleOf(mTargetDirection);
    chaseRate(&mAngle, targetAngle, 0x5B05B0, sEnemyCrowlyTurnMax, 0.06f);
    if (mStateMachine.mTimer >= 0x64) mStateMachine.change(cState_Attack);
}

void EnemyCrowly::enterWait()
{
    playAnim(0, -1, 0);
}

void EnemyCrowly::executeReaction()
{
    f32 x;
    if ((u8)mReaction->mStateMachine.mState == 6) {
        mBodySize.x = 1.0f;
        mBodySize.y = 8.0f;
        mBodySize.z = 1.0f;
        mBodyOffset.x = 0.0f;
        mBodyOffset.y = -4.0f;
        mBodyOffset.z = 0.0f;
    }
    if ((u8)mReaction->mStateMachine.mState == cState_Wait) {
        extendBody();
        if (mLife > 0) {
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 homeToPlayerX = playerPosition->x - mStartPosition.x;
            f32 homeToPlayerZ = playerPosition->z - mStartPosition.z;
            if (homeToPlayerX * homeToPlayerX + homeToPlayerZ * homeToPlayerZ < 256.0f) {
                mStateMachine.change(cState_Hovering);
                return;
            }
            mStateMachine.change(cState_GoHome);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyCrowly::enterAttack()
{
    sead::Vector3f scaled2;
    sead::Vector3f toTarget;
    sead::Vector3f moved;
    AnimRequest request;
    sead::Vector3f scaled;
    f32 x;
    mStep = 0;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    scaled.setMul(sead::Vector3f::ey, -0.15f);
    moved = scaled;
    scaled2.setAdd(*playerPosition, moved);
    toTarget = scaled2;
    toTarget.setSub(toTarget, mPosition);
    f32 toTargetX = toTarget.x;
    f32 toTargetZ = toTarget.z;
    f32 duration = __builtin_sqrtf(toTargetX * toTargetX + toTargetZ * toTargetZ) * 8.130081f;
    s32 frames = toInt(duration);
    if ((f32)frames != duration && 0.0f <= duration) frames++;
    f32 toTargetY = toTarget.y;
    toTarget.y = 0.0f;
    toTarget.normalize();
    mVelocity.x = toTarget.x * 0.123f;
    mVelocity.z = toTarget.z * 0.123f;
    mVelocity.y = toTargetY / (f32)frames;
    mDiveTimer.mDuration = frames;
    if (frames == 0) {
        mDiveTimer.mRate = 0.0f;
    } else {
        mDiveTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mDiveTimer.mTime = 0;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mKeepsPrevMoving = true;
    request.mTrackNum = 1;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mAnim = 2;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnim->play(&request);
    mAnim->mTracks->mSpeed = 0.3f;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyKyune) {
        playSE(sead::SafeString("SE_Crowly_V_ATTACK"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Kyune_V_ATTACK"), NULL);
}

void EnemyCrowly::enterGoHome()
{
    sead::Vector3f scaled2;
    sead::Vector3f toTarget;
    sead::Vector3f moved;
    sead::Vector3f scaled;
    f32 x;
    mStep = 0;
    scaled.setMul(sead::Vector3f::ey, 3.0f);
    moved = scaled;
    scaled2.setAdd(mStartPosition, moved);
    toTarget = scaled2;
    toTarget.setSub(toTarget, mPosition);
    f32 toTargetX = toTarget.x;
    f32 toTargetZ = toTarget.z;
    f32 duration = __builtin_sqrtf(toTargetX * toTargetX + toTargetZ * toTargetZ) * 16.666668f;
    s32 frames = toInt(duration);
    if ((f32)frames != duration && 0.0f <= duration) frames++;
    f32 toTargetY = toTarget.y;
    toTarget.y = 0.0f;
    toTarget.normalize();
    mVelocity.x = toTarget.x * 0.06f;
    mVelocity.z = toTarget.z * 0.06f;
    mVelocity.y = toTargetY / (f32)frames;
    mDiveTimer.mDuration = frames;
    if (frames == 0) {
        mDiveTimer.mRate = 0.0f;
    } else {
        mDiveTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mDiveTimer.mTime = 0;
    mWallClimbFrames = 0;
    playAnim(1, -1, 0);
}

void EnemyCrowly::enterHovering()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mClimbAcceleration = 0.0003f;
    playAnim(1, -1, 0);
}

void EnemyCrowly::enterReaction()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (mLife > 0) {
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyKyune) {
            playSE(sead::SafeString("SE_Crowly_V_DAMAGE"), NULL);
            return;
        }
        playSE(sead::SafeString("SE_Kyune_V_DAMAGE"), NULL);
        return;
    }
    s32 actorId2 = getActorId();
    if (actorId2 != cActorId_EnemyKyune) {
        playSE(sead::SafeString("SE_Crowly_V_DIE"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Kyune_V_DIE"), NULL);
}
