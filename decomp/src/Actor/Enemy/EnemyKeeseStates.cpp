#include "Actor/Enemy/EnemyKeeseStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKeese.hpp"
#include "Actor/Enemy/EnemyKeeseParts.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/FloorKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "Types.hpp"

void EnemyKeese::executeAttack()
{
    sead::Vector3f toStart;
    f32 z;
    f32 heightDiff = mStartPosition.y - mPosition.y;
    if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
    if (heightDiff < 10.0f) {
        s32 flyStep = mFlyStep;
        if (flyStep == 0) {
            startFlight(Actor::getPlayerPosition());
            return;
        }
        if (flyStep == 1) {
            updateFlight();
            return;
        }
        if (flyStep != 2) return;
        f32 x10 = mVelocity.z * 0.97f;
        mVelocity.x *= 0.97f;
        mVelocity.z = x10;
        u32 time = mTimer.mTime;
        if (mTimer.mDuration > time) {
            mTimer.mTime = (s32)time + 1;
            return;
        }
        if (mBehavior == 0) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mStateMachine.change(cState_Descend);
            return;
        }
        toStart.setSub(mStartPosition, mPosition);
        f32 x19 = toStart.x;
        z = toStart.z;
        if (__builtin_sqrtf(x19 * x19 + z * z) < 12.0f) {
            if (!isPlayerInRange(5.5f, 0.0f)) {
                mStateMachine.change(cState_AlwaysFly);
                return;
            }
            mStateMachine.change(cState_Attack);
            return;
        }
    }
    mStateMachine.change(cState_GoHome);
}

void EnemyKeese::executeGoHome()
{
    sead::Vector3f toTarget;
    toTarget.setSub(mTargetPosition, mPosition);
    toTarget.y = 0.0f;
    toTarget.normalize();
    s32 angle = angleOf(toTarget);
    chaseRate(&mAngle, angle, 0x5B05B0, sEnemyKeeseTurnMax, 0.5f);
    bool hasArrived = chaseRate(&mPosition, mTargetPosition, 0.1f, 0.02f, 0.11f);
    if (hasArrived) {
        mEnemyFlags |= 16;
        mStateMachine.change(mBehavior == 0 ? 5 : 7);
    }
}

void EnemyKeese::executeDescend()
{
    f32 x = mPosition.y - 0.05f;
    mPosition.y = x;
    f32 restHeight = mRestHeight;
    if (!(x <= restHeight)) {
        u32 time = mTimer.mTime;
        if (mTimer.mDuration > time) {
            mTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Rest);
        }
    } else {
        mPosition.y = restHeight;
        mStateMachine.change(cState_Rest);
    }
    approachIn(&mAngle, 0, mTurnFrames);
    s32 turnFrames = mTurnFrames;
    if (turnFrames > 0) mTurnFrames = turnFrames - 1;
}

void EnemyKeese::enterDie()
{
    die(-1);
}

void EnemyKeese::executeHovering()
{
    sead::Vector3f toPlayer;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer.y = 0.0f;
    toPlayer.normalize();
    s32 angle = angleOf(toPlayer);
    chaseRate(&mAngle, angle, 0x5B05B0, sEnemyKeeseTurnMax, 0.5f);
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if (!isPlayerInRange(5.5f, 0.0f)) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 heightDiff = playerPosition->y - mPosition.y;
        if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
        if (heightDiff >= 10.0f) mStateMachine.change(cState_GoHome);
    } else {
        mStateMachine.change(cState_Attack);
    }
}

void EnemyKeese::enterRest()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (!mRestsAtHome) mVelocity.y = getGroundVelocityY();
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    if ((u8)mStateMachine.mPrevState == cState_Descend) {
        playAnim(2, 7, 0);
    } else {
        playAnim(2, 0, 0);
    }
    setMoveKind(1);
}

void EnemyKeese::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    playAnim(2, 0, 0);
    setMoveKind(1);
}

void EnemyKeese::executeReaction()
{
    EnemyReaction* reaction = mReaction;
    if ((u8)reaction->mStateMachine.mState == cState_Hovering) {
        if (mLife > 0) {
            if (mBehavior != 0) {
                mStateMachine.change(cState_AlwaysFly);
                return;
            }
            if ((u8)reaction->mStateMachine.mPrevState != cState_GoHome) {
                mStateMachine.change(cState_Descend);
                return;
            }
            mIsDisturbed = true;
            mStateMachine.change(cState_Attack);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyKeese::executeAlwaysFly()
{
    sead::Vector3f target;
    f32 x;
    if (!isPlayerInRange(5.5f, 0.0f)) {
        s32 flyStep = mFlyStep;
        if (flyStep == 0) {
            f32 x5 = sPadMgr->mRandom.getF32();
            target.x = x5 * 6.0f + -3.0f + mStartPosition.x;
            target.y = mStartPosition.y;
            f32 x6 = sPadMgr->mRandom.getF32();
            target.z = x6 * 6.0f + -3.0f + mStartPosition.z;
            startFlight(&target);
            return;
        }
        if (flyStep == 1) {
            updateFlight();
            return;
        }
        if (flyStep == 2) {
            f32 x15 = mVelocity.z * 0.97f;
            mVelocity.x *= 0.97f;
            mVelocity.z = x15;
            u32 time = mTimer.mTime;
            if (time < mTimer.mDuration) {
                mTimer.mTime = (s32)time + 1;
            } else {
                mFlyStep = 0;
            }
        }
    } else {
        mStateMachine.change(cState_Attack);
    }
}

void EnemyKeese::enterAttack()
{
    if (mBehavior == 0) {
        playAnim(0, 0, 0);
        mEnemyFlags |= 0x24;
        mParts.enableAttacks(1);
        enableAttack();
        mEnemyFlags |= 128;
    } else {
        playAnim(0, -1, 0);
    }
    setMoveKind(2);
    mFlyStep = 0;
    mRestsAtHome = false;
    mEnemyFlags |= 16;
}

void EnemyKeese::enterGoHome()
{
    f32 x;
    mTargetPosition = mStartPosition;
    mTargetPosition.y += 0.6f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~32;
    playAnim(0, -1, 0);
    mEnemyFlags &= ~16;
    mRestsAtHome = true;
}

void EnemyKeese::enterDescend()
{
    f32 groundHeight;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if (mRestsAtHome) {
        mRestHeight = mStartPosition.y;
    } else {
        groundHeight = 0.0f;
        if (getFloorKind(&mPosition, false, &groundHeight, false) == cFloorKind_Normal) {
            f32 groundHeight2 = groundHeight;
            mRestHeight = groundHeight2;
            f32 fallHeight = mPosition.y - groundHeight2;
            if (!(fallHeight > 0.0f)) fallHeight = -fallHeight;
            s32 frames = toInt(fallHeight * 20.0f);
            mTurnFrames = frames;
            mTimer.mDuration = frames + 0x3C;
            if (frames + 0x3C == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)(frames + 0x3C);
            }
            mTimer.mTime = 0;
            return;
        }
        mStateMachine.change(cState_Attack);
    }
}

void EnemyKeese::startFlight(sead::Vector3f* target)
{
    sead::Vector3f toTarget;
    f32 x;
    f32 speedY;
    mFlySpeed = 0.0f;
    mFlyAngle = mAngle;
    toTarget.setSub(*target, mPosition);
    s32 angle = angleOf(toTarget);
    bool v3 = checkChance(0x32);
    s32 sEnemyKeeseStartAngle2 = sEnemyKeeseStartAngle;
    mFlyAngle = v3 ? sEnemyKeeseStartAngle2 + angle : angle - sEnemyKeeseStartAngle2;
    mTimer.mDuration = 0x78;
    mTimer.mRate = 0.008333334f;
    mTimer.mTime = 0;
    mTargetPosition.x = target->x;
    mTargetPosition.y = target->y;
    mTargetPosition.z = target->z;
    f32 targetHeight = mTargetPosition.y + 0.6f;
    mTargetPosition.y = targetHeight;
    f32 x9 = mPosition.y;
    if (x9 < targetHeight) {
        speedY = 0.05f;
    } else {
        if (!(x9 > targetHeight)) {
            mVelocity.y = 0.0f;
            goto L33;
        }
        speedY = -0.05f;
    }
    mVelocity.y = speedY;
L33:;
    mFlyStep++;
}

void EnemyKeese::updateFlight()
{
    sead::Vector3f toTarget;
    f32 x;
    f32 y = mVelocity.y;
    f32 flySpeed = mFlySpeed;
    mFlySpeed = flySpeed + (0.1f - flySpeed) * 0.1f;
    toTarget.setSub(mTargetPosition, mPosition);
    s32 angle = angleOf(toTarget);
    chaseRate(&mFlyAngle, angle, sEnemyKeeseFlyTurnMin, sEnemyKeeseFlyTurnMax, 0.1f);
    chaseRate(&mAngle, mFlyAngle, 0x5B05B0, sEnemyKeeseTurnMax, 0.5f);
    setVelocity(mFlyAngle, mFlySpeed);
    mVelocity.y = y;
    f32 x16 = mTargetPosition.x - mPosition.x;
    f32 x17 = mTargetPosition.z - mPosition.z;
    if (x16 * x16 + x17 * x17 >= 1.0f) {
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
            goto L45;
        }
    }
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
    mFlyStep++;
L45:;
    f32 height = mPosition.y;
    f32 targetHeight = mTargetPosition.y;
    if (height != targetHeight) {
        f32 speedY2 = mVelocity.y;
        if ((speedY2 > 0.0f && height > targetHeight) || (speedY2 < 0.0f && height < targetHeight)) {
            mPosition.y = targetHeight;
            mVelocity.y = 0.0f;
        }
    }
}

void EnemyKeese::enterHovering()
{
    f32 x;
    Timer* timer;
    s32 v;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if ((u8)mStateMachine.mPrevState == cState_Reaction) {
        timer = &mTimer;
        mTimer.mDuration = 0x64;
        v = 0;
        timer->mRate = 0.01f;
    } else {
        timer = &mTimer;
        mTimer.mDuration = 0;
        v = 0;
        timer->mRate = 0.0f;
    }
    timer->mTime = v;
    playAnim(0, -1, 0);
}

void EnemyKeese::enterReaction()
{
    if (mLife <= 0) {
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyChasupa) {
            playSE(sead::SafeString("SE_Keese_V_DIE"), NULL);
            return;
        }
        playSE(sead::SafeString("SE_Chasupa_V_DIE"), NULL);
    }
}

void EnemyKeese::enterAlwaysFly()
{
    mEnemyFlags |= 32;
    playAnim(0, -1, 0);
    mFlyStep = 0;
}
