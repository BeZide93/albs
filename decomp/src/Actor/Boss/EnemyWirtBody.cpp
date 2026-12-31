#include "Actor/Boss/EnemyWirtBody.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/EnemyWirtShield.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/Angle.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays9.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

void EnemyWirtBody::executeGround()
{
    u32 time;
    if (getAnim() == 8) {
        f32 frame = getAnimFrame() + 2.0f;
        f32 rate = frame / (getAnimFrameMax() + 2.0f);
        f32 wave = sinF(4.712389f * rate);
        f32 rest = 1.0f - rate;
        mCurrentModelOffset.y = sWirtRaisedModelOffset.y - wave * 1.5f - (1.0f - rest * rest) * 1.5f;
        mModelOffset = mCurrentModelOffset;
        if (isAnimFrame(6.0f)) sCameraMgr->shake(2);
        time = isAnimEnd();
        if ((s32)time != 0) {
            if (!mIsSecondHalf) {
                changeAnim(0, -1, 0);
                mBossEvent.end();
                mIsVulnerable = true;
                return;
            }
            if (mAttackCounter.mDuration <= mAttackCounter.mTime) {
                mStateMachine.change(cState_ToLaser);
                return;
            }
            mStateMachine.change(cState_Tame);
        }
    } else {
        mCurrentModelOffset = sWirtRaisedModelOffset;
        mModelOffset = mCurrentModelOffset;
        u32 time2 = mTimer.mTime;
        if (mTimer.mDuration > time2) mTimer.mTime = (s32)time2 + 1;
        time = mBossEvent.update();
        if ((s32)time != 0) {
            time = mTimer.mTime;
            if (mTimer.mDuration <= time) {
                mLooksAtPlayer = true;
                mIsSecondHalf = true;
                mStateMachine.change(cState_ToJump);
            }
        }
    }
}

void EnemyWirtBody::executeToJump()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Tame);
}

void EnemyWirtBody::turnToPlayer()
{
    s32 angleLeft;
    sead::Vector3f toPlayer;
    sead::Vector3f delta;
    s32 turnSpeed;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        delta.setSub(*sPlayerMgr2->mPlayerPosition, mPosition);
        toPlayer = delta;
        s32 targetAngle = angleOf(toPlayer);
        bool isVulnerable = mIsVulnerable;
        angleLeft = targetAngle - mAngle;
        if (!isVulnerable) {
            s32 absAngleLeft = absAngle(&angleLeft);
            f32 rate = (f32)(u32)absAngleLeft / (f32)sWirtFullTurnAngle;
            if (rate > 1.0f) rate = 1.0f;
            turnSpeed = toInt((f32)sWirtTurnSpeed * rate);
        } else {
            s32 absAngleLeft2 = absAngle(&angleLeft);
            f32 rate2 = (f32)(u32)absAngleLeft2 / (f32)sWirtFullTurnAngleSecond;
            if (rate2 > 1.0f) rate2 = 1.0f;
            turnSpeed = toInt((f32)sWirtTurnSpeedSecond * rate2);
        }
        s32 angle = mAngle;
        if (targetAngle - angle < 0) turnSpeed = -turnSpeed;
        mTurnSpeed = turnSpeed;
        mAngle = turnSpeed + angle;
    }
}

void EnemyWirtBody::removeShield(s32 shield)
{
    s32 i = 0;
    mShieldIds[safeIndex(shield, 0xF)] = i;
    s32 slot = 0;
    mShieldNum--;
    do {
        s32* p = &mShieldIds[safeIndex(i, 0xF)];
        if (*p == 0) {
            mShieldSlots[safeIndex(i, 0xF)] = -1;
        } else {
            mShieldSlots[safeIndex(i, 0xF)] = slot;
            slot++;
        }
        i++;
    } while (i < 0xF);
}

void EnemyWirtBody::postCalc(s32 result)
{
    sead::Vector3f focus;
    f32 x;
    if ((mEnemyFlags & 1) != 0) {
        f32 y = mStartPosition.y;
        f32 z = mPosition.z;
        focus.x = mPosition.x;
        focus.y = y;
        focus.z = z;
        sCameraMgr->mCamera->addFocus(&focus, 1);
    }
    EnemyBase::postCalc(result);
}

void EnemyWirtBody::enterDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0xB, -1, 0);
    mDieAnimator->mTracks->mSpeed = 1.0f;
    mEnemyFlags &= ~0x8C;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mDieCameraTarget;
    mBossEvent.startDie();
    mLooksAtPlayer = false;
}

void EnemyWirtBody::executeToLaser()
{
    mStateMachine.change(cState_LaserReady);
}

void EnemyWirtBody::exitHide(s32 next)
{

}

void EnemyWirtBody::exitJump(s32 next)
{
    mIsGravityOff = false;
}

void EnemyWirtBody::enterHide()
{
    f32 x;
    mEnemyFlags &= ~0x8F;
    playAnim(9, 0, 0);
    setAnimSpeed(0.0f);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mLooksAtPlayer = false;
}

void EnemyWirtBody::enterJump()
{
    sead::Vector3f toTarget;
    changeAnim(5, 0, 0);
    toTarget.setSub(mTargetPosition, mPosition);
    mVelocity = toTarget;
    mVelocity.setMul(mVelocity, 0.044444446f);
    mVelocity.y = 1.5f;
    mTimer.mDuration = 0xF;
    mTimer.mRate = 0.06666667f;
    mTimer.mTime = 0;
    mIsGravityOff = false;
}

void EnemyWirtBody::enterTame()
{
    sead::Vector3f toTarget;
    sead::Vector3f delta;
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(4, -1, 0);
    u32 time = mAttackCounter.mTime;
    if (time < mAttackCounter.mDuration) mAttackCounter.mTime = (s32)time + 1;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    mTargetPosition.x = playerPosition->x;
    mTargetPosition.y = playerPosition->y;
    mTargetPosition.z = playerPosition->z;
    delta.setSub(mTargetPosition, mPosition);
    toTarget = delta;
    mTargetRoundAngle = angleOf(toTarget);
}

void EnemyWirtBody::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Hide) return;
    mStateMachine.change(mLife <= 0 ? 0x14 : 5);
}

void EnemyWirtBody::executeToSecond()
{
    sead::Vector3f vector3;
    sead::Vector3f toRaised2;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f raisedOffset;
    sead::Vector3f toRaised;
    f32 x;
    f32 y;
    f32 z;
    mBossEvent.update();
    mIsGravityOff = false;
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else {
        if (getAnim() == 0) {
            changeAnim(4, -1, 0);
            return;
        }
        if (getAnim() == 4) {
            if (isAnimEnd()) {
                changeAnim(5, -1, 0);
                mTargetPosition = mStartPosition;
                vector2.setSub(mTargetPosition, mPosition);
                mVelocity = vector2;
                mVelocity.setMul(mVelocity, 0.033333335f);
                mVelocity.y = 1.5f;
            }
        } else if (getAnim() == 5) {
            f32 x22 = getAnimFrameMax();
            s32 framesLeft = toInt(x22 - getAnimFrame());
            approachIn(&mAngle, 0, framesLeft);
            s32 v10 = framesLeft;
            f32 x26 = mPosition.x;
            if (v10 <= 1) v10 = 1;
            s32 v11 = framesLeft;
            z = mPosition.z;
            f32 x27 = mTargetPosition.x - x26;
            f32 x28 = (f32)v10;
            if (v11 <= 1) v11 = 1;
            mVelocity.x = x26 + x27 * (1.0f / x28) - mPosition.x;
            f32 x29 = mVelocity.y;
            mVelocity.z = z + (mTargetPosition.z - z) * (1.0f / (f32)v11) - mPosition.z;
            if (x29 <= 0.0f) mIsGravityOff = true;
            if (isAnimEnd()) playAnim(0xA, -1, 0);
        } else if (getAnim() == 0xA) {
            mVelocity.y = 0.0f;
            mIsGravityOff = true;
            mTransformAnimator->mTracks->mSpeed = 1.0f;
            mTransformAnimator->update();
            mTransformAnimator->apply(mModel, 0);
            f32 x44 = sWirtRaisedModelOffset.x;
            y = sWirtRaisedModelOffset.y;
            f32 z2 = sWirtRaisedModelOffset.z;
            f32 x45 = getAnimFrameMax();
            f32 x46 = x45 - getAnimFrame();
            raisedOffset.x = x44;
            raisedOffset.y = y;
            raisedOffset.z = z2;
            s32 offsetFramesLeft = toInt(x46);
            if (offsetFramesLeft <= 1) offsetFramesLeft = 1;
            toRaised.setSub(raisedOffset, mCurrentModelOffset);
            vector = toRaised;
            toRaised2.setMul(vector, 1.0f / (f32)offsetFramesLeft);
            vector3 = toRaised2;
            mCurrentModelOffset.setAdd(mCurrentModelOffset, vector3);
            mModelOffset = mCurrentModelOffset;
            if (isAnimEnd()) playAnim(7, -1, 0);
        } else if (getAnim() != 7 || (mVelocity.y <= 0.0f && isOnGround())) {
            mStateMachine.change(cState_Ground);
        }
    }
}

// Three rings above each other: six places below, three in the middle, the rest on top. With few shields left the lower ring's places move on, unless keepsPlaces.
void EnemyWirtBody::updateShieldPositions(bool keepsPlaces)
{
    s32 b90[17];
    sead::Vector3f* r8;
    field<f32>(b90, 0x18) = 0.0f;
    field<f32>(b90, 0x1C) = 0.0f;
    for (s32 i = 0; i < 0xF; i++) {
        sead::Vector3f* shieldPosition = &mShieldPositions[safeIndex(i, 0xF)];
        shieldPosition->x = mPosition.x;
        shieldPosition->y = mPosition.y;
        shieldPosition->z = mPosition.z;
        f32 randomX = getRandom()->getF32() * 0.2f;
        f32 randomY = getRandom()->getF32() * 0.2f;
        s32 v = i;
        field<f32>(b90, 0x28) = getRandom()->getF32() * 0.2f;
        field<f32>(b90, 0x20) = randomX;
        field<f32>(b90, 0x24) = randomY;
        if ((u32)v >= 0xF) r8 = &mShieldOffsets[0];
        if ((u32)v < 0xF) r8 = &mShieldOffsets[i];
        ((sead::Vector3f*)b90)->setSub(*(sead::Vector3f*)((s32)b90 + 32), *r8);
        f32 x7 = field<f32>(b90, 0x0);
        f32 x8 = field<f32>(b90, 0x4);
        f32 x9 = field<f32>(b90, 0x8);
        f32 offsetDistance = __builtin_sqrtf(x7 * x7 + x8 * x8 + x9 * x9);
        if (!(offsetDistance <= 0.01f)) {
            f32 x11 = 1.0f / offsetDistance;
            field<f32>(b90, 0x0) = x7 * x11;
            field<f32>(b90, 0x4) = x8 * x11;
            field<f32>(b90, 0x8) = x9 * x11;
            r8->setMulAdd(0.01f, *(sead::Vector3f*)b90, *r8);
        } else {
            copy<3>(r8, (void*)((s32)b90 + 32));
        }
        sead::Vector3f* vector3f2 = &mShieldPositions[0];
        sead::Vector3f* vector3f3 = &mShieldOffsets[0];
        if ((u32)i < 0xF) {
            vector3f2 = &mShieldPositions[i];
            vector3f3 = &mShieldOffsets[i];
        }
        vector3f2->setAdd(*vector3f2, *vector3f3);
        if (i >= 6) {
            if (i >= 9) {
                sinCos((f32*)((s32)b90 + 0x1C), (f32*)((s32)b90 + 0x18), (i - 9) * sUpperRingAngleStep + mUpperRingAngle);
                f32 x23 = field<f32>(b90, 0x18) * 0.5f;
                sead::Vector3f* vector3f4 = &mShieldPositions[safeIndex(i, 0xF)];
                field<f32>(b90, 0x20) = field<f32>(b90, 0x1C) * 0.5f;
                field<f32>(b90, 0x24) = 0.0f;
                field<f32>(b90, 0x28) = x23;
                vector3f4->setAdd(*vector3f4, *(sead::Vector3f*)((s32)b90 + 32));
                sead::Vector3f* vector3f5 = &mShieldPositions[safeIndex(i, 0xF)];
                vector3f5->setAdd(*vector3f5, sUpperRingOffset);
            } else {
                sinCos((f32*)((s32)b90 + 0x1C), (f32*)((s32)b90 + 0x18), (i - 6) * sMiddleRingAngleStep + mMiddleRingAngle);
                f32 x36 = field<f32>(b90, 0x18);
                field<s32>(b90, 0x4) = field<s32>(b90, 0x1C);
                field<f32>(b90, 0x8) = 0.0f;
                sead::Vector3f* vector3f6 = &mShieldPositions[safeIndex(i, 0xF)];
                field<f32>(b90, 0xC) = x36;
                vector3f6->setAdd(*vector3f6, *(sead::Vector3f*)((s32)b90 + 4));
                sead::Vector3f* vector3f7 = &mShieldPositions[safeIndex(i, 0xF)];
                vector3f7->setAdd(*vector3f7, sMiddleRingOffset);
            }
        } else {
            s32 place = i;
            if (!keepsPlaces) {
                s32 shieldNum = mShieldNum;
                if (shieldNum <= 2) {
                    place = i + 2;
                } else if (shieldNum <= 4) {
                    place = i + 1;
                }
            }
            sinCos((f32*)((s32)b90 + 0x1C), (f32*)((s32)b90 + 0x18), sLowerRingAngleStep * place + mLowerRingAngle);
            f32 x49 = field<f32>(b90, 0x18) * 1.5f;
            sead::Vector3f* vector3f8 = &mShieldPositions[safeIndex(i, 0xF)];
            field<f32>(b90, 0x20) = field<f32>(b90, 0x1C) * 1.5f;
            field<f32>(b90, 0x24) = 0.0f;
            field<f32>(b90, 0x28) = x49;
            vector3f8->setAdd(*vector3f8, *(sead::Vector3f*)((s32)b90 + 32));
            sead::Vector3f* vector3f9 = &mShieldPositions[safeIndex(i, 0xF)];
            vector3f9->setAdd(*vector3f9, sLowerRingOffset);
        }
    }
}

// Lets one of the shields that are left attack, counted from the first.
void EnemyWirtBody::shootShield(s32 order)
{
    s32 livingNum = 0;
    s32 shield = livingNum;
    do {
        Actor* actor = sActorMgr->mTable.findById(mShieldIds[safeIndex(shield, 0xF)]);
        if (actor) {
            actor = sead::DynamicCast<EnemyWirtShield>(actor);
            Actor* actor2 = actor;
            if (actor2) {
                if (order == livingNum) {
                    ((EnemyWirtShield*)actor2)->shoot();
                    break;
                }
                livingNum++;
            }
        }
        shield++;
    } while (shield < 0xF);
}

void EnemyWirtBody::executeAppearPre()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_AppearMain);
}

void EnemyWirtBody::executeEventStop()
{
    if (mBossEvent.updateEntry()) mStateMachine.change(cState_Wait);
}

void EnemyWirtBody::enterRound()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f cross2;
    sead::Vector3f fromStart;
    sead::Vector3f toPlayer;
    sead::Vector3f cross;
    f32 x;
    s32 targetRoundAngle;
    toPlayer.setSub(mPosition, mStartPosition);
    f32 x5 = toPlayer.x;
    f32 y = toPlayer.y;
    f32 z = toPlayer.z;
    fromStart.x = x5;
    fromStart.y = y;
    fromStart.z = z;
    if (__builtin_sqrtf(x5 * x5 + z * z) < 0.001f) {
        targetRoundAngle = mTargetRoundAngle;
    } else {
        targetRoundAngle = angleOf(fromStart);
    }
    mRoundAngle = targetRoundAngle;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    cross.setSub(*sPlayerMgr->mPlayerPosition, mStartPosition);
    toPlayer2 = cross;
    crossProduct(&cross2, &toPlayer2, &fromStart);
    s32 increasesAngle = cross2.y >= 0.0f ? 1 : 0;
    mIncreasesRoundAngle = increasesAngle;
    if (increasesAngle == 0) {
        u32 randomStep = getRandom()->getU32(2);
        mTargetRoundAngle = (-randomStep << 0x1D) + mTargetRoundAngle + (s32)(s32)0xC0000000;
    } else {
        u32 randomStep2 = getRandom()->getU32(2);
        mTargetRoundAngle = (s32)((randomStep2 << 0x1D) + mTargetRoundAngle) + 0x40000000;
    }
    s32 roundedStep = (u32)(degToAngle(22.5f) + mTargetRoundAngle) >> 0x1D;
    mRoundSpeed = 0;
    mTargetRoundAngle = roundedStep << 0x1D;
    mTimer.mDuration = 2;
    mTimer.mRate = 0.5f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::executeLaserShot()
{
    f32 x;
    turnToPlayer();
    f32 x5 = mVelocity.x;
    f32 z = mVelocity.z;
    f32 speed = __builtin_sqrtf(x5 * x5 + z * z);
    f32 newSpeed = 0.0f;
    if (-speed > 0.01f) {
        newSpeed = speed + 0.01f;
    } else if (-speed < -0.01f) {
        newSpeed = speed - 0.01f;
    }
    f32 finalSpeed = newSpeed;
    if (newSpeed >= 0.001f) {
        mVelocity.normalize();
        mVelocity.setMul(mVelocity, finalSpeed);
    } else {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        u32 time2 = mAttackCounter.mTime;
        u32 duration = mAttackCounter.mDuration;
        if (time2 < duration) {
            time2 = (s32)time2 + 1;
            mAttackCounter.mTime = time2;
        }
        if (time2 < duration) {
            mStateMachine.change(cState_LaserShot);
            return;
        }
        if (isAnimEnd()) {
            u32 time3 = mLaserRoundCounter.mTime;
            u32 duration2 = mLaserRoundCounter.mDuration;
            if (time3 < duration2) {
                time3 = (s32)time3 + 1;
                mLaserRoundCounter.mTime = time3;
            }
            if (time3 < duration2) {
                mStateMachine.change(cState_LaserReady);
                return;
            }
            mStateMachine.change(cState_ToJump);
        }
    }
}

void EnemyWirtBody::updateWobble()
{
    s32 wobbleTimer = mWobbleTimer;
    if (wobbleTimer > 0) {
        mWobbleTimer = wobbleTimer - 1;
        f32 scale = 1.0f;
        if (wobbleTimer - 1 < 0x18 && wobbleTimer - 1 > 0) {
            s32 phase = ((s32)(wobbleTimer - ((s32)(wobbleTimer + ((u32)(wobbleTimer - 1 >> 0x1F) >> 0x1D)) - 1 & ~7)) - 1) * 0xFFFFFF << 5;
            f32* sine = &sSinCosTable[((u32)phase >> 0x18) * 4];
            scale = 1.0f + (*sine + sine[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        }
        mModelScale.x = scale;
        mModelScale.y = 1.0f / scale;
        mModelScale.z = scale;
    }
}

void EnemyWirtBody::executeAppearMain()
{
    if (isAnimFrame(20.0f)) mBossEvent.shakeCamera(2);
    if (isAnimFrame(20.0f)) mEnemyFlags |= 2;
    if (isAnimEnd()) mStateMachine.change(cState_AppearPost);
}

void EnemyWirtBody::executeAppearPost()
{
    u32 duration = mTimer.mDuration;
    u32 time = mTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mTimer.mTime = time;
    }
    if ((s32)time == 0x50) mAreEyelidsTurned = true;
    if (time < duration) return;
    mStateMachine.change(cState_EventStop);
}

void EnemyWirtBody::executeAttackShot()
{
    turnToPlayer();
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    s32 shieldNum = mShieldNum;
    if (shieldNum >= 2 && (s32)mTimer.mTime == 0x3C) {
        s32 order = (s32)(shieldNum + ((u32)shieldNum >> 0x1F)) >> 1;
        if (order < 1) {
            order = 1;
        } else if (order > 3) {
            order = 3;
        }
        shootShield(order);
    }
    if (mTimer.mTime >= mTimer.mDuration) mStateMachine.change(cState_AttackRecovery);
}

void EnemyWirtBody::executeAttackWait()
{
    s32 nextState;
    turnToPlayer();
    if (mShieldNum <= 0) {
        nextState = 7;
    } else {
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
            return;
        }
        nextState = 6;
    }
    mStateMachine.change(nextState);
}

void EnemyWirtBody::exitGround(s32 next)
{
    mCurrentModelOffset = sWirtRaisedModelOffset;
    f32 x = mCurrentModelOffset.x;
    f32 y = mCurrentModelOffset.y;
    mModelOffset.z = mCurrentModelOffset.z;
    mModelOffset.x = x;
    mModelOffset.y = y;
}

void EnemyWirtBody::enterGround()
{
    f32 x;
    Timer* timer;
    s32 v3;
    mLandVelocityY = mVelocity.y;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(8, 0, 0);
    if (!mIsSecondHalf) {
        timer = &mTimer;
        mTimer.mDuration = 0x1E;
        v3 = 0;
        timer->mRate = 0.033333335f;
    } else {
        timer = &mTimer;
        mTimer.mDuration = 0;
        v3 = 0;
        timer->mRate = 0.0f;
    }
    timer->mTime = v3;
    mCurrentModelOffset = sWirtRaisedModelOffset;
    mModelOffset = mCurrentModelOffset;
}

void EnemyWirtBody::enterToJump()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mAttackCounter.mDuration = 3;
    mAttackCounter.mRate = 0.33333334f;
    mAttackCounter.mTime = 0;
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::executeLaserReady()
{
    sead::Vector3f fromStart;
    s32 angleLeft;
    sead::Vector3f toTarget;
    f32 x;
    turnToPlayer();
    if (getAnim() == 1 && isAnimEnd()) changeAnim(2, 8, 0);
    angleLeft = mRoundAngle - mTargetRoundAngle;
    if ((u32)absAngle(&angleLeft) < 0x20000000) {
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mTimer.mTime = time;
        }
        if (time >= duration) {
            chase(&mRoundSpeed, 0, sLaserRoundDeceleration);
            chase(&mRoundAngle, mTargetRoundAngle, mRoundSpeed);
            goto L57;
        }
        if (!mIncreasesRoundAngle) {
            u32 randomStep = getRandom()->getU32(2);
            mTargetRoundAngle = (-randomStep << 0x1D) + mTargetRoundAngle + (s32)(s32)0xC0000000;
        } else {
            u32 randomStep2 = getRandom()->getU32(2);
            mTargetRoundAngle = (s32)((randomStep2 << 0x1D) + mTargetRoundAngle) + 0x40000000;
        }
    }
    chase(&mRoundSpeed, sLaserRoundSpeedMax, sLaserRoundAcceleration);
    chase(&mRoundAngle, mTargetRoundAngle, mRoundSpeed);
L57:;
    fromStart.setSub(mPosition, mStartPosition);
    f32 x15 = fromStart.x;
    f32 z = fromStart.z;
    f32 distance = __builtin_sqrtf(x15 * x15 + z * z);
    f32 newDistance = 3.0f;
    f32 distanceLeft = newDistance - distance;
    if (distanceLeft > 0.05f) {
        newDistance = distance + 0.05f;
    } else if (distanceLeft < -0.05f) {
        newDistance = distance - 0.05f;
    }
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = newDistance;
    rotateY(&mTargetPosition, mRoundAngle);
    mTargetPosition.setAdd(mTargetPosition, mStartPosition);
    toTarget.setSub(mTargetPosition, mPosition);
    mVelocity = toTarget;
    if (mRoundSpeed == 0) mStateMachine.change(cState_LaserShot);
}

void EnemyWirtBody::executeAttackReady()
{
    turnToPlayer();
    u32 duration = mTimer.mDuration;
    u32 time = mTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mTimer.mTime = time;
    }
    if (time >= duration) mStateMachine.change(cState_AttackShot);
}

void EnemyWirtBody::enterToLaser()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mLaserRoundCounter.mDuration = 3;
    mLaserRoundCounter.mRate = 0.33333334f;
    mLaserRoundCounter.mTime = 0;
}

void EnemyWirtBody::exitToSecond(s32 next)
{
    mCurrentModelOffset = sWirtRaisedModelOffset;
    f32 x = mCurrentModelOffset.x;
    f32 y = mCurrentModelOffset.y;
    mModelOffset.z = mCurrentModelOffset.z;
    mModelOffset.x = x;
    mModelOffset.y = y;
}

void EnemyWirtBody::enterReaction()
{

}

void EnemyWirtBody::enterToSecond()
{
    f32 x;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mToSecondCameraTarget;
    mBossEvent.start(-1, -1, false);
    s32 legMesh = mModel->findMesh("Leg_front");
    mModel->setMeshVisible(true, legMesh);
    mIsRaised = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mCurrentModelOffset = sWirtSunkenModelOffset;
    mModelOffset = mCurrentModelOffset;
    mIsGravityOff = false;
    CollisionShape* attackShape = mAttackShape;
    attackShape->mFlags &= ~0x100000;
    mLooksAtPlayer = false;
    mTimer.mDuration = 0x14;
    mTimer.mRate = 0.05f;
    mTimer.mTime = 0;
    mAreEyelidsTurned = false;
}

void EnemyWirtBody::exitAppearPre(s32 next)
{

}

void EnemyWirtBody::exitEventStop(s32 next)
{
    mEnemyFlags |= 0x8C;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyUraWirtBody) {
        mBossEvent.clearActorsActive(cActorId_EnemyWirtShield);
    } else {
        mBossEvent.clearActorsActive(cActorId_EnemyUraWirtShield);
    }
    BossEvent::startFight();
    mLooksAtPlayer = true;
}

void EnemyWirtBody::enterAppearPre()
{
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mAppearCameraTarget;
    mBossEvent.startEntry(-1, -1);
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyUraWirtBody) {
        mBossEvent.setActorsActive(cActorId_EnemyWirtShield);
    } else {
        mBossEvent.setActorsActive(cActorId_EnemyUraWirtShield);
    }
    mTimer.mDuration = 0x78;
    mTimer.mRate = 0.008333334f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::enterEventStop()
{
    changeAnim(0, -1, 0);
    mBossEvent.endEntry();
}

void EnemyWirtBody::enterLaserShot()
{
    sead::Matrix34f matrix;
    sead::Vector3f cross2;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f up;
    sead::Vector3f cross;
    s32 actorParam[177];
    s32 y;
    s32 z;
    f32 x;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    mLaserTarget.x = playerPosition->x;
    mLaserTarget.y = playerPosition->y;
    mLaserTarget.z = playerPosition->z;
    bool isScaled = sPlayerMgr->isPlayerScaled();
    if (!isScaled) {
        y = bits(mLaserTarget.y);
        z = bits(mLaserTarget.z);
        field<s32>(((ActorParam*)actorParam), 0x50) = bits(mLaserTarget.x);
        field<s32>(((ActorParam*)actorParam), 0x54) = y;
        field<s32>(((ActorParam*)actorParam), 0x58) = z;
        field<f32>(((ActorParam*)actorParam), 0x54) = flt(y) + 1.0f;
        s32 y2 = bits(mLaserTarget.y);
        s32 z2 = bits(mLaserTarget.z);
        field<s32>(((ActorParam*)actorParam), 0x38) = bits(mLaserTarget.x);
        field<s32>(((ActorParam*)actorParam), 0x3C) = y2;
        field<s32>(((ActorParam*)actorParam), 0x40) = z2;
        field<f32>(((ActorParam*)actorParam), 0x3C) = flt(y2) - 30.0f;
        copy<3>(&((ActorParam*)actorParam)->mFloatArg, (void*)&sead::Vector3f::zero);
        ((ActorParam*)actorParam)->mPosition.z = 0.0f;
        ((ActorParam*)actorParam)->mScale.z = flt(isScaled & (-0x10000) | (u16)-1);
        ((ActorParam*)actorParam)->mScale.x = 0.0f;
        ((ActorParam*)actorParam)->mScale.y = 0.0f;
        ((ActorParam*)actorParam)->mAngleY = 0;
        field<f32>(((ActorParam*)actorParam), 0x2C) = 0.0f;
        field<s32>(((ActorParam*)actorParam), 0x28) = (s32)&((ActorParam*)actorParam)->mRoom;
        ((ActorParam*)actorParam)->mFlagKinds[0] = 0;
        ((ActorParam*)actorParam)->mAngleZ = (s32)&((ActorParam*)actorParam)->mAppearFlagNum;
        ((ActorParam*)actorParam)->mFlagKinds[1] = 1;
        ((ActorParam*)actorParam)->mAngleX = 0x82;
        ((ActorParam*)actorParam)->mPosition.y = flt((s32)&((ActorParam*)actorParam)->mFloatArg);
        if (sCollisionMgr->checkLine((SweepQuery*)&((ActorParam*)actorParam)->mPosition.y, 0xFF)) mLaserTarget.y = field<f32>(((ActorParam*)actorParam), 0x3C) + flt(((ActorParam*)actorParam)->mPlacementType) + 0.01f;
    }
    mVelocity.z = 0.1f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    rotateY(&mVelocity, mAngle + (s32)(s32)0x80000000);
    if (getAnim() == 3) {
        playAnim(3, 2, 0);
    } else {
        playAnim(3, 8, 0);
    }
    mTimer.mDuration = 0xF;
    mTimer.mRate = 0.06666667f;
    mTimer.mTime = 0;
    if (sPlayerMgr) {
        ((ActorParam*)actorParam)->mAngleY = 0;
        ((ActorParam*)actorParam)->mAngleZ = 0;
        ((ActorParam*)actorParam)->mAngleX = 0;
        ((ActorParam*)actorParam)->mPlacementType = 0;
        ((ActorParam*)actorParam)->mParentId = 0;
        field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
        ((ActorParam*)actorParam)->reset();
        ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjWirtBeam);
        ((ActorParam*)actorParam)->mRoom = (u16)mRoom;
        ((ActorParam*)actorParam)->mPosition = mLaserTarget;
        s32 angle = mAngle;
        ((ActorParam*)actorParam)->mPlacementId = -1;
        ((ActorParam*)actorParam)->mAngleY = angle;
        ((ActorParam*)actorParam)->mParentId = mId;
        sActorMgr->requestSpawn(((ActorParam*)actorParam));
    }
    if (mLaserEffect.mEvent) {
        mLaserEffect.mEvent = NULL;
        mLaserEffect.mId = 0;
    }
    xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
    if (!effectUser) {
        mLaserEffect.mId = 0;
    } else {
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&((ActorParam*)actorParam)->mScale, effectUser, "Laser");
        copy<2>(&mLaserEffect, &((ActorParam*)actorParam)->mScale);
    }
    vector2.setSub(mLaserTarget, mJointCallback.mEyePosition);
    f32 y3 = vector2.y;
    f32 z3 = vector2.z;
    vector4.x = vector2.x;
    vector4.y = y3;
    vector4.z = z3;
    vector4.normalize();
    xlink::EventELink* event = mLaserEffect.mEvent;
    if (event && event->mId == mLaserEffect.mId) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        f32 upDot = vector4.x * 0.0f + vector4.y * 1.0f + vector4.z * 0.0f;
        if (!(upDot > 0.0f)) upDot = -upDot;
        if (upDot > 0.999f) {
            up.x = 1.0f;
            up.y = 0.0f;
        }
        crossProduct(&cross, &up, &vector4);
        vector3 = cross;
        vector3.normalize();
        crossProduct(&cross2, &vector4, &vector3);
        vector = cross2;
        vector.normalize();
        matrix.m[0][0] = vector3.x;
        matrix.m[1][0] = vector3.y;
        matrix.m[2][0] = vector3.z;
        matrix.m[0][1] = vector.x;
        matrix.m[1][1] = vector.y;
        matrix.m[2][1] = vector.z;
        matrix.m[0][2] = vector4.x;
        matrix.m[1][2] = vector4.y;
        matrix.m[2][2] = vector4.z;
        matrix.m[0][3] = mJointCallback.mEyePosition.x;
        matrix.m[1][3] = mJointCallback.mEyePosition.y;
        matrix.m[2][3] = mJointCallback.mEyePosition.z;
        mLaserEffect.mEvent->setMatrix(&matrix, 1.0f);
    }
}

void EnemyWirtBody::executeAttackRecovery()
{
    turnToPlayer();
    s32 i = 0;
    for (;;) {
        Actor* actor = sActorMgr->mTable.findById(mShieldIds[safeIndex(i, 0xF)]);
        if (actor) {
            actor = sead::DynamicCast<EnemyWirtShield>(actor);
            if (actor) {
                s8 shieldState = field<s8>(actor, 0x8C0);
                if (shieldState == 4 || shieldState == 5 || shieldState == 3) return;
            }
        }
        i++;
        if (i < 0xF) continue;
        break;
        return;
    }
    mStateMachine.change(cState_AttackWait);
}

void EnemyWirtBody::exitAppearMain(s32 next)
{

}

void EnemyWirtBody::exitAppearPost(s32 next)
{

}

void EnemyWirtBody::enterAppearMain()
{
    f32 x;
    mEnemyFlags |= 1;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(9, 0, 0);
    setAnimSpeed(1.0f);
}

void EnemyWirtBody::enterAppearPost()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mTimer.mDuration = 0xC8;
    mTimer.mRate = 0.005f;
    mTimer.mTime = 0;
    s32 legMesh = mModel->findMesh("Leg_front");
    mModel->setMeshVisible(false, legMesh);
}

void EnemyWirtBody::enterAttackShot()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mTimer.mDuration = 0x79;
    mTimer.mRate = 0.008264462f;
    mTimer.mTime = 0;
    s32 shieldNum = mShieldNum;
    s32 order = (s32)((s32)(shieldNum + ((u32)shieldNum >> 0x1F)) >> 1) - 1;
    if (order < 0) {
        order = 0;
    } else if (order > 2) {
        order = 2;
    }
    shootShield(order);
}

void EnemyWirtBody::enterAttackWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::enterLaserReady()
{
    sead::Vector3f toPlayer2;
    sead::Vector3f cross2;
    sead::Vector3f fromStart;
    sead::Vector3f toPlayer;
    sead::Vector3f cross;
    f32 y;
    f32 z;
    f32 x;
    s32 targetRoundAngle;
    s32 newRoundAngle;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(1, 8, 0);
    toPlayer.setSub(mPosition, mStartPosition);
    f32 x9 = toPlayer.x;
    y = toPlayer.y;
    z = toPlayer.z;
    fromStart.x = x9;
    fromStart.y = y;
    fromStart.z = z;
    if (__builtin_sqrtf(x9 * x9 + z * z) < 0.001f) {
        targetRoundAngle = mTargetRoundAngle;
    } else {
        targetRoundAngle = angleOf(fromStart);
    }
    mRoundAngle = targetRoundAngle;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    cross.setSub(*sPlayerMgr->mPlayerPosition, mStartPosition);
    toPlayer2 = cross;
    crossProduct(&cross2, &toPlayer2, &fromStart);
    s32 increasesAngle = cross2.y >= 0.0f ? 1 : 0;
    mIncreasesRoundAngle = increasesAngle;
    if (increasesAngle == 0) {
        u32 randomStep = getRandom()->getU32(2);
        newRoundAngle = (-randomStep << 0x1D) + mTargetRoundAngle + (s32)(s32)0xC0000000;
    } else {
        u32 randomStep2 = getRandom()->getU32(2);
        newRoundAngle = (s32)((randomStep2 << 0x1D) + mTargetRoundAngle) + 0x40000000;
    }
    mTargetRoundAngle = newRoundAngle;
    mAttackCounter.mDuration = 5;
    mAttackCounter.mRate = 0.2f;
    mAttackCounter.mTime = 0;
    mRoundSpeed = 0;
    mTimer.mDuration = 2;
    mTimer.mRate = 0.5f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::enterAttackReady()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
}

void EnemyWirtBody::enterAttackRecovery()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    changeAnim(0, -1, 0);
}

EnemyReactionKind EnemyWirtBody::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    sead::Vector3f fromHit;
    sead::Vector3f delta;
    f32 x;
    if (reaction != cRT_AttackBack) {
        EnemyReactionKind isVulnerable = (EnemyReactionKind)mIsVulnerable;
        if (isVulnerable != cRT_None) {
            isVulnerable = reaction;
            if (mLife <= 0) {
                showHit(mHit, 0xC, 1, 1);
                mWobbleTimer = 0x18;
                mKnockBackVelocity.x = 0.0f;
                mKnockBackVelocity.y = 0.0f;
                mKnockBackVelocity.z = 0.0f;
                return cRT_None;
            }
            s32 kind = (u8)isVulnerable;
            if (kind == 0x1E || (u32)(kind - 0xE) <= 3 || isVulnerable == cRT_DrinkPurple) {
                showHit(mHit, 0xC, 1, 1);
                mWobbleTimer = 0x18;
                mKnockBackVelocity.x = 0.0f;
                mKnockBackVelocity.y = 0.0f;
                mKnockBackVelocity.z = 0.1f;
                delta.setSub(mPosition, damage->mPosition);
                fromHit = delta;
                rotateY(&mKnockBackVelocity, angleOf(fromHit));
                return cRT_None;
            }
            mStatus |= 128;
        }
        return isVulnerable;
    }
    return cRT_None;
}

void EnemyWirtBody::startDie()
{
    mStateMachine.change(cState_Die);
}

void EnemyWirtBody::calc()
{
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    s32 pulseKind;
    vector.setAdd(mPosition, sWirtAppearCameraOffset);
    mAppearCameraTarget = vector;
    vector2.setAdd(mPosition, sWirtToSecondCameraOffset);
    mToSecondCameraTarget = vector2;
    vector3.setAdd(mPosition, sWirtDieCameraOffset);
    mDieCameraTarget = vector3;
    Animator* waterAnimator = mWaterAnimator;
    if (waterAnimator) {
        waterAnimator->update();
        mWaterAnimator->apply(mModel, 0);
    }
    if ((mEnemyFlags & 128) != 0) {
        bool hitsSword = checkHitInRoom(mBodyShape, NULL, 0x200, NULL, NULL);
        if (hitsSword) sPlayerMgr->startSwordRecoil(&mPosition, false, 0.6f);
        bool hitsHammer = checkHitInRoom(mBodyShape, NULL, 0x400, NULL, NULL);
        if (hitsHammer) sPlayerMgr->startHammerRecoil(&mPosition, 0.6f);
    }
    s32 angle = mAngle;
    mShieldAngle = angle;
    mLowerRingAngle = angle + sLowerRingAngleOffset;
    mMiddleRingAngle = mShieldAngle + sMiddleRingAngleOffset;
    mUpperRingAngle = mShieldAngle + sUpperRingAngleOffset;
    updateShieldPositions(false);
    bool v15 = updateDamage();
    if (v15) {
        s8 state = mStateMachine.mState;
        if (state != 0x13 && state != 0x14 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        s8 state2 = mStateMachine.mState;
        if (state2 != 0 && state2 != 0x14 && !mIsGravityOff) applyGravity(&mVelocity.y, state2 != 0xE && state2 != 2 && !mIsRaised ? 1 : 0, 0.1f);
        bool v24 = isOnGround();
        if (v24 && mVelocity.y <= 0.0f) mVelocity.y = getGroundVelocityY();
        f32 x56 = mKnockBackVelocity.x;
        f32 z = mKnockBackVelocity.z;
        f32 knockBackSpeed = __builtin_sqrtf(x56 * x56 + z * z);
        if (knockBackSpeed >= 0.001f) {
            f32 newSpeed = 0.0f;
            if (-knockBackSpeed > 0.01f) {
                newSpeed = knockBackSpeed + 0.01f;
            } else if (-knockBackSpeed < -0.01f) {
                newSpeed = knockBackSpeed - 0.01f;
            }
            f32 finalSpeed = newSpeed;
            if (newSpeed >= 0.001f) {
                mKnockBackVelocity.normalize();
                mKnockBackVelocity.setMul(mKnockBackVelocity, finalSpeed);
            } else {
                mKnockBackVelocity.x = 0.0f;
                mKnockBackVelocity.y = 0.0f;
                mKnockBackVelocity.z = 0.0f;
            }
            mPosition.setAdd(mPosition, mKnockBackVelocity);
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        updateEye();
        updateWobble();
        s8 state3 = mStateMachine.mState;
        if (state3 != 7 && state3 != 0xF) {
            if (!mIsRaised) {
                mCurrentModelOffset = sWirtSunkenModelOffset;
            } else {
                mCurrentModelOffset = sWirtRaisedModelOffset;
            }
            mModelOffset = mCurrentModelOffset;
        }
        if (!mIsVulnerable) {
            vector4.setAdd(mStartAttackOffset, sWirtHitOffset);
            mAttackOffset = vector4;
            vector5.setAdd(mStartAttackOffset, sWirtHitOffset);
            mBodyOffset = vector5;
        } else {
            vector6.setAdd(mStartAttackOffset, sWirtHitOffsetSecond);
            mAttackOffset = vector6;
            vector7.setAdd(mStartAttackOffset, sWirtHitOffsetSecond);
            mBodyOffset = vector7;
            setExtraSphere(&sWirtExtraSphereOffset, 0, 1.0f);
        }
        if (mRootShadow) {
            y = mJointCallback.mRootPosition.y;
            f32 z2 = mJointCallback.mRootPosition.z;
            vector8.x = mJointCallback.mRootPosition.x;
            vector8.y = y;
            vector8.z = z2;
            vector8.y = y - mCurrentModelOffset.y;
            vector8.setAdd(vector8, sWirtRootShadowOffset);
            mRootShadow->setPosition(&vector8);
        }
        if (!mIsSecondHalf) {
            changeHitAttr(mDefaultHitAttr);
        } else {
            changeHitAttr(mSecondHitAttr);
        }
        f32 lifeRate3 = getLifeRate();
        if (lifeRate3 > 0.2f) {
            if (lifeRate3 > 0.4f) return;
            pulseKind = 1;
            if (mLife > 0) goto L162;
        } else {
            pulseKind = 2;
            if (mLife > 0) goto L162;
        }
        pulseKind = 0;
    L162:;
        mPulseKind = pulseKind;
    }
}

void EnemyWirtBody::updateEye()
{
    s32 eyeAngle;
    f32 newRate;
    if (sPlayerMgr) {
        s32 eyeAngle2_ = 0;
        if (mLooksAtPlayer) eyeAngle2_ = getAngleToPlayer();
        eyeAngle = eyeAngle2_ - mAngle;
        if ((u32)absAngle(&eyeAngle) >= 0x40000000) eyeAngle = (s32)(s32)0x80000000 - eyeAngle;
        s32 eyeAngle2 = eyeAngle;
        if (!mIsVulnerable) {
            chase(&mEyeAngle, eyeAngle2, sEyeTurnSpeed);
        } else {
            chase(&mEyeAngle, eyeAngle2, sEyeTurnSpeedSecond);
        }
        s32 sEyeAngleMax2 = sEyeAngleMax;
        clampAngle(&mEyeAngle, -sEyeAngleMax2, sEyeAngleMax2);
        f32 materialAnimFrameMax3 = getMaterialAnimFrameMax();
        setMaterialAnimFrame(materialAnimFrameMax3 * (0.5f - (f32)mEyeAngle / (f32)sEyeAngleMax * 0.5f));
        if (!mAreEyelidsTurned) {
            f32 eyelidRate = mEyelidRate;
            if (-eyelidRate > 0.33333334f) {
                newRate = eyelidRate + 0.33333334f;
            } else {
                if (!(-eyelidRate < -0.33333334f)) {
                    mEyelidRate = 0.0f;
                    goto L4C;
                }
                newRate = eyelidRate - 0.33333334f;
            }
        } else {
            f32 eyelidRate2 = mEyelidRate;
            f32 rateLeft = 1.0f - eyelidRate2;
            if (rateLeft > 0.125f) {
                newRate = eyelidRate2 + 0.125f;
            } else {
                if (!(rateLeft < -0.125f)) {
                    mEyelidRate = 1.0f;
                    goto L4C;
                }
                newRate = eyelidRate2 - 0.125f;
            }
        }
        mEyelidRate = newRate;
    L4C:;
        f32 eyelidRate3 = mEyelidRate;
        s32 upperAngle = toInt((f32)sUpperEyelidAngle * eyelidRate3);
        mUpperEyelidAngle = upperAngle;
        s32 sLowerEyelidAngle2 = sLowerEyelidAngle;
        mJointCallback.mUpperEyelidAngle = upperAngle;
        s32 lowerAngle = toInt((f32)sLowerEyelidAngle2 * eyelidRate3);
        mLowerEyelidAngle = lowerAngle;
        mJointCallback.mLowerEyelidAngle = lowerAngle;
    }
}

void EnemyWirtBody::executeDie()
{
    Animator* dieAnimator = mDieAnimator;
    if (dieAnimator) {
        dieAnimator->update();
        mDieAnimator->apply(mModel, 0);
    }
    s32 anim = getAnim();
    if (anim == 0xB && isAnimEnd()) changeAnim(0xC, -1, 0);
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer < 0x14) approachIn(&mAngle, 0, toInt((f32)(s32)(0x14 - timer)));
    bool v8 = mBossEvent.updateDie();
    s32 enemyFlags = mEnemyFlags;
    s32 v10 = mBossEvent.mExplosionTimer.mTime < mBossEvent.mExplosionTimer.mDuration ? enemyFlags | 3 : enemyFlags & ~3;
    mEnemyFlags = v10;
    if (v8) mEnemyFlags = v10 | 0x2000;
}

void EnemyWirtBody::executeHide()
{
    if (mFlagNums[0] == 0 || isFlagOn(0)) mStateMachine.change(cState_AppearPre);
}

void EnemyWirtBody::executeJump()
{
    f32 y = mVelocity.y;
    mIsGravityOff = false;
    if (y <= 0.0f) {
        u32 time = mTimer.mTime;
        u32 duration = mTimer.mDuration;
        s32 v = duration - time;
        s32 v2 = v > 1 ? v : 1;
        if (v <= 1) v = 1;
        f32 x = mVelocity.x;
        mVelocity.x = x + (0.0f - x) * (1.0f / (f32)v2);
        f32 z = mVelocity.z;
        mVelocity.z = z + (0.0f - z) * (1.0f / (f32)v);
        if (time < duration) {
            mTimer.mTime = (s32)time + 1;
            changeAnim(6, 8, 0);
            mVelocity.y = 0.0f;
            mIsGravityOff = true;
        } else {
            changeAnim(7, -1, 0);
        }
    }
    if (mVelocity.y <= 0.0f && isOnGround()) mStateMachine.change(cState_Ground);
}

void EnemyWirtBody::executeTame()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    vector.setSub(mTargetPosition, mPosition);
    vector2 = vector;
    s32 v2 = angleOf(vector2);
    f32 x8 = getAnimFrameMax();
    approachIn(&mAngle, v2, toInt(x8 - getAnimFrame()));
    if (isAnimEnd()) mStateMachine.change(cState_Jump);
}

void EnemyWirtBody::executeWait()
{
    if (mShieldNum > 0) {
        u32 time = mTimer.mTime;
        if (time >= mTimer.mDuration) {
            mStateMachine.change(cState_Round);
            return;
        }
        mTimer.mTime = (s32)time + 1;
    } else {
        if (!mIsSecondHalf) {
            mStateMachine.change(cState_ToSecond);
            return;
        }
        mLooksAtPlayer = true;
        mIsSecondHalf = true;
        mStateMachine.change(cState_ToJump);
    }
}

// The callback then says how the joint lies.
static void findCallbackJoint(s32* outJoint, ActorModel* model, const char* name)
{
    s32 joint = model->findJoint(name);
    if (joint == 0xFFFF) return;
    *outJoint = joint;
    model->mSkeletonState->mTransforms[joint].mFlags |= 0x10;
}

// As AnimRequest's constructor does it for the first animation, with ten frames of blending.
static void playFirst(Animator* animator)
{
    AnimRequest request;
    request.mTrackNumMax = 3;
    request.mTracks = request.mTrackBuffer;
    request.mBlendFrames = 10;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    AnimRequestTrack& track = request.mTracks[0];
    track.mAnim = 0;
    track.mStartFrame = 0.0f;
    track.mSpeed = 1.0f;
    track.mEndFrame = -1.0f;
    track.mWeight = 1.0f;
    track.mLoops = -1;
    animator->play(&request);
}

static Animator* makeAnimator(ActorProfile* profile, ActorModel* model, const char* name)
{
    Animator* animator = new Animator(1, sEmptyString, 1);
    animator->loadResource(0, name, profile->mModelResources[0]);
    animator->bind(0, model);
    animator->createBuffers(-1, -1, NULL);
    playFirst(animator);
    return animator;
}

// ActorParam's constructor, which the game has inside here.
static void construct(ActorParam* param)
{
    param->mAngleX = 0;
    param->mAngleY = 0;
    param->mAngleZ = 0;
    param->mPlacementType = 0;
    param->mParentId = 0;
    (s32&)param->unk2C0 = 0;
    param->reset();
}

EnemyWirtBody::EnemyWirtBody(ActorParam* param)
    : EnemyBase(param, &sEnemyWirtBodyParam),
      mOwnHitDelegate(this, &EnemyWirtBody::onHit),
      mBossEvent(this, true, &EnemyWirtBody::startDie),
      mTimer(0xFFFF),
      mAttackCounter(0xFFFF),
      mLaserRoundCounter(0xFFFF),
      unkA94(0xFFFF)
{
    mAnimHeap.mHeap = NULL;
    for (s32 i = 0; i < 15; ++i) mShieldIds[i] = 0;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mRootJoint = -1;
    mJointCallback.mEyeJoint = -1;
    mJointCallback.mUpperEyelidJoint = -1;
    mJointCallback.mLowerEyelidJoint = -1;
    mJointCallback.mUpperEyelidAngle = 0;
    mJointCallback.mLowerEyelidAngle = 0;
    mSecondHitAttr = NULL;
    mTransformAnimator = NULL;
    mDieAnimator = NULL;
    mWaterAnimator = NULL;
    mRootShadow = NULL;
    mTargetRoundAngle = 0;
    mRoundAngle = 0;
    mRoundSpeed = 0;
    mTurnSpeed = 0;
    (s32&)unkAC4 = 0;
    mShieldAngle = 0;
    mLowerRingAngle = 0;
    mMiddleRingAngle = 0;
    mUpperRingAngle = 0;
    (s32&)unkAD8 = 0;
    mEyeAngle = 0;
    mUpperEyelidAngle = 0;
    mLowerEyelidAngle = 0;
    mEyelidRate = 0.0f;
    mShieldNum = 0;
    mCurrentModelOffset.x = 0.0f;
    mCurrentModelOffset.y = 0.0f;
    mCurrentModelOffset.z = 0.0f;
    mLaserEffect.mEvent = NULL;
    mWobbleTimer = 0;
    mIncreasesRoundAngle = false;
    mIsGravityOff = false;
    mIsRaised = false;
    unkD07[0] = 0;
    mLooksAtPlayer = false;
    mIsVulnerable = false;
    mIsSecondHalf = false;
    mAreEyelidsTurned = false;

    sead::Vector3f cameraTarget;
    cameraTarget.setAdd(mPosition, sWirtAppearCameraOffset);
    mAppearCameraTarget = cameraTarget;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mAppearCameraTarget;

    if (mModel != NULL) mModel->mBoundRadius = 20.0f;
    if (mProfile != NULL && mProfile->mShapeTable.hasShadow(0) && mProfile->mShapeTable.getShadow(0) != NULL) {
        mRootShadow = createShadow(0);
        if (mRootShadow != NULL) mParts.addShadow(mRootShadow);
    }
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    mAnimHeap.create(false);

    findCallbackJoint(&mJointCallback.mRootJoint, mModel, "skl_root");
    findCallbackJoint(&mJointCallback.mEyeJoint, mModel, "eye");
    findCallbackJoint(&mJointCallback.mUpperEyelidJoint, mModel, "eyelid_up");
    findCallbackJoint(&mJointCallback.mLowerEyelidJoint, mModel, "eyelid_down");
    mEyeAngle = 0;
    mUpperEyelidAngle = 0;
    mLowerEyelidAngle = 0;
    mJointCallback.mUpperEyelidAngle = 0;
    mJointCallback.mLowerEyelidAngle = 0;
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    mCurrentModelOffset = sWirtSunkenModelOffset;
    mModelOffset = mCurrentModelOffset;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    createAnim(13);
    for (s32 i = 0; i < 13; ++i) addAnim(i, sEnemyWirtBodyAnimNames[i]);
    startAnim();
    playAnim(0, -1, 0);
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyWirtBodyMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    setMaterialAnimFrame(getMaterialAnimFrameMax() * 0.5f);

    mTransformAnimator = makeAnimator(mProfile, mModel, "transform");
    mTransformAnimator->mTracks->mSpeed = 0.0f;
    mDieAnimator = makeAnimator(mProfile, mModel, "end_st");
    mDieAnimator->mTracks->mSpeed = 0.0f;
    mWaterAnimator = makeAnimator(mProfile, mModel, "water");
    for (s32 i = 0; i < 15; ++i) mShieldSlots[i] = -1;
    updateModel(NULL, 0);

    mRoundAngle = 0x80000000;
    mTargetRoundAngle = 0x80000000;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mTargetPosition.setAdd(mTargetPosition, mStartPosition);
    mPosition = mTargetPosition;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mKnockBackVelocity.x = 0.0f;
    mKnockBackVelocity.y = 0.0f;
    mKnockBackVelocity.z = 0.0f;
    mStartAttackOffset = mAttackOffset;
    sead::Vector3f hitOffset;
    hitOffset.setAdd(mStartAttackOffset, sWirtHitOffset);
    mAttackOffset = hitOffset;
    mAttackShape->mFlags |= 0x8000;
    mAttackShape->mFlags |= 0x100000;

    if (getActorId() == cActorId_EnemyWirtBody) {
        u8 color[] = { 255, 80, 85, 200 };
        setPulseColor((PulseColor*)color);
    }
    setPulseFrames(10, 20, 40);
    setFastPulseFrames(10, 15, 5);

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 21;
    mStateMachine.initialize(this, 21);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyWirtBody::enterHide, &EnemyWirtBody::executeHide, &EnemyWirtBody::exitHide);
    mStateMachine.registerState(cState_AppearPre, "cState_AppearPre", &EnemyWirtBody::enterAppearPre, &EnemyWirtBody::executeAppearPre, &EnemyWirtBody::exitAppearPre);
    mStateMachine.registerState(cState_AppearMain, "cState_AppearMain", &EnemyWirtBody::enterAppearMain, &EnemyWirtBody::executeAppearMain, &EnemyWirtBody::exitAppearMain);
    mStateMachine.registerState(cState_AppearPost, "cState_AppearPost", &EnemyWirtBody::enterAppearPost, &EnemyWirtBody::executeAppearPost, &EnemyWirtBody::exitAppearPost);
    mStateMachine.registerState(cState_EventStop, "cState_EventStop", &EnemyWirtBody::enterEventStop, &EnemyWirtBody::executeEventStop, &EnemyWirtBody::exitEventStop);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyWirtBody::enterWait, &EnemyWirtBody::executeWait, NULL);
    mStateMachine.registerState(cState_Round, "cState_Round", &EnemyWirtBody::enterRound, &EnemyWirtBody::executeRound, NULL);
    mStateMachine.registerState(cState_ToSecond, "cState_ToSecond", &EnemyWirtBody::enterToSecond, &EnemyWirtBody::executeToSecond, &EnemyWirtBody::exitToSecond);
    mStateMachine.registerState(cState_AttackReady, "cState_AttackReady", &EnemyWirtBody::enterAttackReady, &EnemyWirtBody::executeAttackReady, NULL);
    mStateMachine.registerState(cState_AttackShot, "cState_AttackShot", &EnemyWirtBody::enterAttackShot, &EnemyWirtBody::executeAttackShot, NULL);
    mStateMachine.registerState(cState_AttackRecovery, "cState_AttackRecovery", &EnemyWirtBody::enterAttackRecovery, &EnemyWirtBody::executeAttackRecovery, NULL);
    mStateMachine.registerState(cState_AttackWait, "cState_AttackWait", &EnemyWirtBody::enterAttackWait, &EnemyWirtBody::executeAttackWait, NULL);
    mStateMachine.registerState(cState_ToJump, "cState_ToJump", &EnemyWirtBody::enterToJump, &EnemyWirtBody::executeToJump, NULL);
    mStateMachine.registerState(cState_Tame, "cState_Tame", &EnemyWirtBody::enterTame, &EnemyWirtBody::executeTame, NULL);
    mStateMachine.registerState(cState_Jump, "cState_Jump", &EnemyWirtBody::enterJump, &EnemyWirtBody::executeJump, &EnemyWirtBody::exitJump);
    mStateMachine.registerState(cState_Ground, "cState_Ground", &EnemyWirtBody::enterGround, &EnemyWirtBody::executeGround, &EnemyWirtBody::exitGround);
    mStateMachine.registerState(cState_ToLaser, "cState_ToLaser", &EnemyWirtBody::enterToLaser, &EnemyWirtBody::executeToLaser, NULL);
    mStateMachine.registerState(cState_LaserReady, "cState_LaserReady", &EnemyWirtBody::enterLaserReady, &EnemyWirtBody::executeLaserReady, NULL);
    mStateMachine.registerState(cState_LaserShot, "cState_LaserShot", &EnemyWirtBody::enterLaserShot, &EnemyWirtBody::executeLaserShot, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyWirtBody::enterReaction, &EnemyWirtBody::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyWirtBody::enterDie, &EnemyWirtBody::executeDie, NULL);
    mStateMachine.change(cState_Hide);

    mEnemyFlags |= 0x68000;
    disablePush();
    mEnemyFlags &= ~0x1000000;
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    mSecondHitAttr = getHitAttr(1);

    for (s32 i = 0; i < 15; ++i) {
        mShieldOffsets[i].x = 0.0f;
        mShieldOffsets[i].y = 0.0f;
        mShieldOffsets[i].z = 0.0f;
    }
    mShieldAngle = mAngle;
    mLowerRingAngle = mShieldAngle + sLowerRingAngleOffset;
    mMiddleRingAngle = mShieldAngle + sMiddleRingAngleOffset;
    mUpperRingAngle = mShieldAngle + sUpperRingAngleOffset;
    updateShieldPositions(true);
    for (s32 i = 0; i < 10; ++i) {
        u32 memory[sizeof(ActorParam) / 4];
        ActorParam& shieldParam = *(ActorParam*)memory;
        construct(&shieldParam);
        shieldParam.reset();
        shieldParam.mPosition = mPosition;
        shieldParam.mAngleY = mAngle;
        bool isUra = getActorId() == cActorId_EnemyUraWirtBody;
        shieldParam.mProfile = ActorProfile::get(isUra ? cActorId_EnemyUraWirtShield : cActorId_EnemyWirtShield);
        shieldParam.mFlagKinds[0] = param->mFlagKinds[0];
        shieldParam.mFlagNums[0] = param->mFlagNums[0];
        shieldParam.mFlagKinds[1] = param->mFlagKinds[1];
        shieldParam.mFlagNums[1] = param->mFlagNums[1];
        shieldParam.mPlacementId = -1;
        shieldParam.mArgs[0] = param->mArgs[0];
        shieldParam.mArgs[1] = i;
        shieldParam.mParentId = mId;
        shieldParam.mRoom = mRoom;
        sActorMgr->requestSpawn(&shieldParam);
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
}

EnemyWirtBody::~EnemyWirtBody()
{

}

// Only one that waits at its place can start.
bool EnemyWirtShield::shoot()
{
    if ((u8)mStateMachine.mState != cState_Wait) return false;
    mStateMachine.change(cState_ShotReady);
    return true;
}
