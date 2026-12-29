#include "Actor/Boss/EnemyDeguRockStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/AttackCollider.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

extern s32 data_0070A78C;
extern s32 sEnemyDeguRockSideAngles[2];

void EnemyDeguRock::exitToDive(s32 next)
{
    mEnemyFlags |= 16;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelOffset.y = -2.5f;
    mPosition.y = -6.0f;
}

void EnemyDeguRock::executeFaintAfter()
{
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyDeguRock::executeHeadAttack()
{
    s32 b48[11];
    s32 effectId;
    if (mStep == 0) {
        chaseRate(&mHeadAttackAngle, mHeadAttackTargetAngle, 0x2D82D8, 0x7FFFFFFF, 0.5f);
        mJointCallback.mHeadYaw = mHeadAttackAngle - mAngle;
        if (mStep == 0) {
            new (b48) LineHit();
            if (checkWall(mHeadAttackAngle, (LineHit*)b48, NULL)) {
                Actor* actor = sActorMgr->mTable.findById(field<s32>(b48, 0x1C));
                if (actor) {
                    s32 actorId = actor->getActorId();
                    if (actorId == cActorId_MojLavaUp) {
                        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
                        xlink::EventELink* eventELink = NULL;
                        if (!effectUser) {
                            effectId = 0;
                        } else {
                            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b48 + 32), effectUser, "Hit");
                            eventELink = (xlink::EventELink*)field<s32>(b48, 0x20);
                            effectId = field<s32>(b48, 0x24);
                        }
                        if (eventELink && eventELink->mId == effectId) eventELink->setPosition((sead::Vector3f*)b48);
                        meltLavaUp(field<s32>(b48, 0x1C));
                        sCameraMgr->shake(1);
                        mStateMachine.change(cState_PrepareFaint);
                    }
                }
                mStep = 2;
                mHeadAttackReach = mNeckStretch;
            }
        }
    }
    u8 step = mStep;
    if (step == 0) {
        field<u8>(b48, 0x4) = 1;
        s32 endFrame = toUInt(getAnimFrameMax());
        s32 frame = toInt(getAnimFrame());
        field<s32>(b48, 0x0) = (s32)b48 + 4;
        f32 stretch = calcNeckStretch(frame, 0x1E, endFrame, (bool*)field<s32>(b48, 0x0));
        mTargetNeckStretch = stretch;
        mNeckStretch = stretch;
        if (field<u8>(b48, 0x4) != 0) {
            if (!mWavesNeck) return;
            mTargetWaveSize = 0x71C71C0;
            goto LA0;
        }
        mHeadAttackReach = stretch;
        mStep = 1;
    } else {
        if (step == 1) {
            s32 endFrame2 = toUInt(getAnimFrameMax());
            s32 frame2 = toInt(getAnimFrame());
            field<s32>(b48, 0x0) = 0;
            f32 stretchRate = calcNeckStretch(frame2, 0x1E, endFrame2, (bool*)field<s32>(b48, 0x0));
            f32 stretch2 = stretchRate * mHeadAttackReach;
            mTargetNeckStretch = stretch2;
            mNeckStretch = stretch2;
            if (isAnimEnd()) {
                mTargetNeckStretch = 0.0f;
                mNeckStretch = 0.0f;
                if (mHeadAttacksLeft <= 0) {
                    mStateMachine.change(cState_HeadAttackAfter);
                    return;
                }
                mStateMachine.change(cState_PrepareHeadAttack);
                return;
            }
        } else if (getAnimFrame() >= 30.0f) {
            mStep = 1;
        }
        mTargetWaveSize = 0;
    }
    if (mWavesNeck) goto LA0;
    return;
LA0:;
    mTargetWavePhase += 0xAAAAAA0;
}

void EnemyDeguRock::enterToDive()
{
    f32 x;
    mCameraStartAngle = 0;
    mCameraAngleOffset = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mCameraDelegate;
    mEvent.start(-1, -1, false);
    mEvent.setActorsActive(cActorId_584);
    for (s32 i = 0; mLinkCount > i; i++) {
        s16 placementId = mLinks[i * 3];
        if (placementId > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
            if (actorBase) actorBase->mFlags |= 2;
        }
    }
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x5 = at->x;
    f32 y = at->y;
    mCameraAt.z = at->z;
    mCameraAt.x = x5;
    mCameraAt.y = y;
    mEnemyFlags &= ~16;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(7, 6, 0);
}

void EnemyDeguRock::updateEventCamera(CameraParam* param, sead::Vector3f* at)
{
    if (!param || !at) return;
    if (mCameraStartAngle == 0) mCameraStartAngle = param->mAngleX;
    *at = mShakenCameraAt;
    param->mAngleX = mCameraAngleOffset + mCameraStartAngle;
}

void EnemyDeguRock::executeJumpToUpper()
{
    s32 b60[12];
    f32 x;
    f32 z;
    f32 y;
    u32 time2;
    bool isLandFrame;
    bool isEnd;
    f32 z2;
    u32 time3;
    u32 time;
    setPlayerLook(2, 20.0f);
    switch (mStep) {
    case 0:
        mStep = 1;
        mPosition.y += 0.7f;
        mRiseTimer.mDuration = 0x28;
        mRiseTimer.mRate = 0.025f;
        mRiseTimer.mTime = 0;
        playAnim(8, 0, 0);
        goto L10D;
    case 1:
        ((sead::Vector3f*)((s32)b60 + 0x14))->setSub(*Actor::getPlayerPosition(), mPosition);
        copy<3>(b60, (void*)((s32)b60 + 0x14));
        approach(&mAngle, angleOf(*(sead::Vector3f*)b60), 0.1f);
        time = mRiseTimer.mTime;
        if (time < mRiseTimer.mDuration) {
            mPosition.y += 0.95f;
            mRiseTimer.mTime = (s32)time + 1;
        } else {
            mVelocity.y = 0.95f;
            mStep = 2;
        }
        break;
    case 2:
        applyGravity(&mVelocity.y, false, getGravity());
        if (mVelocity.y < 0.0f) {
            mVelocity.y = 0.0f;
            mAirTimer.mDuration = 0x8C;
            mAirTimer.mRate = 0.007142857f;
            mAirTimer.mTime = 0;
            mStep = 3;
        }
        break;
    case 3:
        approach(&mAngle, 0, 0.1f);
        setFlag(0, true);
        if (mAirTimer.mTime >= mAirTimer.mDuration) {
            mStep = 4;
            mModelScale.x = 1.0f;
            mModelScale.y = 1.0f;
            mModelScale.z = 1.0f;
            playAnim(9, 0, 0);
            z = mPosition.z;
            mPrevPosition.x = mPosition.x;
            mPrevPosition.y = 5.0f;
            mPrevPosition.z = z;
            mPosition.y = 5.0f;
            mAngle = 0;
            mModelOffset.y = 0.0f;
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            f32 dx = playerPosition->x - mStartPosition.x;
            f32 dz = playerPosition->z - mStartPosition.z;
            if (__builtin_sqrtf(dx * dx + dz * dz) < 6.0f) {
                ((sead::Vector3f*)((s32)b60 + 32))->setSub(mStartPosition, *Actor::getPlayerPosition());
                s32 v10 = field<s32>(b60, 0x28);
                field<s32>(b60, 0x14) = field<s32>(b60, 0x20);
                field<s32>(b60, 0x1C) = v10;
                field<f32>(b60, 0x18) = 0.0f;
                ((sead::Vector3f*)((s32)b60 + 0x14))->normalize();
                ((sead::Vector3f*)((s32)b60 + 32))->setMul(*(sead::Vector3f*)((s32)b60 + 0x14), 4.0f);
                copy<3>(b60, (void*)((s32)b60 + 32));
                ((sead::Vector3f*)((s32)b60 + 32))->setAdd(mStartPosition, *(sead::Vector3f*)b60);
                f32 newX = field<f32>(b60, 0x20);
                f32 newZ = field<f32>(b60, 0x28);
                y = mPosition.y;
                mPrevPosition.x = newX;
                mPrevPosition.y = y;
                mPrevPosition.z = newZ;
                mPosition.x = newX;
                mPosition.y = y;
                mPosition.z = newZ;
            }
        }
        time2 = mAirTimer.mTime;
        if (time2 < mAirTimer.mDuration) mAirTimer.mTime = (s32)time2 + 1;
        break;
    case 4:
        approach(&mCameraAngleOffset, 0, 0.05f);
        isLandFrame = isAnimFrame(40.0f);
        if (isLandFrame) sCameraMgr->shake(2);
        mEnemyFlags |= 16;
        isEnd = isAnimEnd();
        if (!isEnd) goto L10D;
        z2 = mPosition.z;
        mPrevPosition.x = mPosition.x;
        mPrevPosition.y = 5.0f;
        mPrevPosition.z = z2;
        mPosition.y = 5.0f;
        mIsOnUpperFloor = true;
        setMoveKind(1);
        changeAnim(0xA, 6, 0);
        sCameraMgr->shake(2);
        mLandTimer.mDuration = 0x64;
        mLandTimer.mRate = 0.01f;
        mLandTimer.mTime = 0;
        mStep = 5;
        goto L10D;
    case 5:
        if (mLandTimer.mTime >= mLandTimer.mDuration) mStateMachine.change(cState_JumpToUpperEndWait);
        time3 = mLandTimer.mTime;
        if (time3 >= mLandTimer.mDuration) goto L10D;
        mLandTimer.mTime = (s32)time3 + 1;
        goto L10D;
    default:
        goto L10D;
    }
    approach(&mCameraAngleOffset, (s32)(s32)0xF1C71C80, 0.1f);
L10D:;
    s32 y2 = bits(sead::Vector3f::zero.y);
    s32 z3 = bits(sead::Vector3f::zero.z);
    s32 isLanding = mStep >= 4 ? 1 : 0;
    field<s32>(b60, 0x0) = bits(sead::Vector3f::zero.x);
    field<s32>(b60, 0x4) = y2;
    field<s32>(b60, 0x8) = z3;
    if (isLanding == 0) {
        field<s32>(b60, 0x0) = bits(sEnemyDeguRockJumpCameraOffset.x);
        field<s32>(b60, 0x4) = bits(sEnemyDeguRockJumpCameraOffset.y);
        field<s32>(b60, 0x8) = bits(sEnemyDeguRockJumpCameraOffset.z);
    } else {
        makeVector((sead::Vector3f*)b60, mAngle, 1.5f);
        field<f32>(b60, 0x4) = 6.0f;
    }
    f32 x76 = mPosition.z + field<f32>(b60, 0x8);
    f32 x77 = mCameraStartAt.y + field<f32>(b60, 0x4);
    field<f32>(b60, 0x18) = mPosition.x + field<f32>(b60, 0x0);
    field<f32>(b60, 0x1C) = x77;
    field<f32>(b60, 0x20) = x76;
    if (isLanding == 0) {
        chaseRate(&mCameraAt, *(sead::Vector3f*)((s32)b60 + 0x18), 0.32f, 0.1f, 0.28f);
    } else {
        chaseRate(&mCameraAt, *(sead::Vector3f*)((s32)b60 + 0x18), 0.037f, 0.1f, 0.35f);
    }
    s32 cameraShakePhase = mCameraShakePhase;
    f32* sinCos = &sSinCosTable[((u32)cameraShakePhase >> 0x18) * 4];
    mShakenCameraAt.x = mCameraAt.x + (*sinCos + sinCos[1] * ((f32)(u32)(cameraShakePhase & 0xFFFFFF) * 5.9604645e-8f)) * mCameraShakeSize;
    mShakenCameraAt.y = mCameraAt.y;
    mShakenCameraAt.z = mCameraAt.z;
    mCameraShakePhase = cameraShakePhase + 0x2AAAAA80;
    if (mStep <= 2) {
        mCameraShakeSize = 0.07f;
    } else {
        f32 x86 = mCameraShakeSize - 0.005f;
        if (x86 < 0.0f) x86 = 0.0f;
        mCameraShakeSize = x86;
    }
    mEvent.update();
}

void EnemyDeguRock::executeOpeningVibe()
{
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    f32 cameraX = mPosition.x + sEnemyDeguRockOpeningCameraOffset.x;
    mCameraAt.x = cameraX;
    f32 cameraY = mCameraStartAt.y + sEnemyDeguRockOpeningCameraOffset.y;
    mCameraAt.y = cameraY;
    f32 cameraZ = mPosition.z + sEnemyDeguRockOpeningCameraOffset.z;
    mCameraAt.z = cameraZ;
    s32 cameraShakePhase = mCameraShakePhase;
    f32* sinCos = &sSinCosTable[((u32)cameraShakePhase >> 0x18) * 4];
    mShakenCameraAt.x = cameraX + (*sinCos + sinCos[1] * ((f32)(u32)(cameraShakePhase & 0xFFFFFF) * 5.9604645e-8f)) * mCameraShakeSize;
    mShakenCameraAt.y = cameraY;
    mShakenCameraAt.z = cameraZ;
    mEvent.updateEntry();
    if ((s32)mStateMachine.mTimer > 0x64) mStateMachine.change(cState_OpeningErupt);
}

void EnemyDeguRock::executeDiveToCenter()
{
    sead::Vector3f cameraTarget;
    sead::Vector3f center;
    f32 x;
    if ((s32)mStateMachine.mTimer > 0x28) {
        f32 offsetY = mModelOffset.y;
        mModelOffset.y = offsetY + (-2.5f - offsetY) * 0.03f;
        cameraTarget = mPosition;
        cameraTarget.y = mCameraAt.y;
        chaseRate(&mCameraAt, cameraTarget, 0.32f, 0.1f, 0.28f);
        mShakenCameraAt = mCameraAt;
        f32 z = mStartPosition.z;
        center.x = mStartPosition.x;
        center.y = -6.0f;
        center.z = z;
        if (chaseRate(&mPosition, center, 0.025f, 0.01f, 3.40282347e38f)) {
            if (mDiveTimer.mTime >= mDiveTimer.mDuration) mStateMachine.change(cState_Vibe);
            u32 time = mDiveTimer.mTime;
            if (time < mDiveTimer.mDuration) mDiveTimer.mTime = (s32)time + 1;
        }
        mEvent.update();
    }
}

void EnemyDeguRock::exitBackStep(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = getGroundVelocityY();
    mScale = 1.0f;
}

void EnemyDeguRock::exitDieAfter(s32 next)
{

}

void EnemyDeguRock::exitHotBlast(s32 next)
{

}

void EnemyDeguRock::exitReaction(s32 next)
{

}

void EnemyDeguRock::exitSideStep(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = getGroundVelocityY();
    mScale = 1.0f;
}

void EnemyDeguRock::exitTurnStep(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = getGroundVelocityY();
    mScale = 1.0f;
    mJointCallback.mLooksAtPlayer = false;
}

void EnemyDeguRock::enterBackStep()
{
    sead::Vector3f step;
    sead::Vector3f offset;
    f32 x;
    offset.setSub(mPosition, *Actor::getPlayerPosition());
    f32 z = offset.z;
    step.x = offset.x;
    step.z = z;
    step.y = 0.0f;
    step.normalize();
    step.setMul(step, 2.7f);
    step.setDiv(step, 28.0f);
    mVelocity.x = step.x;
    mVelocity.z = step.z;
    mVelocity.y = getGroundVelocityY();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mStepLookPosition.x = playerPosition->x;
    mStepLookPosition.y = playerPosition->y;
    mStepLookPosition.z = playerPosition->z;
    playAnim(0xE, 1, 0);
}

void EnemyDeguRock::enterDieAfter()
{
    for (s32 i = 0; mLinkCount > i; i++) {
        s16 placementId = mLinks[i * 3];
        if (placementId > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
            if (actorBase) actorBase->mFlags |= 2;
        }
    }
}

void EnemyDeguRock::enterHotBlast()
{
    sCameraMgr->shake(1);
    playAnim(0x17, 0xA, 0);
}

void EnemyDeguRock::enterReaction()
{

}

void EnemyDeguRock::enterSideStep()
{
    sead::Vector3f step;
    sead::Vector3f offset;
    f32 x;
    playAnim(0xE, 1, 0);
    offset.setSub(mSideStepTarget, mPosition);
    step = offset;
    step.setDiv(step, getAnimFrameMax());
    mVelocity.x = step.x;
    mVelocity.z = step.z;
    mVelocity.y = getGroundVelocityY();
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mStepLookPosition.x = playerPosition->x;
    mStepLookPosition.y = playerPosition->y;
    mStepLookPosition.z = playerPosition->z;
    f32 tiltFrames = getAnimFrameMax() * 0.6f;
    mJointCallback.mStartTilt = mJointCallback.mTilt;
    mJointCallback.mTargetTilt = sEnemyDeguRockJumpTilt;
    mJointCallback.mTiltTimer.mDuration = toInt(tiltFrames);
    if (toInt(tiltFrames) == 0) {
        mJointCallback.mTiltTimer.mRate = 0.0f;
    } else {
        mJointCallback.mTiltTimer.mRate = 1.0f / (f32)(u32)toInt(tiltFrames);
    }
    mJointCallback.mTiltTimer.mTime = 0;
    mJointCallback.mTiltCurve = 0;
    mStepTiltPhase = 0;
}

void EnemyDeguRock::enterTurnStep()
{
    sead::Vector3f offset5;
    sead::Vector3f offset4;
    sead::Vector3f offset3;
    sead::Vector3f lookPosition3;
    sead::Vector3f toLook2;
    sead::Vector3f offset2;
    sead::Vector3f lookPosition2;
    sead::Vector3f toLook;
    sead::Vector3f offset;
    s32 angleDiff;
    sead::Vector3f lookPosition;
    f32 x;
    f32 z;
    if (!mTurnsInPlace) {
        playAnim(0xE, 1, 0);
        offset.setSub(mStepLookPosition, mPosition);
        toLook = offset;
        s32 lookAngle = angleOf(toLook);
        angleDiff = mAngle - lookAngle;
        if ((u32)absAngle(&angleDiff) >= 0x471C7180) {
            s32 angle = mAngle;
            if (lookAngle - angle <= 0) {
                f32 x12 = toLook.x;
                z = toLook.z;
                makeVector(&offset2, angle + (s32)(s32)0xB8E38E80, __builtin_sqrtf(x12 * x12 + z * z));
                offset2.y = 0.0f;
                lookPosition.setAdd(mPosition, offset2);
                mStepLookPosition = lookPosition;
            } else {
                f32 x21 = toLook.x;
                f32 z2 = toLook.z;
                makeVector(&offset3, angle + 0x471C7180, __builtin_sqrtf(x21 * x21 + z2 * z2));
                offset3.y = 0.0f;
                lookPosition2.setAdd(mPosition, offset3);
                mStepLookPosition = lookPosition2;
            }
        }
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 dx = mPosition.x - playerPosition->x;
        f32 dz = mPosition.z - playerPosition->z;
        if (__builtin_sqrtf(dx * dx + dz * dz) >= 7.0f) {
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
        } else {
            lookPosition3.setSub(mPosition, mStepLookPosition);
            f32 z3 = lookPosition3.z;
            offset4.x = lookPosition3.x;
            offset4.z = z3;
            offset4.y = 0.0f;
            offset4.normalize();
            offset4.setMul(offset4, 3.5f);
            offset4.setDiv(offset4, 28.0f);
            mVelocity.x = offset4.x;
            mVelocity.z = offset4.z;
        }
        f32 tiltFrames = getAnimFrameMax() * 0.6f;
        mJointCallback.mStartTilt = mJointCallback.mTilt;
        mJointCallback.mTargetTilt = sEnemyDeguRockJumpTilt;
        mJointCallback.mTiltTimer.mDuration = toInt(tiltFrames);
        if (toInt(tiltFrames) == 0) {
            mJointCallback.mTiltTimer.mRate = 0.0f;
        } else {
            mJointCallback.mTiltTimer.mRate = 1.0f / (f32)(u32)toInt(tiltFrames);
        }
        mJointCallback.mTiltTimer.mTime = 0;
        mJointCallback.mTiltCurve = 0;
        mStepTiltPhase = 0;
    } else {
        offset5.setSub(mStepLookPosition, mPosition);
        toLook2 = offset5;
        s32 lookAngle2 = angleOf(toLook2);
        if (lookAngle2 - mAngle <= 0) {
            playAnim(0x1E, 6, 0);
        } else {
            playAnim(0x1D, 6, 0);
        }
    }
    mVelocity.y = getGroundVelocityY();
    mJointCallback.mLooksAtPlayer = true;
}

void EnemyDeguRock::executeOpeningErupt()
{
    sead::Vector3f cameraTarget;
    f32 x;
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    if ((s32)mStateMachine.mTimer == 0x18) sCameraMgr->shake(1);
    if ((s32)mStateMachine.mTimer > 32) {
        approach(&mCameraAngleOffset, (s32)(s32)0xF49F4A00, 0.16f);
        f32 cameraY = mCameraStartAt.y + sEnemyDeguRockEruptCameraOffset.y;
        f32 cameraZ = mPosition.z + sEnemyDeguRockEruptCameraOffset.z;
        cameraTarget.x = mPosition.x + sEnemyDeguRockEruptCameraOffset.x;
        cameraTarget.y = cameraY;
        cameraTarget.z = cameraZ;
        chaseRate(&mCameraAt, cameraTarget, 0.15f, 0.05f, 0.23f);
    }
    mShakenCameraAt = mCameraAt;
    mEvent.updateEntry();
    if ((s32)mStateMachine.mTimer > 0xA0) mStateMachine.change(cState_OpeningEruptFinish);
}

void EnemyDeguRock::executeOpeningFloat()
{
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    f32 cameraX = mPosition.x + sEnemyDeguRockOpeningCameraOffset.x;
    mCameraAt.x = cameraX;
    f32 cameraY = mCameraStartAt.y + sEnemyDeguRockOpeningCameraOffset.y;
    mCameraAt.y = cameraY;
    f32 cameraZ = mPosition.z + sEnemyDeguRockOpeningCameraOffset.z;
    mCameraAt.z = cameraZ;
    mShakenCameraAt.x = cameraX;
    mShakenCameraAt.y = cameraY;
    mShakenCameraAt.z = cameraZ;
    mEvent.updateEntry();
    if (isAnimEnd()) mStateMachine.change(cState_OpeningFloating);
}

void EnemyDeguRock::executeOpeningStart()
{
    mEvent.updateEntry();
    mModelOffset.y = -2.5f;
    mPosition.y = -6.0f;
    mStateMachine.change(cState_OpeningLookMaguma);
}

void EnemyDeguRock::executePrepareFaint()
{
    if (isAnimEnd()) mStateMachine.change(cState_Faint);
}

void EnemyDeguRock::executeStraightStep()
{
    sead::Vector3f toLook;
    sead::Vector3f offset;
    applyGravity(&mVelocity.y, false, getGravity());
    offset.setSub(mStepLookPosition, mPosition);
    toLook = offset;
    s32 lookAngle = angleOf(toLook);
    f32 endFrame = getAnimFrameMax();
    approachIn(&mAngle, lookAngle, toInt(endFrame - getAnimFrame() - 1.0f));
    if ((s32)mStateMachine.mTimer > 0x1C) mStateMachine.change(cState_StraightStepAfter);
}

void EnemyDeguRock::executeWalkToPlayer()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f headToPlayer;
    sead::Vector3f toPlayer;
    s32 angleDiff;
    f32 x;
    s32 attackNum;
    sead::Vector3f* target = Actor::getPlayerPosition();
    u32 time = mWalkTimer.mTime;
    if (time < mWalkTimer.mDuration) mWalkTimer.mTime = (s32)time + 1;
    mTargetNeckStretch = 0.0f;
    vector.setSub(*target, mPosition);
    toPlayer = vector;
    s32 v2 = angleOf(toPlayer);
    vector2.setSub(*target, mJointCallback.mHeadPosition);
    headToPlayer = vector2;
    s32 headPlayerAngle = angleOf(headToPlayer);
    angleDiff = mAngle - headPlayerAngle;
    s32 absAngleDiff = absAngle(&angleDiff);
    if (mWalkTimer.mTime < mWalkTimer.mDuration) {
        bool isInCorner = isPlayerInCorner();
        if (isInCorner) {
            f32 x87 = mTargetPoints[0].x - mTargetPoints[1].x;
            f32 x88 = mTargetPoints[0].z - mTargetPoints[1].z;
            Actor::getPlayerPosition();
            sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
            f32 x89 = mPosition.x - playerPosition3->x;
            f32 x90 = mPosition.z - playerPosition3->z;
            if (__builtin_sqrtf(x89 * x89 + x90 * x90) < __builtin_sqrtf(x87 * x87 + x88 * x88) * 0.7f) {
                mAttacksAfterBackStep = false;
                mStateMachine.change(cState_PrepareBackStep);
                return;
            }
            changeAnim(0xA, 6, 0);
            mVelocity.z = 0.0f;
            mVelocity.x = 0.0f;
            return;
        }
        f32 dx = mJointCallback.mHeadPosition.x - target->x;
        f32 dz = mJointCallback.mHeadPosition.z - target->z;
        f32 headDistance = __builtin_sqrtf(dx * dx + dz * dz);
        if (headDistance <= 12.0f) {
            if (!mIsHotBlastDue) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                f32 x22 = mJointCallback.mHeadPosition.x - playerPosition->x;
                f32 x23 = mJointCallback.mHeadPosition.z - playerPosition->z;
                if (__builtin_sqrtf(x22 * x22 + x23 * x23) < 5.0f) {
                    s32 nearFrames = (u16)(mPlayerNearFrames + 1);
                    mPlayerNearFrames = nearFrames;
                    if ((u32)nearFrames >= 0x32) goto L8F;
                }
                if ((data_0070A78C & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A78C) != 0) {
                    sEnemyDeguRockSideAngles[0] = 0x40000000;
                    sEnemyDeguRockSideAngles[1] = (s32)(s32)0xC0000000;
                }
                for (s32 i = 0; (u32)i < 2; i++) {
                    makeVector(&vector3, sEnemyDeguRockSideAngles[i] + mAngle, 5.5f);
                    vector3.y = 0.0f;
                    vector3.setAdd(vector3, mPosition);
                    f32 x32 = vector3.x - target->x;
                    f32 x33 = vector3.z - target->z;
                    if (__builtin_sqrtf(x32 * x32 + x33 * x33) < 2.0f) {
                        s32 besideFrames = (u16)(mPlayerBesideFrames + 1);
                        mPlayerBesideFrames = besideFrames;
                        if ((u32)besideFrames < 0x41) break;
                        goto LC5;
                    }
                }
                bool isFrontSide = isAtFrontSide(target);
                if (isFrontSide) {
                    s32 frontSideFrames = (u16)(mPlayerFrontSideFrames + 1);
                    mPlayerFrontSideFrames = frontSideFrames;
                    if ((u32)frontSideFrames >= 0x19) {
                        mStateMachine.change(cState_PrepareSideStep);
                        return;
                    }
                }
                if ((u32)absAngleDiff <= 0x471C7180) {
                    if (headDistance <= 8.2f) {
                        bool isScaled = Actor::isPlayerScaled();
                        if (isScaled) mPlayerFrontFrames = 0x34;
                        if (mHeadAttackNum >= 5) goto L157;
                        if ((u32)absAngleDiff < 0x1FFFFFE0) {
                            s32 frontFrames = (u16)(mPlayerFrontFrames + 1);
                            mPlayerFrontFrames = frontFrames;
                            if ((u32)frontFrames >= 0x34) {
                                if ((u32)absAngleDiff >= 0xE38E380) {
                                    mHeadAttacksLeft = 1;
                                } else {
                                    if (mLife <= 0x50 && checkChance(0x64)) {
                                        attackNum = 2;
                                    } else {
                                        attackNum = 1;
                                    }
                                    mHeadAttacksLeft = attackNum;
                                }
                                mStateMachine.change(cState_PrepareHeadAttack);
                                return;
                            }
                        }
                    }
                } else {
                    s32 behindFrames = (u16)(mPlayerBehindFrames + 1);
                    mPlayerBehindFrames = behindFrames;
                    if ((u32)behindFrames >= 0x96) {
                        mStateMachine.change(cState_PrepareCarapaceAttack);
                        unkBC8 = 0;
                        playSE(sead::SafeString("SE_DeguRock_SPIN_START"), NULL);
                        return;
                    }
                    makeVector(&vector4, mAngle, -4.5f);
                    vector4.y = 0.0f;
                    vector4.setAdd(vector4, mPosition);
                }
                chase(&mAngle, v2, 0x7F6E5C);
                f32 walkSpeed = mWalkSpeed;
                f32 newWalkSpeed = walkSpeed + (((u32)absAngleDiff < 0x1DDDDDC0 ? 0.04f : 0.0004f) - walkSpeed) * 0.4f;
                mWalkSpeed = newWalkSpeed;
                s32 angle = mAngle;
                f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
                mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * newWalkSpeed;
                mVelocity.z = (sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * newWalkSpeed;
                if (newWalkSpeed < 0.0008f) {
                    mStateMachine.change(cState_PrepareTurnStep);
                    return;
                }
                changeAnim(0xB, 0xA, 0);
                mJointCallback.mLooksAtPlayer = true;
                return;
            }
        L8F:;
            mStateMachine.change(cState_PrepareHotBlast);
            return;
        }
    LC5:;
        mStateMachine.change(cState_PrepareCarapaceAttack);
        unkBC8 = 0;
        playSE(sead::SafeString("SE_DeguRock_SPIN_START"), NULL);
        return;
    }
L157:;
    startCounterattack();
}

void EnemyDeguRock::executeBackStepAfter()
{
    bool v = isAnimEnd();
    if (v) {
        if (!mAttacksAfterBackStep) {
            mStateMachine.change(cState_WalkToPlayer);
            return;
        }
        mWavesNeck = true;
        s16 life = mLife;
        if (life > 0x50 || !checkChance(0x64)) {
            mHeadAttacksLeft = 1;
        } else {
            mHeadAttacksLeft = 2;
            mHeadAttacksLeft = (life <= 0x18 ? 1 : 0) + 2;
        }
        mStateMachine.change(cState_PrepareHeadAttack);
    }
}

void EnemyDeguRock::exitLowerWait(s32 next)
{

}

void EnemyDeguRock::enterLowerWait()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    playAnim(0, 6, 0);
    mPosition.y = 0.0f;
}

void EnemyDeguRock::executeSideStepAfter()
{
    s32 nextState;
    if (isAnimEnd()) {
        if (checkChance(0x32)) {
            nextState = 0x18;
        } else {
            nextState = 0x11;
        }
        mStateMachine.change(nextState);
    }
}

void EnemyDeguRock::executeTurnStepAfter()
{
    if (isAnimEnd()) mStateMachine.change(cState_WalkToPlayer);
}

void EnemyDeguRock::executeCarapaceAttack()
{
    s32 bb0[33];
    f32 x;
    f32 newSpinRate;
    f32* moveRate;
    f32 moveRateStep;
    f32 oldMoveRate;
    f32 newMoveRate;
    xlink::EventELink* eventELink3;
    xlink::EventELink* eventELink2;
    xlink::EventELink* eventELink = NULL;
    mAngle = toInt(mSpinRate * 178956976.0f) + mAngle;
    if (mTouchesWall) {
        mTouchedNormal.y = 0.0f;
        mTouchedNormal.normalize();
        f32 x5 = mTouchedNormal.x;
        f32 velocityX = mVelocity.x;
        f32 velocityZ = mVelocity.z;
        s32 isReflected = 0;
        if (x5 * velocityX < 0.0f) {
            isReflected = 1;
            if (!(velocityX > 0.0f)) {
                mVelocity.x = -(x5 * velocityX);
            } else {
                mVelocity.x = x5 * velocityX;
            }
        }
        f32 normalZ = mTouchedNormal.z;
        if (!(0.0f > normalZ * velocityZ)) {
            if (isReflected == 0) goto LA6;
        } else if (!(velocityZ > 0.0f)) {
            mVelocity.z = -(normalZ * velocityZ);
        } else {
            mVelocity.z = normalZ * velocityZ;
        }
        if (!mHasSpinHitLava) {
            xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
            if (!effectUser) {
                eventELink2 = eventELink;
            } else {
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)bb0 + 32), effectUser, "Crash");
                eventELink = (xlink::EventELink*)field<s32>(bb0, 0x20);
                eventELink2 = (xlink::EventELink*)field<s32>(bb0, 0x24);
            }
            copy<3>(bb0, &mSpinHitNormal);
            rotateY((sead::Vector3f*)bb0, (s32)(s32)0x80000000);
            if (eventELink && (u32)eventELink->mId == (u32)(s32)eventELink2) {
                field<f32>(bb0, 0x6C) = 0.0f;
                field<f32>(bb0, 0x70) = 1.0f;
                field<f32>(bb0, 0x74) = 0.0f;
                f32 x15 = field<f32>(bb0, 0x0) * 0.0f + field<f32>(bb0, 0x4) * 1.0f + field<f32>(bb0, 0x8) * 0.0f;
                if (!(x15 > 0.0f)) x15 = -x15;
                if (x15 > 0.999f) {
                    field<f32>(bb0, 0x6C) = 1.0f;
                    field<f32>(bb0, 0x70) = 0.0f;
                }
                crossProduct((sead::Vector3f*)((s32)bb0 + 0x78), (sead::Vector3f*)((s32)bb0 + 0x6C), (sead::Vector3f*)bb0);
                copy<3>((void*)((s32)bb0 + 0x58), (void*)((s32)bb0 + 0x78));
                ((sead::Vector3f*)((s32)bb0 + 0x58))->normalize();
                crossProduct((sead::Vector3f*)((s32)bb0 + 0x78), (sead::Vector3f*)bb0, (sead::Vector3f*)((s32)bb0 + 0x58));
                copy<3>((void*)((s32)bb0 + 0x1C), (void*)((s32)bb0 + 0x78));
                ((sead::Vector3f*)((s32)bb0 + 0x1C))->normalize();
                field<s32>(bb0, 0x28) = field<s32>(bb0, 0x58);
                field<s32>(bb0, 0x38) = field<s32>(bb0, 0x5C);
                field<s32>(bb0, 0x48) = field<s32>(bb0, 0x60);
                field<s32>(bb0, 0x2C) = field<s32>(bb0, 0x1C);
                field<s32>(bb0, 0x3C) = field<s32>(bb0, 0x20);
                field<s32>(bb0, 0x4C) = field<s32>(bb0, 0x24);
                field<s32>(bb0, 0x30) = field<s32>(bb0, 0x0);
                field<s32>(bb0, 0x40) = field<s32>(bb0, 0x4);
                field<s32>(bb0, 0x50) = field<s32>(bb0, 0x8);
                field<s32>(bb0, 0x34) = bits(mSpinHitPosition.x);
                field<s32>(bb0, 0x44) = bits(mSpinHitPosition.y);
                field<s32>(bb0, 0x54) = bits(mSpinHitPosition.z);
                eventELink->setMatrix((sead::Matrix34f*)((s32)bb0 + 0x28), 1.0f);
            }
        } else {
            xlink::UserInstanceELink* effectUser2 = mEventPlayer.mEffects;
            if (!effectUser2) {
                eventELink3 = eventELink;
            } else {
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)bb0, effectUser2, "Hit");
                eventELink3 = (xlink::EventELink*)field<s32>(bb0, 0x4);
                eventELink = (xlink::EventELink*)field<s32>(bb0, 0x0);
            }
            if (eventELink && (u32)eventELink->mId == (u32)(s32)eventELink3) eventELink->setPosition(&mSpinHitPosition);
        }
    LA6:;
        s32 moveAngle = angleOf(mVelocity);
        s32 newMoveAngle = (getRandom()->getU32(0x3C) * 0x5B05B << 5) + moveAngle + (s32)(s32)0xEAAAAAC0;
        makeVector(&mVelocity, newMoveAngle, mSpinMoveRate * 0.23f);
        mVelocity.y = 0.0f;
        mSpinMoveAngle = newMoveAngle;
        sCameraMgr->shake(1);
    }
    if (bits(mTargetSpinMoveRate) == 0x3F800000 && (isAttackBlocked() || (mSpinMoveTimer.mDuration <= mSpinMoveTimer.mTime && isInView(0.0f)))) mTargetSpinMoveRate = 0.0f;
    if (mTargetSpinMoveRate == 0.0f && mSpinMoveRate == 0.0f) {
        f32 spinRate = mSpinRate;
        f32 spinRateDiff = 0.25f - spinRate;
        if (spinRateDiff > 0.03f) {
            newSpinRate = spinRate + 0.03f;
        } else {
            if (!(-0.03f > spinRateDiff)) {
                mSpinRate = 0.25f;
                if (isInView(0.0f) || mSpinEndTimer.mTime >= mSpinEndTimer.mDuration) {
                    ((sead::Vector3f*)((s32)bb0 + 0x14))->setSub(*Actor::getPlayerPosition(), mPosition);
                    copy<3>(bb0, (void*)((s32)bb0 + 0x14));
                    s32 playerAngle = angleOf(*(sead::Vector3f*)bb0);
                    field<s32>(bb0, 0xC) = playerAngle - mAngle;
                    if (0x71C71C7 > (u32)absAngle((s32*)((s32)bb0 + 0xC))) {
                        mStateMachine.change(cState_CarapaceAttackAfter);
                        return;
                    }
                }
                u32 time = mSpinEndTimer.mTime;
                if (time >= mSpinEndTimer.mDuration) goto L125;
                mSpinEndTimer.mTime = (s32)time + 1;
                goto L125;
            }
            newSpinRate = spinRate - 0.03f;
        }
        mSpinRate = newSpinRate;
    }
L125:;
    s32 targetSpinMoveRate = bits(mTargetSpinMoveRate);
    if (targetSpinMoveRate == 0x3F800000) {
        moveRate = &mSpinMoveRate;
        moveRateStep = 0.02f;
        oldMoveRate = *moveRate;
        f32 x77 = flt(targetSpinMoveRate) - oldMoveRate;
        if (x77 > moveRateStep) goto L130;
        if (x77 < -0.02f) goto L144;
    } else {
        moveRate = &mSpinMoveRate;
        moveRateStep = 0.007f;
        oldMoveRate = *moveRate;
        f32 x78 = flt(targetSpinMoveRate) - oldMoveRate;
        if (x78 > moveRateStep) goto L130;
        if (x78 < -0.007f) goto L144;
    }
    *moveRate = flt(targetSpinMoveRate);
    goto L147;
L144:;
    newMoveRate = oldMoveRate - moveRateStep;
    goto L13E;
L130:;
    newMoveRate = oldMoveRate + moveRateStep;
L13E:;
    *moveRate = newMoveRate;
L147:;
    s32 spinMoveAngle = mSpinMoveAngle;
    f32* sinCos = &sSinCosTable[((u32)spinMoveAngle >> 0x18) * 4];
    f32 spinMoveRate = mSpinMoveRate;
    mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(spinMoveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.23f * spinMoveRate;
    mVelocity.z = (sinCos[2] + sinCos[3] * ((f32)(u32)(spinMoveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.23f * spinMoveRate;
    u32 time2 = mSpinMoveTimer.mTime;
    if (time2 < mSpinMoveTimer.mDuration) mSpinMoveTimer.mTime = (s32)time2 + 1;
}

void EnemyDeguRock::exitFaintAfter(s32 next)
{
    enableAttack();
}

void EnemyDeguRock::exitHeadAttack(s32 next)
{
    setAnimSpeed(1.0f);
    mWavesNeck = false;
    mTargetWaveSize = 0;
    disableAttack();
}

void EnemyDeguRock::executeHotBlastAttack()
{
    sead::Vector3f direction;
    sead::Vector3f scale;
    sead::Vector3f offset;
    f32 x;
    if (isAnimEnd()) {
        mStateMachine.change(cState_HotBlastAttackAfter);
        return;
    }
    u32 timer = mStateMachine.mTimer;
    if (timer >= 0x19) {
        mHotBlastAttack->disable();
        return;
    }
    if (timer > 0x14) timer = 0x14;
    offset.setSub(*Actor::getPlayerPosition(), mPosition);
    direction = offset;
    direction.y = 0.0f;
    direction.normalize();
    Collider* collider = mHotBlastAttack->mCollider;
    collider->mAttr.mAttackDirection = direction;
    f32 collisionRadius = mCollisionRadius;
    AttackCollider* hotBlastAttack = mHotBlastAttack;
    f32 diameter = (collisionRadius + (f32)(u32)timer * 0.05f * (10.0f - collisionRadius)) * 2.0f;
    scale.x = diameter;
    scale.y = 1.0f;
    scale.z = diameter;
    hotBlastAttack->enable(&mPosition, &scale, 0, 0);
}

void EnemyDeguRock::enterFaintAfter()
{
    mTargetWaveSize = 0;
    mTargetNeckStretch = 0.0f;
    disableAttack();
    playAnim(0x1C, 6, 0);
}

void EnemyDeguRock::enterHeadAttack()
{
    s32 angleDiff;
    sead::Vector3f toTarget;
    sead::Vector3f offset;
    mTargetNeckStretch = 0.0f;
    mNeckStretch = 0.0f;
    unkC34 = 0.0f;
    sead::Vector3f* target = &mHeadAttackTarget;
    mHeadAttackNum++;
    mHeadAttacksLeft--;
    target->setAdd(*target, *Actor::getPlayerPosition());
    target->setMul(*target, 0.5f);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mHeadAttackTarget.y = playerPosition->y;
    if (!target) target = Actor::getPlayerPosition();
    offset.setSub(*target, mJointCallback.mHeadPosition);
    toTarget = offset;
    s32 targetAngle = angleOf(toTarget);
    angleDiff = targetAngle - mAngle;
    s32 absAngleDiff = absAngle(&angleDiff);
    if ((u32)absAngleDiff > 0xE38E380) {
        s32 angle = mAngle;
        targetAngle = targetAngle - angle > 0 ? angle + 0xE38E380 : angle + (s32)(s32)0xF1C71C80;
    }
    mHeadAttackTargetAngle = targetAngle;
    mHeadAttackAngle = mAngle;
    mJointCallback.mHeadYaw = 0;
    mStep = 0;
    playSE(sead::SafeString("SE_DeguRock_HEAD_ATTACK"), NULL);
    mTargetWaveSize = 0;
    mHeadHitNum = 0;
    enableAttack();
    playAnim(0x14, 1, 0);
    mHeadAttackReach = 1.0f;
}

void EnemyDeguRock::executeOpeningEndWait()
{
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    if (mEvent.updateEntry()) mStateMachine.change(cState_LowerWait);
}

void EnemyDeguRock::exitJumpToUpper(s32 next)
{
    mEnemyFlags |= 16;
    mModelOffset.y = 0.0f;
    mBodySize = mDefaultBodySize;
}

void EnemyDeguRock::exitOpeningVibe(s32 next)
{

}

void EnemyDeguRock::executeHeadAttackAfter()
{
    sead::Vector3f backMove;
    f32 frame = getAnimFrame();
    f32 animFrameMax3 = getAnimFrameMax();
    if (frame / animFrameMax3 >= 0.4f) {
        mVelocity.z = 0.0f;
        mVelocity.x = 0.0f;
    } else {
        makeVector(&backMove, mAngle + (s32)(s32)0x80000000, 0.05f);
        backMove.y = 0.0f;
        mVelocity.x = backMove.x;
        mVelocity.z = backMove.z;
    }
    bool isEnd = isAnimEnd();
    if (isEnd) mStateMachine.change(mIsHotBlastDue ? 0x24 : 16);
}

void EnemyDeguRock::enterJumpToUpper()
{
    f32 z;
    mVelocity.z = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.x = 0.0f;
    mEnemyFlags &= ~16;
    mStep = 0;
    mModelScale.x = 0.75f;
    mModelScale.y = 0.75f;
    mModelScale.z = 0.75f;
    unkC5C = 0;
    mCameraStartAt.x = mShakenCameraAt.x;
    mCameraStartAt.y = mShakenCameraAt.y;
    z = mShakenCameraAt.z;
    mCameraStartAt.z = z;
    mCameraAt.x = mShakenCameraAt.x;
    mCameraAt.y = mShakenCameraAt.y;
    mCameraAt.z = z;
}

void EnemyDeguRock::enterOpeningVibe()
{
    mCameraShakePhase = 0;
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    changeAnim(4, 6, 0);
}

void EnemyDeguRock::executeOpeningFloating()
{
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    f32 cameraX = mPosition.x + sEnemyDeguRockOpeningCameraOffset.x;
    mCameraAt.x = cameraX;
    f32 cameraY = mCameraStartAt.y + sEnemyDeguRockOpeningCameraOffset.y;
    mCameraAt.y = cameraY;
    f32 cameraZ = mPosition.z + sEnemyDeguRockOpeningCameraOffset.z;
    mCameraAt.z = cameraZ;
    mShakenCameraAt.z = cameraZ;
    mShakenCameraAt.x = cameraX;
    mShakenCameraAt.y = cameraY;
    mEvent.updateEntry();
    if ((s32)mStateMachine.mTimer > 0x82) mStateMachine.change(cState_OpeningVibe);
}

void EnemyDeguRock::executePrepareBackStep()
{
    if (isAnimEnd()) mStateMachine.change(cState_BackStep);
}

void EnemyDeguRock::executePrepareHotBlast()
{
    if (isAnimEnd()) mStateMachine.change(cState_HotBlast);
}

void EnemyDeguRock::executePrepareSideStep()
{
    if (isAnimEnd()) mStateMachine.change(cState_SideStep);
}

void EnemyDeguRock::executePrepareTurnStep()
{
    if (!mTurnsInPlace && !isAnimEnd()) return;
    mStateMachine.change(cState_TurnStep);
}

// Free function: ends a lava pillar.
bool meltLavaUp(s32 actorId)
{
    Actor* actor = sActorMgr->mTable.findById(actorId);
    if (actor) {
        s32 actorId2 = actor->getActorId();
        if (actorId2 == cActorId_MojLavaUp) {
            MojLavaUp* mojLavaUp = sead::DynamicCast<MojLavaUp>(actor);
            if (mojLavaUp) {
                mojLavaUp->melt();
                return true;
            }
        }
    }
    return false;
}

void EnemyDeguRock::startLowerWait(s32 frames)
{
    EnemyDeguRock* self = this;
    Timer* timer = &self->mLowerWaitTimer;
    EnemyDeguRock* enemyDeguRock = self;
    if (frames >= 0) {
        timer->mDuration = frames;
        self = NULL;
    }
    if (frames == 0) timer->mRate = 0.0f;
    if (frames >= 0) {
        if (frames != 0) timer->mRate = 1.0f / (f32)(u32)frames;
        timer->mTime = (s32)self;
    } else {
        s32 randomFrames = (s32)getRandom()->getU32(0xA) + 0xA;
        timer->mDuration = randomFrames;
        if (randomFrames == 0) {
            timer->mRate = 0.0f;
        } else {
            timer->mRate = 1.0f / (f32)(u32)randomFrames;
        }
        timer->mTime = 0;
    }
    enemyDeguRock->mStateMachine.change(cState_LowerWait);
}

void EnemyDeguRock::exitDiveToCenter(s32 next)
{
    mEnemyFlags |= 16;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyDeguRock::exitOpeningErupt(s32 next)
{

}

void EnemyDeguRock::exitOpeningFloat(s32 next)
{

}

void EnemyDeguRock::exitOpeningStart(s32 next)
{

}

void EnemyDeguRock::exitPrepareFaint(s32 next)
{
    enableAttack();
}

void EnemyDeguRock::exitStraightStep(s32 next)
{
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = getGroundVelocityY();
    mScale = 1.0f;
}

void EnemyDeguRock::exitWalkToPlayer(s32 next)
{
    s32 v = 0x21;
    if (next != v) v = 0x22;
    mVelocity.z = 0.0f;
    if (next != v) v = 0x23;
    mVelocity.x = 0.0f;
    if (next != v) {
        mPlayerFrontFrames = 0;
        mPlayerBehindFrames = 0;
        mPlayerNearFrames = 0;
        mPlayerBesideFrames = 0;
        mPlayerFrontSideFrames = 0;
        unkC1E = 0;
    }
    mJointCallback.mLooksAtPlayer = false;
}

void EnemyDeguRock::enterDiveToCenter()
{
    f32 x;
    mEnemyFlags &= ~16;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, 0, 0);
    mDiveTimer.mDuration = 0x32;
    mDiveTimer.mRate = 0.02f;
    mDiveTimer.mTime = 0;
}

void EnemyDeguRock::enterOpeningErupt()
{
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
    changeAnim(5, 6, 0);
}

void EnemyDeguRock::enterOpeningFloat()
{
    playAnim(3, 0, 0);
    mModelOffset.y = -2.5f;
    mPosition.y = 0.0f;
}
