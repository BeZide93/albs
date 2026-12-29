#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyTendol.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "Types.hpp"

// Moves the target on along an ellipse around the point the camera looks at.
void EnemyTendol::circleCamera(bool keepsAngle)
{
    sead::Vector3f toTarget2;
    sead::Vector3f toTarget;
    f32 cos;
    f32 sin;
    f32 x;
    cos = 0.0f;
    sin = 0.0f;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    s32 angle = mCircleAngle - sEnemyTendolCircleSpeed;
    mCircleAngle = angle;
    sinCos(&sin, &cos, angle);
    f32 offsetZ = sEnemyTendolCircleRadius.z * cos;
    toTarget.x = sEnemyTendolCircleRadius.x * sin;
    toTarget.y = 0.0f;
    toTarget.z = offsetZ;
    mTargetPosition.setAdd(*sCameraMgr->getAt(), toTarget);
    mTargetPosition.z += 0.5f;
    if (!keepsAngle) {
        toTarget2.setSub(mTargetPosition, mPosition);
        chaseRate(&mAngle, angleOf(toTarget2), 0xB60B60, 0x7FFFFFFF, 0.1f);
    }
}

void EnemyTendol::executeHover()
{
    sead::Vector3f fromCamera;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mBodyOffset = *&sead::Vector3f::zero;
        fromCamera.setSub(mPosition, *sCameraMgr->getAt());
        mCircleAngle = angleOf(fromCamera);
        circleCamera(false);
        setAnimSpeed(1.4f);
        f32 y = mTargetPosition.y;
        f32 height = mPosition.y;
        f32 newHeight = height + (y - height) * 0.04f;
        mPosition.y = newHeight;
        if (newHeight >= y - 0.5f) mStateMachine.change(cState_Fly);
    }
}

void EnemyTendol::executeAttack()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f toPlayer;
    f32 x;
    f32 y;
    toPlayer = *&sead::Vector3f::zero;
    toPlayer2.setSub(*Actor::getPlayerPosition(), mPosition);
    if (getAnim() == 7) {
        chaseRate(&mAngle, angleOf(toPlayer2), 0xB60B60, 0x7FFFFFFF, 0.1f);
        f32 followRate = mFollowRate;
        mFollowRate = followRate + -followRate * 1.0f;
        circleCamera(true);
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 targetHeight = 10.4f + playerPosition->y * 1.5f;
        if (targetHeight > 12.0f) targetHeight = 12.0f;
        mTargetPosition.y = targetHeight;
        moveToTarget(mFollowRate);
        u32 time = mTimer.mTime;
        if (mTimer.mDuration > time) {
            mTimer.mTime = (s32)time + 1;
            return;
        }
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        if (!isAnimEnd()) return;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 x21 = playerPosition2->x;
        y = playerPosition2->y;
        mTargetPosition.z = playerPosition2->z;
        mTargetPosition.x = x21;
        mTargetPosition.y = y;
        changeAnim(8, -1, 0);
    } else if (getAnim() == 8) {
        f32 fallSpeed = mVelocity.y - 0.05f;
        if (fallSpeed < -0.2f) fallSpeed = -0.2f;
        mVelocity.y = fallSpeed;
        f32 positionX = mPosition.x;
        mPosition.x = positionX + (mTargetPosition.x - positionX) * 0.1f;
        f32 positionZ = mPosition.z;
        mPosition.z = positionZ + (mTargetPosition.z - positionZ) * 0.1f;
        if (!isOnWall() && !isOnGround()) {
            sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
            if (!(playerPosition3->y + 2.0f > mPosition.y)) goto L21;
        }
        f32 landingSpeed = mVelocity.y;
        if (!(landingSpeed > 0.0f)) landingSpeed = -landingSpeed;
        mLandingSpeed = landingSpeed;
        changeAnim(9, -1, 0);
        f32 animFrameMax3 = getAnimFrameMax();
        f32 speedY = mLandingSpeed / animFrameMax3 + mVelocity.y;
        if (speedY > 0.0f) speedY = 0.0f;
        mVelocity.y = speedY;
    } else if (!isAnimEnd()) {
        f32 animFrameMax6 = getAnimFrameMax();
        f32 recoverSpeedY = mLandingSpeed / animFrameMax6 + mVelocity.y;
        if (recoverSpeedY > 0.0f) recoverSpeedY = 0.0f;
        mVelocity.y = recoverSpeedY;
    } else {
        mStateMachine.change(cState_Hover);
    }
L21:;
    playSE2(sead::SafeString("SE_Tendol_FLY_ATTACK"), NULL);
}

// The player's own movement is added so that it keeps up, except while the player dashes.
void EnemyTendol::moveToTarget(f32 rate)
{
    sead::Vector3f playerMove;
    f32 chaseSpeed = rate * 0.1f;
    if (chaseSpeed < 0.0001f) chaseSpeed = 0.0001f;
    chaseRate(&mPosition, mTargetPosition, chaseSpeed, 0.08f, 0.16f);
    sPlayerMgr->getMove(&playerMove);
    playerMove.y = 0.0f;
    if (!sPlayerMgr->isDashing()) {
        playerMove.setMul(playerMove, 1.0f);
    } else {
        playerMove.setMul(playerMove, 0.0f);
    }
    playerMove.setMul(playerMove, rate);
    mPosition.setAdd(mPosition, playerMove);
}

void EnemyTendol::enterDie()
{
    die(-1);
}

void EnemyTendol::enterFly()
{
    sead::Vector3f fromCamera;
    changeAnim(2, -1, 0);
    enableAttack();
    mVelocity.y = 0.0f;
    s32 frames = (s32)sGlobalRandom->getU32(0x64) + 0xC8;
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
    fromCamera.setSub(mPosition, *sCameraMgr->getAt());
    mCircleAngle = angleOf(fromCamera);
    mEnemyFlags &= ~0x30;
}

void EnemyTendol::executeSurface()
{
    applyGravity(&mVelocity.y, true, -0.01f);
    if (!(mPosition.y < 10.4f)) {
        mVelocity.y = 0.0f;
        mStateMachine.change(cState_Fly);
    }
}

void EnemyTendol::enterWait()
{
    changeAnim(0, -1, 0);
}

void EnemyTendol::executeReaction()
{
    EnemyReaction* reaction = mReaction;
    if ((u8)reaction->mStateMachine.mState == cState_Wait) {
        if (mLife > 0) {
            if ((u8)reaction->mStateMachine.mPrevState == cState_Attack) {
                mStateMachine.change(cState_Hover);
                return;
            }
            mStateMachine.change(cState_Hover);
            mTimer.mTime = 0x50;
            enableAttack();
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyTendol::enterHover()
{
    f32 x;
    mTimer.mDuration = 0x50;
    mTimer.mRate = 0.0125f;
    mTimer.mTime = 0;
    disableAttack();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 targetHeight = 10.4f + playerPosition->y * 1.5f;
    if (targetHeight > 12.0f) targetHeight = 12.0f;
    mTargetPosition.y = targetHeight;
    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
    f32 heightToPlayer = playerPosition2->y - mPosition.y;
    mBodyOffset.x = 0.0f;
    mBodyOffset.y = heightToPlayer;
    mBodyOffset.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0xA, -1, 0);
}

void EnemyTendol::enterAttack()
{
    mEnemyFlags |= 0x30;
    mTimer.mDuration = 0xC;
    mTimer.mRate = 0.083333336f;
    mTimer.mTime = 0;
    enableAttack();
    changeAnim(7, -1, 0);
    mFollowRate = 1.0f;
    playSE(sead::SafeString("SE_Tendol_V_ATTACK"), NULL);
}

void EnemyTendol::enterSurface()
{
    changeAnim(1, -1, 0);
}

void EnemyTendol::enterReaction()
{

}
