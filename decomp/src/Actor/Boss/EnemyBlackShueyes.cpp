#include "Actor/Boss/EnemyBlackShueyesParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Actor/Boss/BlackShueyesBallGroup.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/BlackShueyesFormationStateInfo.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjBlackShueyesBall.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern u8 data_006957E8[];

void EnemyBlackShueyes::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (!mIsModelUpdated) updateBoxModel();
    mIsModelUpdated = false;
}

void EnemyBlackShueyes::enterDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mBossEvent.startDie();
    mTargetPosition.setAdd(mPosition, sBlackShueyesDieCameraOffset);
    mBossEvent.mCameraTarget = &mTargetPosition;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mTiltsWithGround = false;
    changeAnim(6, 8, 0);
    playMaterialAnim(0, 0);
}

void EnemyBlackShueyes::updateBoxModel()
{
    sead::Quatf pitchRotation;
    sead::Matrix34f rootMatrix;
    sead::Vector3f pitchAxis;
    sead::Matrix33f pitchMatrix;
    f32 x;
    if (mParts.mModelNum != 0) {
        ActorModel* model = mParts.mModels[0].mModel;
        if (model && isModelVisible()) {
            pitchAxis.x = 1.0f;
            pitchAxis.y = 0.0f;
            pitchAxis.z = 0.0f;
            rotateY(&pitchAxis, -mAngle);
            makeQuat(&pitchRotation, &pitchAxis, mPitch);
            makeMatrix(&pitchMatrix, &pitchRotation);
            model->mFlags |= 0x40000000;
            multiplyRotation(&model->mMatrix, &model->mMatrix, &pitchMatrix);
            mIsModelUpdated = true;
            s32 bounceTimer = mBounceTimer;
            if (bounceTimer != 0) {
                mBounceTimer = bounceTimer - 1;
                s32 bounceFrames = 0xF;
                s32 sBlackShueyesBounceStep2 = sBlackShueyesBounceStep;
                if (mIsBounceBig) {
                    sBlackShueyesBounceStep2 = sBlackShueyesBounceStepBig;
                    bounceFrames = 0x18;
                }
                s32 bounceAngle = sBlackShueyesBounceStep2 * (bounceFrames - (bounceTimer - 1));
                f32* p = &sSinCosTable[((u32)bounceAngle >> 0x18) * 4];
                f32 bounceRate = *p + p[1] * ((f32)(u32)(bounceAngle & 0xFFFFFF) * 5.9604645e-8f);
                f32 bodyScale = mBodyScale;
                f32 horizontalScale = (1.0f - bounceRate * 0.05f) * bodyScale;
                mModelScale.x = horizontalScale;
                mModelScale.y = (1.0f + bounceRate * 0.05f) * bodyScale;
                mModelScale.z = horizontalScale;
            }
            model->updateMatrix();
            s32 rootJoint = mRootJoint;
            nn::math::MTX34Copy(&rootMatrix, &model->mSkeletonState->mMatrices[rootJoint]);
            f32 inverseScale = 1.0f / mBodyScale;
            scaleMatrix(&rootMatrix, inverseScale, inverseScale, inverseScale);
            ActorModel* boxModel = mBoxModel;
            boxModel->mFlags |= 0x40000000;
            copyMatrix(&boxModel->mMatrix, &rootMatrix);
            mBoxModel->updateMatrix();
            updateBoxShadow();
            mMainBalls.updateTriangle();
            mSubBalls.updateTriangle();
            s32 anim = getAnim();
            if ((anim == 0xD || getAnim() == 0xE) && isAnimEnd()) {
                playAnim(mIdleAnim, 16, 0);
                mIsDamageAnimB = !mIsDamageAnimB ? 1 : 0;
            }
        }
    }
}

void EnemyBlackShueyes::updateBoxShape()
{
    HitQuery query;
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    CollisionShape* attack2Shape = mAttack2Shape;
    f32 x2 = (mBoxModel->mScale.x - 0.0f) / 1.3f * mBoxRadius;
    if (attack2Shape) {
        y = mStartPosition.y + field<f32>(attack2Shape, 0x5C) * 0.5f;
        field<f32>(attack2Shape, 0x64) = x2;
        f32 diameter = x2 * 2.0f;
        field<f32>(attack2Shape, 0x60) = diameter;
        field<f32>(attack2Shape, 0x58) = diameter;
        attack2Shape->mPosition.x = x;
        attack2Shape->mPosition.y = y;
        attack2Shape->mPosition.z = z;
        attack2Shape->update();
    }
    s32 enemyFlags = mEnemyFlags;
    if (enemyFlags << 0x18 >= 0) {
        f32 boxDiameter = x2 * 2.0f;
        CollisionShape* boxShape = mBoxShape;
        field<f32>(boxShape, 0x64) = x2;
        field<f32>(boxShape, 0x60) = boxDiameter;
        field<f32>(boxShape, 0x58) = boxDiameter;
        sead::Vector3f* vector3f = &mBoxShape->mPosition;
        vector3f->x = x;
        vector3f->y = y;
        vector3f->z = z;
        mBoxShape->update();
        query.mCorrection = NULL;
        query.mFilterDelegate = NULL;
        query.mCodeMask = 0xFF;
        query.mOwnerId = 0;
        query.mRoom = -1;
        query.mHitAttr = NULL;
        query.mShape = NULL;
        query.unk20 = 0;
        query.mContactDelegate = (ContactDelegate*)&mBoxHitDelegate;
        query.mShape = mBoxShape;
        query.mOwnerId = mId;
        query.mRoom = (u16)mRoom;
        query.mCodeMask = 1;
        query.mHitAttr = mBoxHitAttr;
        sCollisionMgr->checkHitInRoom(&query, 0x1600);
    }
}

void EnemyBlackShueyes::updateBoxShadow()
{
    sead::Vector3f shadowPosition;
    f32 x;
    if (mBoxShadow) {
        ActorModel* shadowModel = mShadowModel;
        if (shadowModel && shadowModel->mIsVisible) {
            ActorModel* boxModel = mBoxModel;
            shadowPosition.x = boxModel->mMatrix.m[0][3];
            shadowPosition.y = boxModel->mMatrix.m[1][3];
            shadowPosition.z = boxModel->mMatrix.m[2][3];
            shadowPosition.setAdd(shadowPosition, mShadowOffset);
            shadowPosition.y = mPosition.y - 3.0f + 0.1f;
            ActorModel* shadowModel2 = mShadowModel;
            shadowModel2->mFlags |= 0x40000000;
            makeMatrixY(&shadowModel2->mMatrix, mAngle, &shadowPosition);
            mShadowModel->updateMatrix();
        }
    }
}

void EnemyBlackShueyes::warpBalls(bool isMain, bool isShrinking)
{
    BlackShueyesBallGroup* r6;
    if (isMain) r6 = &mMainBalls;
    s32 i = 0;
    if (isMain) {
        do {
            Actor* actor4 = sActorMgr->mTable.findById(r6->mBallIds[safeIndex(i, 3)]);
            Actor* actor5 = actor4;
            actor4 = sead::DynamicCast<ObjBlackShueyesBall>(actor4);
            Actor* actor6 = actor4;
            if (actor6) ((ObjBlackShueyesBall*)actor6)->startWarp(isShrinking, 7);
            i++;
        } while ((u32)i < 3);
        return;
    }
    do {
        Actor* actor = sActorMgr->mTable.findById(mSubBalls.mBallIds[safeIndex(i, 3)]);
        Actor* actor2 = actor;
        actor = sead::DynamicCast<ObjBlackShueyesBall>(actor);
        Actor* actor3 = actor;
        if (actor3) ((ObjBlackShueyesBall*)actor3)->startWarp(isShrinking, 7);
        i++;
    } while ((u32)i < 3);
}

f32 EnemyBlackShueyes::getDamageRate(HitInfo* hit)
{
    f32 x = 0.0f;
    s8 state = mStateMachine.mState;
    if (state != 16 && state != 0x11 && state != 0x12) {
        if (hit->mKind == cHitKind_Rod && hit->mElement == 1) {
            s32 enemyFlags = mEnemyFlags;
            if (enemyFlags << 0x18 >= 0) return x;
        }
        x = 1.0f;
    }
    return x;
}

void EnemyBlackShueyes::onEventCalc(Event* event)
{
    sead::Vector3f cameraTarget;
    CameraParam cameraParam;
    f32 x;
    f32 y;
    f32 z;
    if (event) return;
    if (mStep == 1) {
        cameraParam.mAngleX = 0;
        cameraParam.mAngleY = 0;
        sCameraMgr->getCurrentParam(&cameraParam);
        cameraParam.mAtOffset = *&sead::Vector3f::zero;
        cameraParam.mStartFrames = 0x3C;
        Rail* moveRail = mMoveRail;
        RailPoint** p = moveRail->mPoints.ptrs();
        if (p && moveRail->mPoints.mPtrNum != 0) {
            RailPoint* p2 = *p;
            if (p2) {
                f32 x2 = p2->mPosition.x;
                f32 y2 = p2->mPosition.y;
                cameraTarget.z = p2->mPosition.z;
                cameraTarget.x = x2;
                cameraTarget.y = y2;
                goto L2E;
            }
        }
        x = mStartPosition.x;
        y = mStartPosition.y;
        z = mStartPosition.z;
        cameraTarget.z = z;
        cameraTarget.x = x;
        cameraTarget.y = y;
        cameraTarget.z = z - 7.0f;
    L2E:;
        cameraTarget.y = mStartPosition.y + 3.0f;
        f32 x3 = func_00115C54(&cameraTarget, &cameraTarget, (void*)&sBlackShueyesRecoverCameraOffset);
        CameraEvent* cameraEvent = mCameraEvent;
        if (cameraEvent->requestWithCamera(&cameraTarget, &cameraParam, false)) mStateMachine.change(cState_RecoverMove);
    }
}

void EnemyBlackShueyes::executeRecoverCreate()
{
    if ((s32)mStateMachine.mTimer == 1) mBossEvent.setActorsActive(cActorId_ObjBlackShueyesBall);
    BlackShueyesFormationState state = mMainBalls.mFormation.mState;
    if (state != cBlackShueyesFormationState_Appear && state != cBlackShueyesFormationState_Reappear) {
        BlackShueyesFormationState state2 = mSubBalls.mFormation.mState;
        if (state2 != cBlackShueyesFormationState_Appear && state2 != cBlackShueyesFormationState_Reappear) {
            CameraEvent* cameraEvent = mCameraEvent;
            Event* current = sEventMgr->mCurrent;
            if (current && current == cameraEvent) {
                if (mIsSecondPhase) {
                    s32 frames = mTimer + 1;
                    mTimer = frames;
                    if ((u32)frames < 0x96) return;
                }
                if (!cameraEvent->requestEnd(0x1E)) {
                    mStep--;
                    return;
                }
                mHasShownRecoverEvent = true;
            }
            mStep = 0x11;
            mStateMachine.change(cState_Move);
        }
    }
}

void EnemyBlackShueyes::enterAppearWait()
{
    mTiltsWithGround = true;
    mTimer = 0x3C;
}

void EnemyBlackShueyes::enterBodyAttack()
{
    mMainBalls.shootBalls();
    mSubBalls.shootBalls();
    mIsTriangleAttackNext = mIsSecondPhase;
}

void EnemyBlackShueyes::enterFireEscape()
{
    s32 angleDiff[3];
    sead::Vector3f ownOffset;
    sead::Vector3f neighborOffset;
    s32 nextPoint;
    s32 prevPoint;
    mTiltsWithGround = true;
    mIdleAnim = 5;
    f32 playerDistanceSqMax = 0.0f;
    f32 distanceSqMin = 3.40282347e38f;
    s32 nearestPoint = -1;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    s32 ptrNum = mMoveRail->mPoints.mPtrNum;
    s32 i = 1;
    mGoalPoint = -1;
    if (ptrNum > 1) {
        do {
            Rail* moveRail = mMoveRail;
            RailPoint** p = moveRail->mPoints.ptrs();
            if (p && (u32)moveRail->mPoints.mPtrNum > (u32)i) {
                RailPoint* p2 = p[i];
                if (p2) {
                    f32 pointX = p2->mPosition.x;
                    f32 pointZ = p2->mPosition.z;
                    f32 playerDistanceX = pointX - playerPosition->x;
                    f32 playerDistanceZ = pointZ - playerPosition->z;
                    f32 playerDistanceSq = playerDistanceX * playerDistanceX + playerDistanceZ * playerDistanceZ;
                    f32 x7 = playerDistanceSqMax;
                    if (playerDistanceSq > x7) mGoalPoint = i;
                    f32 x8 = mPosition.x;
                    f32 z2 = mPosition.z;
                    if (playerDistanceSq > x7) playerDistanceSqMax = playerDistanceSq;
                    f32 distanceSq = (pointX - x8) * (pointX - x8) + (pointZ - z2) * (pointZ - z2);
                    if (distanceSq < playerDistanceSq && distanceSq < distanceSqMin) {
                        distanceSqMin = distanceSq;
                        nearestPoint = i;
                    }
                }
            }
            i++;
        } while (i < ptrNum);
        if (mGoalPoint > 0) {
            if (nearestPoint == 1) {
                nextPoint = 2;
                prevPoint = ptrNum - 1;
            } else {
                nextPoint = nearestPoint == ptrNum - 1 ? 1 : nearestPoint + 1;
                prevPoint = nearestPoint - 1;
            }
            Rail* moveRail2 = mMoveRail;
            RailPoint** p3 = moveRail2->mPoints.ptrs();
            RailPoint* railPoint = p3 && (u32)moveRail2->mPoints.mPtrNum > (u32)prevPoint ? p3[prevPoint] : NULL;
            RailPoint* railPoint2 = p3 && (u32)moveRail2->mPoints.mPtrNum > (u32)nextPoint ? p3[nextPoint] : NULL;
            if (!railPoint || !railPoint2) {
                mRailPoint = nearestPoint;
                mPrevRailPoint = nextPoint;
            } else {
                f32 x10 = playerPosition->x;
                f32 z3 = playerPosition->z;
                f32 x11 = railPoint->mPosition.x - x10;
                sead::Vector3f* neighborPosition = &railPoint2->mPosition;
                f32 x12 = railPoint->mPosition.z - z3;
                sead::Vector3f* nearestPosition = &(p3 && (u32)moveRail2->mPoints.mPtrNum > (u32)nearestPoint ? p3[nearestPoint] : NULL)->mPosition;
                f32 x13 = neighborPosition->z - z3;
                f32 x14 = neighborPosition->x - x10;
                f32 prevDistanceSq = x11 * x11 + x12 * x12;
                f32 nextDistanceSq = x14 * x14 + x13 * x13;
                if (!(prevDistanceSq < nextDistanceSq)) neighborPosition = &railPoint->mPosition;
                s32 isPrevNearer = prevDistanceSq < nextDistanceSq ? 1 : 0;
                ownOffset.setSub(mPosition, *nearestPosition);
                neighborOffset.setSub(*neighborPosition, *nearestPosition);
                s32 ownAngle = angleOf(ownOffset);
                field<s32>(angleDiff, 0x0) = ownAngle - angleOf(neighborOffset);
                s32 absAngleDiff = absAngle((s32*)angleDiff);
                if ((u32)absAngleDiff >= 0x40000000) {
                    if (isPrevNearer != 0) nextPoint = prevPoint;
                    mRailPoint = nearestPoint;
                    mPrevRailPoint = nextPoint;
                } else {
                    if (isPrevNearer == 0) nextPoint = prevPoint;
                    mPrevRailPoint = nearestPoint;
                    mRailPoint = nextPoint;
                }
            }
            Rail* moveRail3 = mMoveRail;
            s32 railPoint3 = mRailPoint;
            RailPoint** p4 = moveRail3->mPoints.ptrs();
            RailPoint* railPoint4 = p4 && (u32)moveRail3->mPoints.mPtrNum > (u32)railPoint3 ? p4[railPoint3] : NULL;
            f32 x31 = railPoint4->mPosition.x;
            f32 y = railPoint4->mPosition.y;
            mTargetPosition.z = railPoint4->mPosition.z;
            mTargetPosition.x = x31;
            mTargetPosition.y = y;
            mTargetPosition.y = mStartPosition.y + 3.0f;
            return;
        }
    }
    mStateMachine.change(cState_Move);
}

void EnemyBlackShueyes::enterRecoverIce()
{
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
    mEnemyFlags |= 8;
    mParts.enableBodies(1);
    mEnemyFlags &= ~128;
    changeHitAttr(mBoxHitAttr);
    mTiltsWithGround = false;
    mSpinSpeed = 0;
    mTimer = 0x28;
    mStep = 5;
    changeAnim(0xA, 8, 0);
}

void EnemyBlackShueyes::updateShadowOffset()
{
    f32 height = mPosition.y - mStartPosition.y;
    f32 boxScale = mBoxModel->mScale.x - 0.0f;
    mShadowOffset.x = 0.0f;
    mShadowOffset.y = 0.0f;
    mShadowOffset.z = (height <= 0.0f ? 0.0f : (height >= 3.0f ? 1.0f : 1.0f * (height - 0.0f) / 3.0f + 0.0f)) * (boxScale / 1.3f) * 1.5f;
}

EnemyReactionKind EnemyBlackShueyes::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 v;
    s8 state = mStateMachine.mState;
    if (state != 16 && state != 0x11 && state != 0x12 && state != 0x14 && mLife > 0 && reaction != cRT_AttackBack) {
        if (reaction != cRT_IceKnockBack && (u32)((u8)reaction - 5) > 4) {
            if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) {
                mStatus |= 128;
                return reaction;
            }
            if (damage->mDamage != 0) {
                mIsBounceBig = true;
                mBounceTimer = 0x18;
                s8 kind = damage->mKind;
                if (kind == 0) {
                    v = 7;
                    return (EnemyReactionKind)v;
                }
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if (kind == 5) {
                    sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.3f);
                } else if (kind == 8) {
                    sPlayerMgr2->startHammerRecoil(&mPosition, 0.3f);
                }
            }
        } else {
            s8 kind2 = damage->mKind;
            if ((kind2 == 9 || kind2 == 0xA) && damage->mDamage == 0) {
                if (mBounceTimer != 0) goto L2F;
                playSE(sead::SafeString("SE_BlackShueyes_BOYOYON"), NULL);
                mIsBounceBig = false;
                mBounceTimer = 0xF;
                startInvalidEffect(mHit);
                goto L2F;
            }
        }
        return cRT_SmallKnockBack;
    }
L2F:;
    v = 0;
    return (EnemyReactionKind)v;
}

void BlackShueyesBallGroup::shootBalls()
{
    s32 delays[4];
    if (mFormation.mIsActive) {
        copy<3>(delays, (void*)data_006957E8);
        for (s32 i = 0; (u32)i < 3; i++) {
            Actor* actor = sActorMgr->mTable.findById(mBallIds[safeIndex(i, 3)]);
            Actor* actor2 = actor;
            actor = sead::DynamicCast<ObjBlackShueyesBall>(actor);
            Actor* actor3 = actor;
            if (actor3) {
                ((ObjBlackShueyesBall*)actor3)->shoot(delays[i] + (mIsMain ? 0 : 0x1E));
                mShotBallNum++;
            }
        }
    }
}

void BlackShueyesBallGroup::updateTriangle()
{
    ActorModel* triangleModel = mTriangleModel;
    if (!triangleModel) return;
    if (triangleModel->mIsVisible) {
        triangleModel->mFlags |= 0x40000000;
        makeIdentity(&triangleModel->mMatrix);
        s32 triangleTimer = mTriangleTimer;
        f32 alpha = 0.0f;
        if (triangleTimer != 0) {
            mTriangleTimer = triangleTimer - 1;
            f32 framesLeft = (f32)(triangleTimer - 1);
            if (!(framesLeft <= alpha)) alpha = framesLeft >= 20.0f ? 255.0f : 255.0f * (framesLeft - alpha) / 20.0f + alpha;
        }
        mTriangleModel->setMaterialAlpha(0, 1, (u8)toUInt(alpha));
    }
    mTriangleModel->updateMatrix();
}

void BlackShueyesBallGroup::destroyBalls()
{
    s32 i = 0;
    s32 v = i;
    do {
        Actor* actor = sActorMgr->mTable.findById(mBallIds[safeIndex(i, 3)]);
        actor = sead::DynamicCast<ObjBlackShueyesBall>(actor);
        if (actor) {
            actor->mIsDead = true;
            mBallIds[safeIndex(i, 3)] = v;
        }
        i++;
    } while ((u32)i < 3);
    mShotBallNum = v;
    mFormation.changeState(cBlackShueyesFormationState_Ring, mOwner);
    mFormation.mIsActive = v;
}

static s32 constructHandles(s32* handles, s32 num)
{
    for (s32 i = 0; i < num; ++i) constructActorHandle(&handles[i]);
    return num;
}

BlackShueyesBallGroup::BlackShueyesBallGroup(EnemyBlackShueyes* owner, bool isMain)
    : mOwner((constructHandles(mBallIds, 3), owner)),
      mFormation(owner, isMain),
      mTriangleShape(NULL),
      mTriangleCollider(NULL),
      mTriangleModel(NULL),
      mCalculatedMask(0),
      mTriangleTimer(0),
      mShotBallNum(0),
      mIsMain(isMain)
{
    mJointCallback.mOwner = owner;
    mJointCallback.mTopJoint = -1;
    mJointCallback.mLeftJoint = -1;
    mJointCallback.mRightJoint = -1;
    mJointCallback.mIsMain = isMain;

    CollisionShapeSphere* sphere = (CollisionShapeSphere*)owner->createShape(2);
    sphere->mPosition = sead::Vector3f::zero;
    sphere->mRadius = 0.5f;
    sphere->update();
    mTriangleShape = sphere;
    mTriangleCollider = new Collider();
    HitAttr* hitAttr = owner->getHitAttr(2);
    s32 ownerId = owner->mId;
    initCollider(mTriangleCollider, mTriangleShape, hitAttr, &ownerId, owner->mRoom, NULL, 0x100);
    mTriangleCollider->mIsEnabled = false;

    owner->mTriangleHeap.create(false);
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    sead::Heap* triangleHeap = owner->mTriangleHeap.mHeap;
    sead::Heap* previousHeap = triangleHeap != NULL ? sHeapMgr->setCurrentHeap(triangleHeap) : cUnchanged;
    mTriangleModel = owner->createModelByName("BlackShueyes_Triangle", 1, 3, false, 1, 0);
    mTriangleModel->setMaterialFlag400(1, 0);
    s32 topJoint = mTriangleModel->findJoint("top");
    s32 leftJoint = mTriangleModel->findJoint("left");
    s32 rightJoint = mTriangleModel->findJoint("right");
    if (topJoint != 0xFFFF && leftJoint != 0xFFFF && rightJoint != 0xFFFF) {
        mJointCallback.mTopJoint = topJoint;
        mJointCallback.mLeftJoint = leftJoint;
        mJointCallback.mRightJoint = rightJoint;
        mTriangleModel->mSkeletonState->mTransforms[topJoint].mFlags |= 0x10;
        mTriangleModel->mSkeletonState->mTransforms[leftJoint].mFlags |= 0x10;
        mTriangleModel->mSkeletonState->mTransforms[rightJoint].mFlags |= 0x10;
        mTriangleModel->mJointCallback = (JointCallback*)&mJointCallback;
        mTriangleModel->setMeshVisible(false, 0);
        mTriangleModel->setMeshVisible(false, 1);
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
}

void EnemyBlackShueyes::calc()
{
    sead::Vector3f direction;
    s32 pulseKind;
    StateMachine<EnemyBlackShueyes>::Execute* p;
    s32 v3;
    if (!mIsMelting) {
        xlink::EventELink* event = mMeltEffect.mEvent;
        if (event && event->mId == mMeltEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) == 0 && (flags & 64) == 0) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) goto L2E;
            }
            nw::eft::EmitterSet* emitterSet2 = event->mEffect.mEmitterSet;
            if (emitterSet2 && event->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
    }
L2E:;
    s32 fireInvincibleTimer = mFireInvincibleTimer;
    if (fireInvincibleTimer != 0) mFireInvincibleTimer = fireInvincibleTimer - 1;
    mIsMelting = false;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 0xD && state != 0xE) {
            s8 state2 = mStateMachine.mState;
            StateMachine<EnemyBlackShueyes>::Execute* execute = mStateMachine.mExecute;
            p = &execute[state2];
            s32 v2 = field<s32>(execute, state2 * 8 + 0x4);
            v3 = (s32)((u8*)mStateMachine.mOwner + (v2 >> 1));
            if ((v2 & 1) == 0) goto L5A;
        } else if ((mEnemyFlags & 128) == 0) {
            s8 state3 = mStateMachine.mState;
            StateMachine<EnemyBlackShueyes>::Execute* execute2 = mStateMachine.mExecute;
            p = &execute2[state3];
            s32 v4 = field<s32>(execute2, state3 * 8 + 0x4);
            v3 = (s32)((u8*)mStateMachine.mOwner + (v4 >> 1));
            if ((v4 & 1) == 0) goto L5A;
        } else if (!checkReaction(0, NULL)) {
            s8 state4 = mStateMachine.mState;
            StateMachine<EnemyBlackShueyes>::Execute* execute3 = mStateMachine.mExecute;
            p = &execute3[state4];
            s32 v6 = field<s32>(execute3, state4 * 8 + 0x4);
            v3 = (s32)((u8*)mStateMachine.mOwner + (v6 >> 1));
            if ((v6 & 1) == 0) goto L5A;
        } else {
            mStateMachine.change(cState_Reaction);
            s8 state5 = mStateMachine.mState;
            StateMachine<EnemyBlackShueyes>::Execute* execute4 = mStateMachine.mExecute;
            p = &execute4[state5];
            s32 v9 = field<s32>(execute4, state5 * 8 + 0x4);
            v3 = (s32)((u8*)mStateMachine.mOwner + (v9 >> 1));
            if ((v9 & 1) == 0) goto L5A;
        }
        p = (StateMachine<EnemyBlackShueyes>::Execute*)(field<s32>(p, 0x0) + field<s32>(v3, 0x0));
    L5A:;
        ((void (*)(s32))field<s32>(p, 0x0))(v3);
        EventPlayer* events = mStateMachine.mEvents;
        s32 stateFrames = (s32)mStateMachine.mTimer + 1;
        mStateMachine.mTimer = stateFrames;
        if (events) events->update(true, (f32)(u32)stateFrames);
        mMainBalls.mCalculatedMask = 0;
        BlackShueyesFormationState state6 = mMainBalls.mFormation.mState;
        BlackShueyesFormationStateInfo* mainStateEntry = &sBlackShueyesFormationStates[state6];
        EnemyBlackShueyes* owner = mMainBalls.mOwner;
        chaseRate(&mMainBalls.mFormation.mTurnSpeed, mMainBalls.mFormation.mTargetTurnSpeed, 0x123456, 0x7FFFFFFF, 0.2f);
        if (mainStateEntry->mCalc[0] == 0) {
            s32 calc = mainStateEntry->mCalc[1];
            if ((calc & 1) == 0 || calc == 0) goto L88;
        }
        pcall<void>((&mMainBalls.mFormation), (void*)mainStateEntry->mCalc, (s32)owner);
    L88:;
        mSubBalls.mCalculatedMask = 0;
        BlackShueyesFormationState state7 = mSubBalls.mFormation.mState;
        EnemyBlackShueyes* owner2 = mSubBalls.mOwner;
        BlackShueyesFormationStateInfo* subStateEntry = &sBlackShueyesFormationStates[state7];
        chaseRate(&mSubBalls.mFormation.mTurnSpeed, mSubBalls.mFormation.mTargetTurnSpeed, 0x123456, 0x7FFFFFFF, 0.2f);
        if (subStateEntry->mCalc[0] == 0) {
            s32 calc2 = subStateEntry->mCalc[1];
            if ((calc2 & 1) == 0 || calc2 == 0) goto LA5;
        }
        pcall<void>((&mSubBalls.mFormation), (void*)subStateEntry->mCalc, (s32)owner2);
    LA5:;
        updateAttackDirection(&mVelocity);
        move();
        updateCollision();
        if (mTiltsWithGround) {
            makeVector(&direction, mAngle, 1.0f);
            direction.y = 0.0f;
            chaseRate(&mPitch, sWorldRenderer->getTiltAngle(&direction, 1.0f, 0.5f), 0xB60B60, 0x38E38E3, 0.4f);
        }
        updateShadowOffset();
        mShadowScale = mBoxShadowScale;
        updateModel(NULL, 0);
        updateBoxModel();
        updateBoxShape();
        updateBoxShadow();
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2 && (u8)mStateMachine.mState != cState_Hide) {
            MainCamera* camera = sCameraMgr2->mCamera;
            if (camera) camera->addFocus(&mPosition, 1);
        }
        s16 life = mLife;
        if ((u32)mFastPulseLife < (u32)life) {
            if ((u32)mPulseLife < (u32)life) return;
            pulseKind = 1;
            if (life > 0) goto LE8;
        } else {
            pulseKind = 2;
            if (life > 0) goto LE8;
        }
        pulseKind = 0;
    LE8:;
        mPulseKind = pulseKind;
    }
}

EnemyBlackShueyes::~EnemyBlackShueyes()
{

}

BlackShueyesBallFormation::BlackShueyesBallFormation(EnemyBlackShueyes* boss, bool isMain)
{
    f32 x;
    mState = cBlackShueyesFormationState_Ring;
    mCenter.x = 0.0f;
    mCenter.y = 0.0f;
    mCenter.z = 0.0f;
    mTarget.x = 0.0f;
    mTarget.y = 0.0f;
    mTarget.z = 0.0f;
    mStartTurnSpeed = 0;
    mAngle = 0x2AAAAAAA;
    mAngleStep = 0x55555555;
    mTargetAngle = 0;
    mSavedAngle = 0;
    s32 sBlackShueyesRingSpeed2 = sBlackShueyesRingSpeed;
    mTurnSpeed = sBlackShueyesRingSpeed2;
    mTargetTurnSpeed = sBlackShueyesRingSpeed2;
    mRadius = 2.8f;
    mTargetRadius = 6.0f;
    mTimer = 0;
    mTurnsToTarget = false;
    mTurnsForTriangle = false;
    mIsMain = isMain;
    mIsActive = false;
    mIsDone = false;
    mIsCanceled = false;
    mAlignsWithMain = false;
    mCenter = boss->mPosition;
    mCenter.y = boss->mStartPosition.y;
    changeState(cBlackShueyesFormationState_Ring, boss);
    if (!isMain) mAngle += (s32)(s32)0x80000000;
}

void EnemyBase::updateAttackDirection(sead::Vector3f* velocity)
{
    sead::Vector3f direction2;
    sead::Vector3f direction;
    if (mAttack) {
        direction = *velocity;
        direction.y = 0.0f;
        direction.normalize();
        Collider* attack = mAttack;
        attack->mAttr.mAttackDirection = direction;
    }
    if (mAttack2) {
        direction2 = *velocity;
        direction2.y = 0.0f;
        direction2.normalize();
        Collider* attack2 = mAttack2;
        attack2->mAttr.mAttackDirection = direction2;
    }
}
