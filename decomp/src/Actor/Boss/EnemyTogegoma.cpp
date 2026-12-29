#include "Actor/Boss/EnemyTogegomaParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossDieStep.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyTogegoma.hpp"
#include "Actor/Boss/EnemyTogegomaDelegate.hpp"
#include "Actor/Boss/EnemyTogegomaState.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/TogegomaPhase.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/HookShotReturn.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjIcicle.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069ADEC;
extern s32 data_0069ADF0;
extern s32 data_0069ADF4;
extern s32 data_0069ADF8;
extern f32 sTogegomaBounceScales[11];

bool EnemyTogegoma::damageDisk(s32 damage)
{
    s32 isKnocked;
    mSwaySpeedRate = 5.0f;
    if (mKnockTimer != 0) {
        isKnocked = 0;
    } else {
        mKnockTimer = 0x19;
        mKnockAngle = getAngleTo(&mCoreShape->mPosition, sPlayerMgr->mPlayerPosition, 0) + (s32)(s32)0x80000000;
        s32 diskDamage = (u16)(mDiskDamage + damage);
        mDiskDamage = diskDamage;
        if ((u32)diskDamage >= 0x14) {
            mKnockTimer = 0x1E;
            mStateMachine.change(cState_Knockdown);
        }
        isKnocked = 1;
    }
    return isKnocked;
}

void EnemyTogegoma::executeReady()
{
    s32 effect[2];
    if ((s32)mStateMachine.mTimer == (mLowerDiskNum << 3) + 0x5F) mStateMachine.change(cState_Move);
    if ((s32)mStateMachine.mTimer == (mLowerDiskNum << 3) + 0x3C) {
        xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
        if (elink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), elink, "Redy");
    }
    Animator* animator = mAnimator;
    s32 v5 = 0;
    f32 endFrame = animator->mTracks->mEndFrame;
    if (animator->mTrackNum > 0) {
        do {
            AnimTrack* tracks = animator->mTracks;
            if ((u32)animator->mTrackNum > (u32)v5) tracks = &tracks[v5];
            f32* p = &tracks->mFrame;
            if (!(1.0f >= 0.0f) && endFrame == 0.0f) {
                f32 p2 = p[3];
                p[1] = p2;
                *p = p2;
            } else {
                p[1] = endFrame;
                *p = endFrame;
            }
            v5++;
            p[2] = 1.0f;
            p[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        } while (animator->mTrackNum > v5);
    }
}

void EnemyTogegoma::executeDamage()
{
    s32 isBright = 1;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L3E;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L3E;
        }
        if (mLife > 0) {
            mStateMachine.change(cState_Stun);
            goto L4B;
        }
        TogegomaPhase phase = mPhase;
        mLife = 0x14;
        if (phase == cTogegomaPhase_FiveDisks) {
            mStateMachine.change(cState_Die);
            goto L4B;
        }
        mStateMachine.change(cState_JumpSt);
        AnimRequest animRequest(1, 0, false);
        mEyeAnimator->play(&animRequest);
        mIsEyeShut = true;
        goto L4B;
    }
L3E:;
    if ((s32)mStateMachine.mTimer < 0x1E && (s32)((u32)sSceneMgr->mFrame % 6) == 0) isBright = mIsBright ? 0 : 1;
L4B:;
    if ((mLife <= 0 && mPhase == cTogegomaPhase_FiveDisks) || mIsBright == isBright) return;
    setBright(isBright);
}

void EnemyTogegoma::executeFreeze()
{
    f32 f1;                                                 // the declaration lacks this one
    f32 x;
    u16 shakeDelay = mShakeDelay;
    if (shakeDelay != 0) {
        mShakeDelay = shakeDelay - 1;
    } else {
        u32 time = mFreezeTimer.mTime;
        u32 duration = mFreezeTimer.mDuration;
        if (time < duration) {
            u32 v3 = duration;
            s32 v4 = 0;
            if ((s32)v3 != v4) {
                v3 = (s32)time + 1;
                v4 = 0;
                if ((s32)v3 != v4) goto L11;
            }
            f1 = 0.0f;
        L11:;
            mFreezeTimer.mTime = (s32)time + 1;
            if ((s32)v3 != v4) f1 = duration <= (s32)time + 1 ? 1.0f : (f32)(u32)((s32)time + 1) * mFreezeTimer.mRate;
            if (f1 >= 0.15f) {
                if (f1 <= 0.7f) {
                    mShakeRate = 1.0f;
                } else {
                    s32 remainingFrames = toInt((1.0f - f1) * (f32)(u32)duration);
                    if (remainingFrames <= 1) remainingFrames = 1;
                    f32 shakeRate = mShakeRate;
                    mShakeRate = shakeRate + (0.0f - shakeRate) * (1.0f / (f32)remainingFrames);
                }
            } else {
                s32 remainingFrames2 = toInt((0.15f - f1) * (f32)(u32)duration);
                if (remainingFrames2 <= 1) remainingFrames2 = 1;
                f32 shakeRate2 = mShakeRate;
                mShakeRate = shakeRate2 + (1.0f - shakeRate2) * (1.0f / (f32)remainingFrames2);
            }
            s32 shakeAngle = mShakeAngle;
            f32* sinCos = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
            f32 shake = (*sinCos + sinCos[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.048f * mShakeRate;
            mShakeOffset.z = shake;
            mShakeOffset.x = shake;
            mShakeOffset.y = 0.0f;
            mShakeAngle = shakeAngle + 0x35555520;
            return;
        }
        mStateMachine.change(cState_Ready);
    }
}

void EnemyTogegoma::executeJumpEd()
{
    mBossEvent.update();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Transform);
        mTopAttack.mIsEnabled = false;
    }
}

void EnemyTogegoma::executeJumpSt()
{
    if ((s32)mStateMachine.mTimer == 0xA) {
        mBossEvent.mCameraMode = cBossCameraMode_Target;
        mBossEvent.mCameraTarget = &mCameraTarget;
        mBossEvent.start(-1, -1, false);
    }
    if ((s32)mStateMachine.mTimer >= 0xA) mBossEvent.update();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L38;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L38;
        }
        mStateMachine.change(cState_JumpEd);
        mPosition = mJumpTarget;
        mTopAttack.mIsEnabled = false;
        return;
    }
L38:;
    mPosition.setAdd(mPosition, mVelocity);
    mVelocity.y -= 0.06f;
}

void EnemyTogegoma::postCalc(s32 result)
{
    if ((u8)mStateMachine.mState != cState_Wait) sCameraMgr->mCamera->addFocus(&mPosition, 1);
    Actor::postCalc(result);
}

void EnemyTogegoma::enterDie()
{
    sead::Vector3f cameraTarget;
    cameraTarget.setAdd(mPosition, sTogegomaDieCameraOffset);
    mCameraTarget = cameraTarget;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mCameraTarget;
    mBossEvent.startDie();
}

void EnemyTogegoma::executeTornado()
{
    moveForward();
    mSpeed *= 0.97f;
    chaseRate(&mMoveAngle, getAngleTo(&mCoreShape->mPosition, sPlayerMgr->mPlayerPosition, 0), 0xB60B60, 0x7FFFFFFF, 0.05f);
    if (mRideFrames > 5) {
        mStateMachine.change(cState_Ride);
        mSpeed = 0.0f;
        return;
    }
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer >= 0x69) {
        mStateMachine.change(cState_Stun);
        return;
    }
    if ((s32)timer >= 0x3C) mSpeed = 0.0f;
}

void EnemyTogegoma::createShadowModel()
{
    s32 arg[15];
    mShadow = createShadow(0);
    ModelData* modelData = sShadowMgr->getModel(6, mProfile->mModelResources[1]);
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = modelData;
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mSource = NULL;
    ((ModelCreateArg*)arg)->mFlags = 0;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->unk1D = 1;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)arg));
    mShadowModel = actorModel;
    actorModel->mTiltBackRate = 0.0f;
    mShadowModel->mTiltFrontRate = 0.0f;
    mShadow->mVolume->setModel(mShadowModel);
    updateShadow();
}

// An arrow is used up and an icicle breaks on the eye.
bool EnemyTogegoma::onCoreHit(ContactInfo* contact)
{
    if (mHit->add(mHitAttr, contact)) {
        startHookShotReturn(contact);
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mHitKind == cHitKind_Arrow) {
            Actor* arrow = sActorMgr->mTable.findById(contact->mOtherId);
            if (arrow) arrow->mIsDead = true;
        }
        ColliderAttr* otherAttr2 = contact->mOtherAttr;
        if (otherAttr2 && otherAttr2->mHitKind == cHitKind_Ice) {
            Actor* ice = sActorMgr->mTable.findById(contact->mOtherId);
            if (ice) {
                ObjIcicle* objIcicle = sead::DynamicCast<ObjIcicle>(ice);
                if (objIcicle) objIcicle->shatter(true);
            }
        }
    }
    return false;
}

void EnemyTogegoma::updateEye()
{
    sead::Matrix34f rotation;
    sead::Matrix34f matrix;
    sead::Vector3f offset;
    f32 x;
    if ((u8)mStateMachine.mState != cState_Freeze) {
        s32 angleToPlayer = getAngleTo(&mCoreShape->mPosition, sPlayerMgr->mPlayerPosition, 0);
        s8 state = mStateMachine.mState;
        if (state != 7 && state != 9 && state != 0 && state != 1 && state != 2 && state != 3) {
            if (state == 4) {
                u32 timer = mStateMachine.mTimer;
                mEyeAngle = (s32)timer >= 0x32 ? mEyeAngle + 0xAAAAAA0 : mEyeAngle - toInt((50.0f - (f32)(s32)timer) * 0.02f * 59652320.0f);
            } else {
                chaseRate(&mEyeAngle, angleToPlayer, 0x16C16C1, 0x7FFFFFFF, 0.1f);
            }
        }
        f32* sinCos = &sSinCosTable[((u32)angleToPlayer >> 0x18) * 4];
        f32 directionX = *sinCos + sinCos[1] * ((f32)(u32)(angleToPlayer & 0xFFFFFF) * 5.9604645e-8f);
        mTopAttack.mAttr.mAttackDirection.x = directionX;
        mTopAttack.mAttr.mAttackDirection.y = 0.0f;
        f32 x4 = sinCos[2] + sinCos[3] * ((f32)(u32)(angleToPlayer & 0xFFFFFF) * 5.9604645e-8f);
        mTopAttack.mAttr.mAttackDirection.z = x4;
        mBodyAttack.mAttr.mAttackDirection.x = directionX;
        mBodyAttack.mAttr.mAttackDirection.y = 0.0f;
        mBodyAttack.mAttr.mAttackDirection.z = x4;
        s32 eyeAngle = mEyeAngle;
        s32 eyeJoint = mEyeJoint;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        makeMatrixY(&rotation, eyeAngle, &offset);
        nn::math::MTX34Copy(&matrix, &mModel->mSkeletonState->mTransforms[eyeJoint].mMatrix);
        multiplyMatrix(&matrix, &rotation, &matrix);
        f32 m = matrix.m[0][1];
        f32 m2 = matrix.m[0][2];
        f32 m3 = matrix.m[0][3];
        f32 m4 = matrix.m[1][0];
        f32 m5 = matrix.m[1][1];
        f32 m6 = matrix.m[1][2];
        f32 m7 = matrix.m[1][3];
        H3dBoneTransform* eyeTransform = &mModel->mSkeletonState->mTransforms[eyeJoint];
        eyeTransform->mMatrix.m[0][0] = matrix.m[0][0];
        eyeTransform->mMatrix.m[0][1] = m;
        eyeTransform->mMatrix.m[0][2] = m2;
        eyeTransform->mMatrix.m[0][3] = m3;
        eyeTransform->mMatrix.m[1][0] = m4;
        eyeTransform->mMatrix.m[1][1] = m5;
        eyeTransform->mMatrix.m[1][2] = m6;
        eyeTransform->mMatrix.m[1][3] = m7;
        copy<4>((void*)eyeTransform->mMatrix.m[2], (void*)matrix.m[2]);
        eyeTransform->mFlags &= ~0xC000000;
    }
}

void EnemyTogegoma::updateShadow()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f offset;
    sead::Quatf quatf;
    sead::Matrix33f rotation;
    sead::Matrix34f matrix;
    sead::Vector3f up;
    f32 x;
    f32 m;
    f32 y;
    f32 z;
    nn::math::MTX34Copy(&matrix, (sead::Matrix34f*)((u8*)mModel->mSkeletonState->mMatrices + 0x90));
    up.x = matrix.m[0][1];
    up.y = matrix.m[1][1];
    up.z = matrix.m[2][1];
    up.normalize();
    if (!makeVectorRotation(&quatf, &up, &sead::Vector3f::ey)) {
        rotation.m[0][0] = 1.0f;
        rotation.m[0][1] = 0.0f;
        rotation.m[0][2] = 0.0f;
        rotation.m[1][0] = 0.0f;
        rotation.m[1][1] = 1.0f;
        rotation.m[1][2] = 0.0f;
        rotation.m[2][0] = 0.0f;
        rotation.m[2][1] = 0.0f;
        rotation.m[2][2] = 1.0f;
    } else {
        makeMatrix(&rotation, &quatf);
    }
    m = matrix.m[0][0];
    f32 m2 = rotation.m[0][0];
    f32 m3 = matrix.m[0][1];
    f32 m4 = rotation.m[1][0];
    f32 m5 = matrix.m[0][2];
    f32 m6 = rotation.m[2][0];
    f32 m7 = rotation.m[2][1];
    f32 m8 = matrix.m[1][0];
    f32 m9 = matrix.m[1][1];
    f32 m10 = matrix.m[1][2];
    f32 m11 = rotation.m[0][1];
    f32 m12 = rotation.m[1][1];
    f32 m13 = matrix.m[2][0];
    f32 m14 = rotation.m[2][2];
    f32 m15 = matrix.m[2][1];
    f32 m16 = matrix.m[2][2];
    f32 m17 = rotation.m[0][2];
    f32 m18 = rotation.m[1][2];
    matrix.m[2][0] = m6 * m + m7 * m8 + m14 * m13;
    matrix.m[2][1] = m6 * m3 + m7 * m9 + m14 * m15;
    matrix.m[2][2] = m6 * m5 + m7 * m10 + m14 * m16;
    matrix.m[0][0] = m2 * m + m11 * m8 + m17 * m13;
    matrix.m[0][1] = m2 * m3 + m11 * m9 + m17 * m15;
    matrix.m[0][2] = m2 * m5 + m11 * m10 + m17 * m16;
    matrix.m[1][0] = m4 * m + m12 * m8 + m18 * m13;
    matrix.m[1][1] = m4 * m3 + m12 * m9 + m18 * m15;
    matrix.m[1][2] = m4 * m5 + m12 * m10 + m18 * m16;
    ActorModel* shadowModel = mShadowModel;
    shadowModel->mFlags |= 0x40000000;
    copyMatrix(&shadowModel->mMatrix, &matrix);
    f32 shadowScale = mShadowScale;
    y = sTogegomaShadowScale.y;
    ActorModel* shadowModel2 = mShadowModel;
    f32 scaleX = sTogegomaShadowScale.x * shadowScale;
    f32 scaleZ = sTogegomaShadowScale.z * shadowScale;
    shadowModel2->mFlags |= 0x40000000;
    shadowModel2->mScale.x = scaleX;
    shadowModel2->mScale.y = y;
    shadowModel2->mScale.z = scaleZ;
    ActorModel* shadowModel3 = mShadowModel;
    vector.setMul(sead::Vector3f::ey, 0.0f);
    offset = vector;
    vector2.setAdd(mPosition, offset);
    f32 y2 = vector2.y;
    z = vector2.z;
    u32 flags = shadowModel3->mFlags;
    shadowModel3->mMatrix.m[0][3] = vector2.x;
    shadowModel3->mMatrix.m[1][3] = y2;
    shadowModel3->mMatrix.m[2][3] = z;
    shadowModel3->mFlags = flags | 0x40000000;
    mShadowModel->updateMatrix();
}

// How far a disk turns this frame while the top gets ready: back for 50 frames, then at full speed, and the lower the disk, the later.
s32 EnemyTogegoma::getReadySpin(s32 delay, f32 speed)
{
    s32 spin;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer < delay + 0xF) {
        spin = 0;
    } else {
        s32 spinFrames = timer - (delay + 0xF);
        if (spinFrames < 0x32) {
            spin = (s32)(s32)0xFE93E93F;
        } else if (spinFrames >= 0x3C) {
            spin = toInt(speed);
        } else {
            s32 v3 = (s32)(((s64)0x66666667 * ((0x3C - spinFrames) * (s32)0xFE93E93F)) >> 32);
            spin = (v3 >> 2) - (v3 >> 0x1F);
        }
    }
    return spin;
}

bool EnemyTogegoma::onBodyHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr;
    if (mHit->add(mHitAttr, contact)) {
        startHookShotReturn(contact);
        if (mLowerDiskNum != 0) {
            s8 state = mStateMachine.mState;
            if (state != 0xF && state != 16) goto L39;
        }
        otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mHitKind == cHitKind_Fire) {
            Actor* fire = sActorMgr->mTable.findById(contact->mOtherId);
            if (fire) {
                ObjFirePillar* objFirePillar = sead::DynamicCast<ObjFirePillar>(fire);
                if (objFirePillar) objFirePillar->startFadeout();
            }
        }
    L39:;
        if (!mKeepsArrows) {
            ColliderAttr* otherAttr2 = contact->mOtherAttr;
            if (otherAttr2 && otherAttr2->mHitKind == cHitKind_Arrow) {
                Actor* arrow = sActorMgr->mTable.findById(contact->mOtherId);
                if (arrow) arrow->mIsDead = true;
            }
        }
        ColliderAttr* otherAttr3 = contact->mOtherAttr;
        if (otherAttr3 && otherAttr3->mHitKind == cHitKind_Ice) {
            Actor* ice = sActorMgr->mTable.findById(contact->mOtherId);
            if (ice) {
                ObjIcicle* objIcicle = sead::DynamicCast<ObjIcicle>(ice);
                if (objIcicle) objIcicle->shatter(true);
            }
        }
    }
    return false;
}

void EnemyTogegoma::findJoints()
{
    mEyeJoint = mModel->findJoint("eye");
    mDown01Joint = mModel->findJoint("down01");
    mBody01Joint = mModel->findJoint("body01");
    mDown02Joint = mModel->findJoint("down02");
    mBody02Joint = mModel->findJoint("body02");
    mBody03Joint = mModel->findJoint("body03");
    mBody04Joint = mModel->findJoint("body04");
}

void EnemyTogegoma::exitReady(s32 next)
{
    mTopAttack.mIsEnabled = false;
    mIsSwaying = true;
    field<f32>(mBodyShape, 0x60) = 5.0f;
    field<f32>(mBodyShape, 0x58) = 5.0f;
}

void EnemyTogegoma::enterReady()
{
    s32 v = 0;
    mMoveAngle = ((u32)(getAngleTo(&mCoreShape->mPosition, sPlayerMgr->mPlayerPosition, 0) + 0x40000000) >> 0x1E << 0x1E) + (s32)(s32)0xE0000000;
    mSpinsSlowly = v;
    if (mLowerDiskNum == 0) v = 1;
    mKeepsArrows = v;
}

void EnemyTogegoma::executeKnockdown()
{
    sead::Vector3f diskPosition;
    s32 effect[3];
    xlink::EventELink* id;
    f32 x;
    s32 isBright = 1;
    if (mKnockTimer == 0) {
        u8 lowerDiskNum = mLowerDiskNum;
        s32 diskJoint = mBody03Joint;
        if (lowerDiskNum == 1) {
            diskJoint = mBody02Joint;
        } else if (lowerDiskNum == 2) {
            diskJoint = mDown02Joint;
        } else if (lowerDiskNum == 3) {
            diskJoint = mBody01Joint;
        } else if (lowerDiskNum == 4) {
            diskJoint = mDown01Joint;
        }
        sead::Matrix34f* diskMatrix = &mModel->mSkeletonState->mMatrices[diskJoint];
        diskPosition.x = diskMatrix->m[0][3];
        diskPosition.y = diskMatrix->m[1][3];
        diskPosition.z = diskMatrix->m[2][3];
        xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
        xlink::EventELink* event = NULL;
        if (!elink) {
            id = event;
        } else {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), elink, "PartsBomb");
            event = ((xlink::HandleELink*)effect)->mEvent;
            id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
        }
        if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&diskPosition);
        mDiskDamage = 0;
        mStateMachine.change(cState_Transformdown);
    } else if ((s32)((u32)sSceneMgr->mFrame % 6) == 0) {
        isBright = !mIsBright ? 1 : 0;
    }
    if (mIsBright == isBright) return;
    setBright(isBright);
}

void EnemyTogegoma::executeTransform()
{
    u32 timer = mStateMachine.mTimer;
    if (mPhase == cTogegomaPhase_ThreeDisks) {
        if ((s32)timer != 0x67 && (s32)timer != 0x6B && (s32)timer != 0x96) goto L1B;
    } else if ((s32)timer != 0x5C && (s32)timer != 0x61 && (s32)timer != 0x67 && (s32)timer != 0x6B && (s32)timer != 0x84 && (s32)timer != 0x96) {
        goto L1B;
    }
    mBossEvent.shakeCamera(2);
L1B:;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L3C;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L3C;
        }
        mStateMachine.change(cState_Ready);
        field<f32>(mBodyShape, 0x60) = 5.0f;
        field<f32>(mBodyShape, 0x58) = 5.0f;
        mBossEvent.end();
        mBodyAttack.mIsEnabled = true;
    }
L3C:;
    mBossEvent.update();
}

void EnemyTogegoma::setDiskMatrix(s32 angle, s32 joint, bool isBottom, f32 offsetX, f32 offsetZ)
{
    sead::Matrix34f rotation;
    sead::Vector3f offset;
    sead::Matrix34f matrix;
    f32 x;
    nn::math::MTX34Copy(&matrix, &mModel->mSkeletonState->mTransforms[joint].mMatrix);
    f32 m = matrix.m[1][3];
    offset.x = offsetX;
    offset.y = m;
    offset.z = offsetZ;
    makeMatrixY(&rotation, angle, &offset);
    f32 m2 = rotation.m[0][1];
    f32 m3 = rotation.m[0][2];
    f32 m4 = rotation.m[0][3];
    f32 m5 = rotation.m[1][0];
    f32 m6 = rotation.m[1][1];
    f32 m7 = rotation.m[1][2];
    f32 m8 = rotation.m[1][3];
    H3dBoneTransform* transform = &mModel->mSkeletonState->mTransforms[joint];
    transform->mMatrix.m[0][0] = rotation.m[0][0];
    transform->mMatrix.m[0][1] = m2;
    transform->mMatrix.m[0][2] = m3;
    transform->mMatrix.m[0][3] = m4;
    transform->mMatrix.m[1][0] = m5;
    transform->mMatrix.m[1][1] = m6;
    transform->mMatrix.m[1][2] = m7;
    transform->mMatrix.m[1][3] = m8;
    f32 scale = 1.0f;
    copy<4>((void*)transform->mMatrix.m[2], (void*)rotation.m[2]);
    f32 x10 = scale;
    transform->mFlags &= ~0xC000000;
    if (isBottom) {
        u8 bounceTimer = mBounceTimer;
        if (bounceTimer < 0x23) {
            if (bounceTimer < 32) {
                if (bounceTimer < 0x14) {
                    scale = bounceTimer < 0xB ? sTogegomaBounceScales[bounceTimer] : 0.95f + (f32)(0x14 - bounceTimer) * 0.13099998f * 0.11111111f;
                } else {
                    s32 v4 = (s32)(((s64)0x55555556 * (bounceTimer - 0x14)) >> 32);
                    s32 v5 = v4 - (v4 >> 0x1F);
                    s32 v6 = (u8)(bounceTimer + (v5 - (v5 << 2)) - 0x14);
                    if (v6 == 0) {
                        scale = 0.95f;
                    } else if (v6 != 1) {
                        scale = 1.05f;
                    }
                }
            } else {
                scale = 0.95f + (f32)(bounceTimer - 32) * 0.050000012f * 0.33333334f;
            }
        }
    }
    H3dBoneTransform* transform2 = &mModel->mSkeletonState->mTransforms[joint];
    transform2->mScale.x = scale;
    transform2->mScale.y = x10;
    transform2->mScale.z = scale;
    transform2->mFlags &= ~0x2800000;
}

void EnemyTogegoma::exitFreeze(s32 next)
{
    s32 effect[2];
    f32 x;
    mBodyAttack.mIsEnabled = true;
    resetModelFrozen(mModel);
    mShakeOffset.x = 0.0f;
    mShakeOffset.y = 0.0f;
    mShakeOffset.z = 0.0f;
    xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
    if (elink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), elink, "ReactIceBreak");
    playSE(sead::SafeString("SE_EN_ICE_BREAK"), NULL);
}

void EnemyTogegoma::enterDamage()
{
    if (mLife > 0) {
        u32 random = sPadMgr->mRandom.getU32(3);
        if ((s32)random == 0) {
            AnimRequest animRequest(1, 0xA, false);
            mAnimator->play(&animRequest);
        } else if ((s32)random == 1) {
            AnimRequest animRequest2(2, 0xA, false);
            mAnimator->play(&animRequest2);
        } else {
            AnimRequest animRequest3(3, 0xA, false);
            mAnimator->play(&animRequest3);
        }
        playSE(sead::SafeString("SE_Togegoma_V_DAMAGE"), NULL);
        return;
    }
    mIsSwaying = false;
    if (mStunEffect.isAlive()) {
        xlink::EventELink* event = mStunEffect.mEvent;
        if (event && event->mId == mStunEffect.mId) {
            event->mFlags = event->mFlags & ~0x44 | 8;
            event->killEmitterSet();
        }
    }
    if (mPhase != cTogegomaPhase_FiveDisks) {
        AnimRequest animRequest5(0xA, 0xA, false);
        mAnimator->play(&animRequest5);
        playSE(sead::SafeString("SE_Togegoma_V_DAMAGE"), NULL);
        playSE(sead::SafeString("SE_Togegoma_EYE_JUMP"), NULL);
        return;
    }
    setBright(true);
    playSE(sead::SafeString("SE_Togegoma_V_DIE"), NULL);
    mBossEvent.startDie();
    AnimRequest animRequest4(16, 0xA, false);
    mAnimator->play(&animRequest4);
    mPlaysMaterialAnim = true;
}

void EnemyTogegoma::enterFreeze()
{
    s32 effect[2];
    mShakeDelay = 0x1E;
    mFreezeTimer.mDuration = 0x3C;
    mFreezeTimer.mRate = 0.016666668f;
    mFreezeTimer.mTime = 0;
    mShakeAngle = 0;
    mShakeRate = 0.0f;
    setModelFrozen(mModel);
    if (mStunEffect.isAlive()) {
        xlink::EventELink* event = mStunEffect.mEvent;
        if (event && event->mId == mStunEffect.mId) {
            event->mFlags = event->mFlags & ~0x44 | 8;
            event->killEmitterSet();
        }
    }
    xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
    if (elink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), elink, "ReactIce");
    playSE(sead::SafeString("SE_EN_DAMAGE_ICE"), NULL);
    mBodyAttack.mIsEnabled = false;
}

void EnemyTogegoma::enterJumpEd()
{
    AnimRequest animRequest(0x13, 0xA, false);
    mAnimator->play(&animRequest);
}

void EnemyTogegoma::enterJumpSt()
{
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector5;
    sead::Vector3f vector;
    f32 x;
    mJumpTarget.x = mStartPosition.x;
    mJumpTarget.y = mStartPosition.y;
    f32 z = mStartPosition.z;
    mJumpTarget.z = z;
    x = mJumpTarget.x;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 x2 = playerPosition->x;
    f32 diffZ = playerPosition->z - z;
    if ((x2 - x) * (x2 - x) + diffZ * diffZ < 16.0f) mJumpTarget.x = x2 > x ? x - 4.0f : x + 4.0f;
    mTopAttack.mIsEnabled = true;
    AnimRequest animRequest(0x12, 0xA, false);
    mAnimator->play(&animRequest);
    vector.setSub(mJumpTarget, mPosition);
    vector5 = vector;
    vector2.setMul(vector5, 0.025f);
    f32 x15 = vector2.x;
    mVelocity.z = vector2.z;
    mVelocity.x = x15;
    mVelocity.y = 1.14f;
    if (mPhase == cTogegomaPhase_OneDisk) {
        vector3.setAdd(mJumpTarget, sTogegomaTransformCameraOffset1);
        mCameraTarget = vector3;
    } else {
        vector4.setAdd(mJumpTarget, sTogegomaTransformCameraOffset2);
        mCameraTarget = vector4;
    }
    mBodyAttack.mIsEnabled = false;
}

void EnemyTogegoma::executeOpeningEnd()
{
    if (mBossEvent.updateEntry()) {
        mStateMachine.change(cState_Ready);
        mBodyAttack.mIsEnabled = true;
    }
    Animator* animator = mAnimator;
    s32 v4 = 0;
    f32 endFrame = animator->mTracks->mEndFrame;
    if (animator->mTrackNum > 0) {
        do {
            AnimTrack* tracks = animator->mTracks;
            if ((u32)animator->mTrackNum > (u32)v4) tracks = &tracks[v4];
            f32* p = &tracks->mFrame;
            if (!(1.0f >= 0.0f) && endFrame == 0.0f) {
                f32 p2 = p[3];
                p[1] = p2;
                *p = p2;
            } else {
                p[1] = endFrame;
                *p = endFrame;
            }
            v4++;
            p[2] = 1.0f;
            p[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        } while (animator->mTrackNum > v4);
    }
}

void EnemyTogegoma::executeOpeningPre()
{
    mBossEvent.updateEntry();
    if ((s32)mStateMachine.mTimer >= 0x78) mStateMachine.change(cState_OpeningMain);
}

void EnemyTogegoma::createAnimators()
{
    mAnimator = createAnimator(0x14, true);
    ModelResource* modelResources = mProfile->mModelResources[0];
    for (s32 i = 0; i < 0x14; i++) {
        mAnimator->loadResource_00169688(i, sEnemyTogegomaAnimNames[i], modelResources);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(4, 0xA, false);
    mAnimator->play(&animRequest);
    mAnimator->apply(mModel, 0);
    AnimRequest animRequest2(1, 0xA, false);
    mAnimator->play(&animRequest2);
    mEyeAnimator = createAnimator(2, true);
    for (s32 j = 0; j < 2; j++) {
        mEyeAnimator->loadResource_00169688(j, sEnemyTogegomaEyeAnimNames[j], modelResources);
    }
    mEyeAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest3(1, 0xA, false);
    mEyeAnimator->play(&animRequest3);
    Animator* animator = createAnimator(1, true);
    mMaterialAnimator = animator;
    animator->loadResource(0, sEnemyTogegomaMaterialAnimNames[0], modelResources);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest4(0, 0xA, false);
    mMaterialAnimator->play(&animRequest4);
    mPlaysMaterialAnim = false;
}

void EnemyTogegoma::createCollision()
{
    s32 b404c;
    s32 b304c;
    s32 b204c;
    s32 b104c;
    s32 bc8[3];
    sead::Matrix33f tilt;
    s32 b4c;
    f32 x;
    s32 isSameRotation;
    s32 modelFlags;
    CollisionShape* collisionShape = createShape(0);
    mBodyShape = collisionShape;
    collisionShape->mAttribute = 0xE0;
    mKeepsArrows = true;
    f32 x5 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    field<f32>(mBodyShape, 0x60) = 5.0f;
    field<f32>(mBodyShape, 0x58) = 5.0f;
    field<f32>(mBodyShape, 0x5C) = 1.1f;
    mBodyHalfHeight = 0.55f;
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mPosition.x = x5;
    bodyShape->mPosition.y = y + 0.55f * 0.966f;
    bodyShape->mPosition.z = z - 0.55f * 0.259f;
    mBodyShape->update();
    CollisionShape* bodyShape2 = mBodyShape;
    bodyShape2->mFlags |= 0x100000;
    s32 v4 = data_0069ADEC;
    s32 v5 = data_0069ADF0;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = v4;
    mAttackDelegate.mFunction[1] = v5;
    b4c = mId;
    s16 v6 = mRoom;
    field<s32>(bc8, 0x0) = 0xFFFF;
    initCollider(&mBodyAttack, mBodyShape, mHitAttr, &b4c, v6, (ContactDelegate*)&mAttackDelegate, field<s32>(bc8, 0x0));
    mRideBody = new CollisionBody();
    sead::FormatFixedSafeString<64> string("Actor/Togegoma.kcl");
    mRideBody->loadModel(string);
    makeRotationXYZ(&tilt, (s32)(s32)0xF5555556, 0, 0);
    CollisionModel* model = mRideBody->mModel;
    f32 x23 = tilt.m[0][0] - model->mRotation.m[0][0];
    if (-1.1920929e-7f <= x23 && x23 <= 1.1920929e-7f) {
        f32 x24 = tilt.m[0][1] - model->mRotation.m[0][1];
        if (-1.1920929e-7f <= x24 && x24 <= 1.1920929e-7f) {
            f32 x25 = tilt.m[0][2] - model->mRotation.m[0][2];
            if (-1.1920929e-7f <= x25 && x25 <= 1.1920929e-7f) {
                f32 x26 = tilt.m[1][0] - model->mRotation.m[1][0];
                if (-1.1920929e-7f <= x26 && x26 <= 1.1920929e-7f) {
                    f32 x27 = tilt.m[1][1] - model->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x27 && x27 <= 1.1920929e-7f) {
                        f32 x28 = tilt.m[1][2] - model->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x28 && x28 <= 1.1920929e-7f) {
                            f32 x29 = tilt.m[2][0] - model->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
                                f32 x30 = tilt.m[2][1] - model->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                                    f32 x31 = tilt.m[2][2] - model->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                                        isSameRotation = 1;
                                        goto LB6;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSameRotation = 0;
LB6:;
    if ((isSameRotation ^ 1) != 0) {
        s32 v15 = model->mFlags | 8;
        model->mFlags = v15;
        if (bits(tilt.m[0][0]) == 0x3F800000 && tilt.m[0][1] == 0.0f && tilt.m[0][2] == 0.0f && tilt.m[1][0] == 0.0f && bits(tilt.m[1][1]) == 0x3F800000 && tilt.m[1][2] == 0.0f && tilt.m[2][0] == 0.0f && tilt.m[2][1] == 0.0f && bits(tilt.m[2][2]) == 0x3F800000) {
            model->mRotation.m[0][0] = 1.0f;
            model->mRotation.m[0][1] = 0.0f;
            model->mRotation.m[0][2] = 0.0f;
            model->mRotation.m[1][0] = 0.0f;
            model->mRotation.m[1][1] = 1.0f;
            model->mRotation.m[1][2] = 0.0f;
            model->mRotation.m[2][0] = 0.0f;
            model->mRotation.m[2][1] = 0.0f;
            model->mRotation.m[2][2] = 1.0f;
            modelFlags = v15 & ~4;
        } else {
            copyMatrix(&model->mRotation, &tilt);
            modelFlags = model->mFlags | 4;
        }
        model->mFlags = modelFlags;
    }
    mRideBody->mModel->setPosition(&mPosition);
    mRideBody->update();
    b104c = mId;
    mRideBody->setOwner(&b104c);
    mRideBody->mRoom = (u16)mRoom;
    s32 v23 = data_0069ADF4;
    s32 v24 = data_0069ADF8;
    mTouchDelegate.mOwner = this;
    mTouchDelegate.mFunction[0] = v23;
    mTouchDelegate.mFunction[1] = v24;
    mRideBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    sCollisionMgr->addBody(mRideBody, 3);
    CollisionShape* collisionShape2 = createShape(0);
    mCoreShape = collisionShape2;
    f32 x44 = mPosition.x;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    field<f32>(collisionShape2, 0x60) = 1.7f;
    field<f32>(mCoreShape, 0x58) = 1.7f;
    field<f32>(mCoreShape, 0x5C) = 1.0f;
    mCoreHeight = 2.2f;
    CollisionShape* coreShape = mCoreShape;
    coreShape->mPosition.x = x44;
    coreShape->mPosition.y = y2 + 2.6252f;
    coreShape->mPosition.z = z2 - 2.2f * 0.259f;
    mCoreShape->update();
    CollisionShape* collisionShape3 = createShape(0);
    mCoreWallShape = collisionShape3;
    f32 x53 = mPosition.x;
    f32 y3 = mPosition.y;
    f32 z3 = mPosition.z;
    field<f32>(collisionShape3, 0x60) = 1.7f;
    field<f32>(mCoreWallShape, 0x58) = 1.7f;
    field<f32>(mCoreWallShape, 0x5C) = 8.0f;
    f32 coreHeight = mCoreHeight;
    CollisionShape* coreWallShape = mCoreWallShape;
    coreWallShape->mPosition.x = x53;
    coreWallShape->mPosition.y = y3 + (3.5f + coreHeight * 0.966f);
    coreWallShape->mPosition.z = z3 - coreHeight * 0.259f;
    mCoreWallShape->update();
    mCoreWallShape->mAttribute = 0xE5;
    CollisionBody* coreWallBody = new CollisionBody();
    mCoreWallBody = coreWallBody;
    field<s32>(coreWallBody, 0x18) = (s32)mCoreWallShape;
    mCoreWallBody->update();
    b204c = mId;
    mCoreWallBody->setOwner(&b204c);
    mCoreWallBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCoreWallBody, 3);
    CollisionShape* collisionShape4 = createShape(0);
    mTopShape = collisionShape4;
    f32 x70 = mPosition.x;
    f32 y4 = mPosition.y;
    f32 z4 = mPosition.z;
    field<f32>(collisionShape4, 0x60) = 5.0f;
    field<f32>(mTopShape, 0x58) = 5.0f;
    field<f32>(mTopShape, 0x5C) = 3.0f;
    f32 coreHeight2 = mCoreHeight;
    CollisionShape* topShape = mTopShape;
    topShape->mPosition.x = x70;
    topShape->mPosition.y = y4 + (1.0f + coreHeight2 * 0.966f);
    topShape->mPosition.z = z4 - coreHeight2 * 0.259f;
    mTopShape->update();
    HitAttr* hitAttr = mHitAttr;
    mTopHitAttr = hitAttr;
    b304c = mId;
    s16 room = mRoom;
    field<s32>(bc8, 0x0) = 0xFFFF;
    initCollider(&mTopAttack, mTopShape, hitAttr, &b304c, room, NULL, field<s32>(bc8, 0x0));
    mTopAttack.mIsEnabled = false;
    CollisionShape* collisionShape5 = createShape(0);
    mMoveWallShape = collisionShape5;
    f32 y5 = mPosition.y;
    f32 z5 = mPosition.z;
    f32 x80 = mPosition.x;
    field<f32>(collisionShape5, 0x60) = 5.0f;
    field<f32>(mMoveWallShape, 0x58) = 5.0f;
    field<f32>(mMoveWallShape, 0x5C) = 10.0f;
    CollisionShape* moveWallShape = mMoveWallShape;
    f32 x81 = field<f32>(mBodyShape, 0x5C);
    moveWallShape->mPosition.x = x80;
    moveWallShape->mPosition.y = y5 + 10.0f * 0.483f;
    moveWallShape->mPosition.z = z5 - x81 * 0.1295f;
    mMoveWallShape->update();
    mMoveWallShape->mAttribute = 5;
    CollisionBody* moveWallBody = new CollisionBody();
    mMoveWallBody = moveWallBody;
    field<s32>(moveWallBody, 0x18) = (s32)mMoveWallShape;
    mMoveWallBody->update();
    b404c = mId;
    mMoveWallBody->setOwner(&b404c);
    mMoveWallBody->mRoom = (u16)mRoom;
    mHasMoveWall = false;
}

bool EnemyTogegoma::checkCoreHit()
{
    mHit->clear();
    checkHitInRoom(mCoreShape, (ContactDelegate*)&mCoreHitDelegate, 0x1600, NULL, NULL);
    HitInfo* hit = mHit;
    if (hit->mKindMask == 0 || hit->mDamage == 0) {
        u8 hitCooldown2 = mHitCooldown;
        if (hitCooldown2 != 0) mHitCooldown = hitCooldown2 - 1;
        return false;
    }
    u8 hitCooldown = mHitCooldown;
    if (hitCooldown != 0) {
        mHitCooldown = hitCooldown - 1;
        return false;
    }
    mHitCooldown = 0xA;
    HitKind kind = hit->mKind;
    s32 damage = hit->mDamage;
    if (kind == cHitKind_Hammer || kind == cHitKind_ShockWave) {
        damage = 0xC;
        mHitCooldown = 0x3C;
    } else {
        if (kind != cHitKind_Fire && (kind != cHitKind_Rod || hit->mElement != 1)) {
            if (kind == cHitKind_Lantern) {
                mHitCooldown = 0x1E;
                goto L3A;
            }
            if (kind != cHitKind_Net) goto L3A;
        }
        mHitCooldown = 0x3C;
    }
L3A:;
    s32 life = mLife - damage;
    mLife = life;
    if (hit->mKind != cHitKind_Ice || life <= 0) {
        mStateMachine.change(cState_Damage);
        playDamageEffects(mHit, NULL);
    } else {
        mStateMachine.change(cState_Freeze);
    }
    return true;
}

bool EnemyTogegoma::takePotion()
{
    sead::Vector3f effectPosition2;
    sead::Vector3f effectPosition;
    bool isKnocked;
    f32 x;
    if ((u8)mStateMachine.mState != cState_Move) {
        isKnocked = false;
    } else {
        isKnocked = damageDisk(mPotionDamage);
        if (isKnocked) {
            playSE(sead::SafeString("SE_EN_DAMAGE"), NULL);
            effectPosition = mPosition;
            s32 knockAngle = mKnockAngle;
            f32* sinCos = &sSinCosTable[((u32)knockAngle >> 0x18) * 4];
            effectPosition2.x = effectPosition.x - (*sinCos + sinCos[1] * ((f32)(u32)(knockAngle & 0xFFFFFF) * 5.9604645e-8f)) * 3.0f;
            effectPosition2.y = effectPosition.y + 0.5f;
            s32 knockAngle2 = mKnockAngle;
            f32* p2 = &sSinCosTable[((u32)knockAngle2 >> 0x18) * 4];
            effectPosition2.z = effectPosition.z - (p2[2] + p2[3] * ((f32)(u32)(knockAngle2 & 0xFFFFFF) * 5.9604645e-8f)) * 3.0f;
            createReactCutEffect_002B1510(&effectPosition2, 0.0f);
            isKnocked = true;
        }
    }
    return isKnocked;
}

void EnemyTogegoma::exitTornado(s32 next)
{
    mBodyAttack.mIsEnabled = true;
}

void EnemyTogegoma::enterTornado()
{
    s32 effect[2];
    AnimRequest request(0xB, 0xA, false);
    mAnimator->play(&request);
    if (!mStunEffect.isAlive()) {
        if (!mEventPlayer.mEffects) {
            mStunEffect.mEvent = NULL;
            mStunEffect.mId = 0;
        } else {
            xlink::EventELink* event = mStunEffect.mEvent;
            if (event && event->mId == mStunEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "ReactStun");
            mStunEffect = (*(xlink::HandleELink*)effect);
        }
    }
    mSpeed = 0.15f;
    mIsSwaying = false;
    mBodyAttack.mIsEnabled = false;
}

void EnemyTogegoma::executeOpeningMain()
{
    mBossEvent.updateEntry();
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer == 0x12) mShadowScale = 1.0f;
    if ((s32)timer >= 0x12) {
        if ((s32)timer == 0x12) goto L31;
    } else {
        mShadowScale = (f32)(s32)timer * 0.055555556f;
    }
    if ((s32)timer == 0x14) {
        playSE(sead::SafeString("SE_Togegoma_LAND"), NULL);
        mBossEvent.shakeCamera(2);
    }
    if ((s32)mStateMachine.mTimer == 0x46) {
        playSE(sead::SafeString("SE_Togegoma_LAND"), NULL);
        mBossEvent.shakeCamera(2);
    }
L31:;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_OpeningEnd);
    }
}

void EnemyTogegoma::updateAnims()
{
    if ((u8)mStateMachine.mState != cState_Freeze) mAnimator->update();
    mAnimator->apply(mModel, 0);
    if (!mIsEyeShut) {
        if (mIsEyeOpening) {
            mEyeAnimator->update();
            mEyeAnimator->apply(mModel, 0);
            AnimTrack* tracks = mEyeAnimator->mTracks;
            if (!tracks->mIsLoop) {
                f32 frame = tracks->mFrame;
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (!(frame <= 0.0f)) goto L5C;
                } else if (frame != tracks->mEndFrame) {
                    goto L5C;
                }
                mIsEyeOpening = false;
            }
        }
    } else {
        Animator* eyeAnimator = mEyeAnimator;
        s32 i = 0;
        f32 endFrame = eyeAnimator->mTracks->mEndFrame;
        if (eyeAnimator->mTrackNum > 0) {
            do {
                AnimTrack* tracks2 = eyeAnimator->mTracks;
                if ((u32)eyeAnimator->mTrackNum > (u32)i) tracks2 = &tracks2[i];
                f32* p = &tracks2->mFrame;
                if (!(1.0f >= 0.0f) && endFrame == 0.0f) {
                    f32 p2 = p[3];
                    p[1] = p2;
                    *p = p2;
                } else {
                    p[1] = endFrame;
                    *p = endFrame;
                }
                i++;
                p[2] = 1.0f;
                p[4] = 0.0f;
                tracks2->mIsFrameSet = true;
                tracks2->mIsNew = true;
            } while (eyeAnimator->mTrackNum > i);
        }
        mEyeAnimator->apply(mModel, 1);
    }
L5C:;
    if (!mPlaysMaterialAnim) return;
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
}

void EnemyTogegoma::checkBodyHit()
{
    mHit->clear();
    checkHitInRoom(mBodyShape, (ContactDelegate*)&mBodyHitDelegate, 0x1600, NULL, NULL);
    HitInfo* hit = mHit;
    if (hit->mKindMask == 0) {
        mWasBodyHit = false;
    } else {
        if (hit->mKind == cHitKind_Fire && mKnockTimer == 0) mWasBodyHit = false;
        if (mWasBodyHit != 1) {
            mWasBodyHit = true;
            HitKind kind = hit->mKind;
            if (kind == cHitKind_Tornado && mLowerDiskNum == 0) {
                mStateMachine.change(cState_Tornado);
                return;
            }
            HitKind v6 = kind;
            s32 v7 = 5;
            if (v6 != v7) {
                v6 = kind;
                v7 = 8;
                if (v6 != v7) {
                    v6 = kind;
                    v7 = 0xE;
                }
            }
            if (v6 == v7) {
                s8 state = mStateMachine.mState;
                s32 causesRecoil = 1;
                if (state != 0xF) {
                    if (state != 4) goto L64;
                    if (mLowerDiskNum == 0) goto L83;
                }
                causesRecoil = 0;
            L64:;
                if (mLowerDiskNum != 0 && state == 5) {
                    if (damageDisk(hit->mDamage)) {
                        if (mHit->mKind == cHitKind_Hammer) playSE(sead::SafeString("SE_EN_DAMAGE"), NULL);
                        playDamageEffects(mHit, NULL);
                    }
                    if (mDiskDamage >= 0x14) return;
                }
                if (causesRecoil == 0) return;
            L83:;
                HitInfo* hit2 = mHit;
                HitKind kind2 = hit2->mKind;
                if (kind2 == cHitKind_Sword) {
                    sPlayerMgr->startSwordRecoil(false, 0.6f);
                    return;
                }
                if (kind2 == cHitKind_Net) {
                    if (mLowerDiskNum == 0) {
                        createReactInvalidEffect(&hit2->mPosition);
                        playReflectSound(mHit->mKind, this, 0);
                    }
                    sPlayerMgr->startNetRecoil(&mPosition, 0.6f);
                }
            } else if ((kind == cHitKind_Bomb || kind == cHitKind_Arrow || kind == cHitKind_Fire || kind == cHitKind_ShockWave || kind == cHitKind_SwordBeam || kind == cHitKind_Lantern) && mLowerDiskNum != 0 && (u8)mStateMachine.mState == cState_Move) {
                s32 damage = hit->mDamage;
                if (kind != cHitKind_Fire) {
                    if (kind == cHitKind_ShockWave) {
                        damage = 0xC;
                    } else if (kind == cHitKind_Arrow) {
                        damage = 8;
                    }
                }
                if (damageDisk(damage)) playSE(sead::SafeString("SE_EN_DAMAGE"), NULL);
            }
        }
    }
}

bool EnemyTogegoma::onAttackHit(ContactInfo* contact)
{
    s32 effect[3];
    s32 isPlayer = 0;
    if (isPlayerId(&contact->mOtherId)) {
        if (!sPlayerMgr->isBlinking() && mPlayerHitCooldown == 0) {
            sSoundMgr->playSystemSE("SE_Togegoma_REFLECT_PLAYER", NULL);
            xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
            if (elink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), elink, "Attack");
            mBounceTimer = 0x23;
            mPlayerHitCooldown = 5;
        }
        isPlayer = 1;
    }
    return isPlayer;
}

void EnemyTogegoma::enterKnockdown()
{
    playSE(sead::SafeString("SE_Togegoma_PARTS_OFF"), NULL);
    mIsSwaying = false;
}

void EnemyTogegoma::enterTransform()
{
    mKeepsArrows = true;
    field<f32>(mBodyShape, 0x60) = 8.0f;
    field<f32>(mBodyShape, 0x58) = 8.0f;
    if (mPhase == cTogegomaPhase_OneDisk) {
        AnimRequest animRequest(4, 0xA, false);
        mAnimator->play(&animRequest);
        mLowerDiskNum = 2;
        mPhase = cTogegomaPhase_ThreeDisks;
    } else {
        AnimRequest animRequest2(5, 0xA, false);
        mAnimator->play(&animRequest2);
        mLowerDiskNum = 4;
        mPhase = cTogegomaPhase_FiveDisks;
    }
    updateHeight();
    s32 v7 = mModel->findMesh("Eye");
    mModel->setMeshVisible(false, v7);
}

void EnemyTogegoma::executeTransformdown()
{
    if ((s32)mStateMachine.mTimer == 0x14) playSE(sead::SafeString("SE_Togegoma_PARTS_BOUND"), NULL);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Ready);
    }
}

void EnemyTogegoma::onTouch(s32* actorId, bool isTouching)
{
    if (isPlayerId(actorId) && !Actor::isPlayerScaled()) mIsRidden = true;
}

void EnemyTogegoma::enterOpeningEnd()
{
    mBossEvent.endEntry();
}

void EnemyTogegoma::enterOpeningPre()
{
    sead::Vector3f cameraTarget;
    cameraTarget.setAdd(mPosition, sTogegomaOpeningCameraOffset);
    mCameraTarget = cameraTarget;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mCameraTarget;
    mBossEvent.startEntry(-1, -1);
}

void EnemyTogegoma::updateShapes()
{
    f32 y;
    f32 z;
    f32 bodyHalfHeight = mBodyHalfHeight;
    CollisionShape* bodyShape = mBodyShape;
    f32 x = mPosition.y + bodyHalfHeight * 0.966f;
    f32 x2 = mPosition.z - bodyHalfHeight * 0.259f;
    bodyShape->mPosition.x = mPosition.x;
    bodyShape->mPosition.y = x;
    bodyShape->mPosition.z = x2;
    mBodyShape->update();
    mRideBody->mModel->setPosition(&mPosition);
    mRideBody->update();
    f32 coreHeight = mCoreHeight;
    y = mPosition.y;
    CollisionShape* coreShape = mCoreShape;
    f32 x11 = mPosition.z - coreHeight * 0.259f;
    coreShape->mPosition.x = mPosition.x;
    coreShape->mPosition.y = y + (0.5f + coreHeight * 0.966f);
    coreShape->mPosition.z = x11;
    mCoreShape->update();
    f32 coreHeight2 = mCoreHeight;
    f32 y2 = mPosition.y;
    CollisionShape* coreWallShape = mCoreWallShape;
    f32 x16 = mPosition.z - coreHeight2 * 0.259f;
    coreWallShape->mPosition.x = mPosition.x;
    coreWallShape->mPosition.y = y2 + (3.5f + coreHeight2 * 0.966f);
    coreWallShape->mPosition.z = x16;
    mCoreWallShape->update();
    mCoreWallBody->update();
    f32 coreHeight3 = mCoreHeight;
    f32 y3 = mPosition.y;
    CollisionShape* topShape = mTopShape;
    f32 x25 = mPosition.z - coreHeight3 * 0.259f;
    topShape->mPosition.x = mPosition.x;
    topShape->mPosition.y = y3 + (1.0f + coreHeight3 * 0.966f);
    topShape->mPosition.z = x25;
    mTopShape->update();
    CollisionShape* moveWallShape = mMoveWallShape;
    z = mPosition.z;
    f32 x30 = mPosition.y + field<f32>(moveWallShape, 0x5C) * 0.483f;
    f32 x31 = field<f32>(mBodyShape, 0x5C);
    moveWallShape->mPosition.x = mPosition.x;
    moveWallShape->mPosition.y = x30;
    moveWallShape->mPosition.z = z - x31 * 0.1295f;
    mMoveWallShape->update();
    mMoveWallBody->update();
}

void EnemyTogegoma::setBright(bool isBright)
{
    s32 b18[2];
    mIsBright = isBright;
    field<u8>(b18, 0x0) = 0xFF;
    field<u8>(b18, 0x4) = 0xFF;
    field<u8>(b18, 0x1) = 0xFF;
    field<u8>(b18, 0x5) = 0xFF;
    field<u8>(b18, 0x2) = 0xFF;
    field<u8>(b18, 0x6) = 0xFF;
    field<u8>(b18, 0x3) = 0xFF;
    field<u8>(b18, 0x7) = 0xB4;
    ActorModel* model = mModel;
    if (model) {
        for (s32 i = 0; model->mMaterialStates->mNum > i; i++) {
            model->setConstantColor(i, 2, isBright ? (u32*)b18 : (u32*)((s32)b18 + 4));
        }
    }
}

void EnemyTogegoma::enterOpeningMain()
{
    mModel->setVisible(true);
    mShadow->setVisible(true);
    mShadowScale = 0.01f;
    AnimRequest animRequest(0xE, 0, false);
    mAnimator->play(&animRequest);
}

// Fits the shapes to the number of disks below the top one.
void EnemyTogegoma::updateHeight()
{
    f32 coreHeight;
    CollisionShape* bodyShape2;
    s32 flags;
    mEventPlayer.setVariation(mLowerDiskNum);
    f32 height = 3.3f;
    switch (mLowerDiskNum) {
    case 0:
        coreHeight = 2.2f;
        height = 1.1f;
        break;
    case 1: case 2:
        coreHeight = 5.4f;
        height = 4.6f;
        break;
    case 3: case 4:
        height = 7.5f;
        mCoreHeight = 8.3f;
        goto L1C;
    default:
        goto L1C;
    }
    mCoreHeight = coreHeight;
L1C:;
    field<f32>(mBodyShape, 0x5C) = height;
    mBodyHalfHeight = height * 0.5f;
    updateShapes();
    CollisionShape* bodyShape = mBodyShape;
    if (mLowerDiskNum == 0) {
        bodyShape->mAttribute = 0xE0;
        bodyShape2 = mBodyShape;
        flags = bodyShape2->mFlags & ~16;
    } else {
        bodyShape->mAttribute = 0x2A0;
        bodyShape2 = mBodyShape;
        flags = bodyShape2->mFlags | 16;
    }
    bodyShape2->mFlags = flags;
}

void EnemyTogegoma::enterTransformdown()
{
    s32 diskNum;
    mKeepsArrows = true;
    field<f32>(mBodyShape, 0x60) = 8.0f;
    field<f32>(mBodyShape, 0x58) = 8.0f;
    u8 lowerDiskNum = mLowerDiskNum;
    if (lowerDiskNum == 4) {
        AnimRequest animRequest(6, 0xA, false);
        mAnimator->play(&animRequest);
        diskNum = 3;
    } else {
        if (lowerDiskNum != 3) {
            if (lowerDiskNum == 2) {
                AnimRequest animRequest3(8, 0xA, false);
                mAnimator->play(&animRequest3);
                mLowerDiskNum = 1;
                goto L34;
            }
            s32 v8 = mModel->findMesh("Eye");
            mModel->setMeshVisible(true, v8);
            AnimRequest animRequest4(9, 0xA, false);
            mAnimator->play(&animRequest4);
            mLowerDiskNum = 0;
            AnimRequest animRequest5(0, 0, false);
            mEyeAnimator->play(&animRequest5);
            mIsEyeShut = false;
            mIsEyeOpening = true;
            goto L34;
        }
        AnimRequest animRequest2(7, 0xA, false);
        mAnimator->play(&animRequest2);
        diskNum = 2;
    }
    mLowerDiskNum = diskNum;
L34:;
    updateHeight();
}

void EnemyTogegoma::takeDalian()
{
    mIsHitByDalian = true;
}

void EnemyTogegoma::startDie()
{
    mStateMachine.change(cState_Die);
}

void EnemyTogegoma::updateModelMatrix()
{
    sead::Vector3f position;
    f32 newSwaySize;
    u8 lowerDiskNum = mLowerDiskNum;
    f32 maxSwaySize = lowerDiskNum == 0 ? 7.0f : (lowerDiskNum == 1 || lowerDiskNum == 2 ? 5.0f : 3.0f);
    f32 swaySpeed = mMaxSpeed * 40.0f;
    if ((u8)mStateMachine.mState != cState_Freeze) {
        if (!mIsSwaying) {
            f32 swaySize = mSwaySize;
            mSwaySize = swaySize + (0.0f - swaySize) * 0.2f;
        } else {
            f32 growth = maxSwaySize * 0.008333334f;
            f32 swaySize2 = mSwaySize;
            if (!(swaySize2 < maxSwaySize)) {
                if (!(swaySize2 > maxSwaySize)) goto L3C;
                newSwaySize = swaySize2 - growth;
                if (newSwaySize <= maxSwaySize || newSwaySize > swaySize2) goto L28;
            } else {
                newSwaySize = swaySize2 + growth;
                if (maxSwaySize <= newSwaySize || swaySize2 > newSwaySize) goto L28;
            }
            mSwaySize = newSwaySize;
            goto L3C;
        L28:;
            mSwaySize = maxSwaySize;
        }
    L3C:;
        f32 swaySpeedRate = mSwaySpeedRate;
        f32 newSpeedRate = swaySpeedRate + (1.0f - swaySpeedRate) * 0.05f;
        mSwaySpeedRate = newSpeedRate;
        mSwayAngle = toInt(newSpeedRate * (swaySpeed * 11930464.0f)) + mSwayAngle;
    }
    s32 swayAngle = mSwayAngle;
    f32* sinCos = &sSinCosTable[((u32)swayAngle >> 0x18) * 4];
    f32 swaySize3 = mSwaySize;
    f32 p2 = *sinCos;
    f32 p3 = sinCos[1];
    s32 swayX = toInt((sinCos[2] + sinCos[3] * ((f32)(u32)(swayAngle & 0xFFFFFF) * 5.9604645e-8f)) * 11930464.0f * swaySize3);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, swayX, 0, toInt((p2 + p3 * ((f32)(u32)(swayAngle & 0xFFFFFF) * 5.9604645e-8f)) * 11930464.0f * swaySize3));
    position = mPosition;
    position.setAdd(position, mShakeOffset);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = position.x;
    model2->mMatrix.m[1][3] = position.y;
    model2->mMatrix.m[2][3] = position.z;
    mModel->updateMatrix();
}

void EnemyTogegoma::calc()
{
    sead::Vector3f push;
    updateHits();
    mStateMachine.execute();
    if (mLowerDiskNum == 0) {
        s8 state = mStateMachine.mState;
        if (state != 5 && state != 0) {
            mRideBody->mIsEnabled = true;
            goto L2D;
        }
    }
    mRideBody->mIsEnabled = false;
L2D:;
    push = *&sead::Vector3f::zero;
    if (moveAndCollide(&push, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 2.5f) != 0) {
        push.y = 0.0f;
        mPosition.setAdd(mPosition, push);
    }
    updateShapes();
    if (!mIsRidden) {
        mRideFrames = 0;
    } else {
        mRideFrames++;
    }
    mIsRidden = false;
    updateAnims();
    updateEye();
    updateDisks();
    updateModelMatrix();
    updateShadow();
    if (mStunEffect.isAlive()) playSE2(sead::SafeString("SE_EN_FAINT"), NULL);
}

void EnemyTogegoma::updateHits()
{
    bool isDamaged;
    s8 state4;
    u8 lowerDiskNum = mLowerDiskNum;
    s32 v = mIsHitByDalian;
    s32 v2 = 1;
    if (v == v2) {
        mIsHitByDalian = false;
        v = lowerDiskNum;
        v2 = 0;
    }
    if (v == v2) {
        s8 state = mStateMachine.mState;
        if (state == 4 || state == 5) {
            mStateMachine.change(cState_Tornado);
            mSpeed = 0.0f;
            return;
        }
    }
    if (mPotionDamage != 0) {
        if (lowerDiskNum == 0) {
            s8 state2 = mStateMachine.mState;
            if (state2 == 4 || state2 == 5 || state2 == 7 || state2 == 9 || state2 == 6 || (state2 == 0xC && mLife > 0)) {
                mHitCooldown = 0xA;
                mLife -= mPotionDamage;
                mStateMachine.change(cState_Damage);
                createReactCutEffect_002B1510(&mCoreShape->mPosition, 0.0f);
                isDamaged = true;
            } else {
                isDamaged = false;
            }
        } else {
            isDamaged = takePotion();
        }
        mPotionDamage = 0;
        if (isDamaged) return;
    }
    if (mLowerDiskNum == 0) {
        s8 state3 = mStateMachine.mState;
        if ((state3 == 0xD || state3 == 5 || state3 == 4 || state3 == 7 || state3 == 9 || state3 == 8 || (state3 == 0xC && mLife > 0)) && (checkCoreHit() ^ 1) == 0) goto L64;
    }
    state4 = mStateMachine.mState;
    if (state4 == 4 || state4 == 7 || state4 == 5) {
        checkBodyHit();
        goto L65;
    }
L64:;
    mWasBodyHit = false;
L65:;
    s8 state5 = mStateMachine.mState;
    if (state5 == 0xF || state5 == 16) {
        mHit->clear();
        checkHitInRoom(mBodyShape, (ContactDelegate*)&mBodyHitDelegate, 0x1000, NULL, NULL);
    }
    u8 playerHitCooldown = mPlayerHitCooldown;
    if (playerHitCooldown != 0) mPlayerHitCooldown = playerHitCooldown - 1;
    return;
}

void EnemyTogegoma::setDiskMatrices(f32 offsetX, f32 offsetZ)
{
    u8 lowerDiskNum = mLowerDiskNum;
    if (lowerDiskNum == 4) {
        setDiskMatrix(mDown01Angle, mDown01Joint, true, offsetX, offsetZ);
        setDiskMatrix(mBody01Angle, mBody01Joint, false, 0.0f, 0.0f);
        setDiskMatrix(mDown02Angle, mDown02Joint, false, 0.0f, 0.0f);
        setDiskMatrix(mBody02Angle, mBody02Joint, false, 0.0f, 0.0f);
        setDiskMatrix(mBody03Angle, mBody03Joint, false, 0.0f, 0.0f);
        return;
    }
    if (lowerDiskNum == 3) {
        setDiskMatrix(mBody01Angle, mBody01Joint, true, offsetX, offsetZ);
        setDiskMatrix(mDown02Angle, mDown02Joint, false, 0.0f, 0.0f);
        setDiskMatrix(mBody02Angle, mBody02Joint, false, 0.0f, 0.0f);
        setDiskMatrix(mBody03Angle, mBody03Joint, false, 0.0f, 0.0f);
        return;
    }
    if (lowerDiskNum == 2) {
        setDiskMatrix(mDown02Angle, mDown02Joint, true, offsetX, offsetZ);
        setDiskMatrix(mBody02Angle, mBody02Joint, false, 0.0f, 0.0f);
        setDiskMatrix(mBody03Angle, mBody03Joint, false, 0.0f, 0.0f);
        return;
    }
    if (lowerDiskNum != 1) {
        setDiskMatrix(mBody03Angle, mBody03Joint, true, 0.0f, 0.0f);
        return;
    }
    setDiskMatrix(mBody02Angle, mBody02Joint, true, offsetX, offsetZ);
    setDiskMatrix(mBody03Angle, mBody03Joint, false, 0.0f, 0.0f);
}

void EnemyTogegoma::executeDie()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L20;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L20;
        }
        AnimRequest animRequest(0x11, 0xA, false);
        mAnimator->play(&animRequest);
    }
L20:;
    mBossEvent.updateDie();
    if (mBossEvent.mExplosionTimer.mTime >= mBossEvent.mExplosionTimer.mDuration) {
        mModel->setVisible(false);
        mShadow->setVisible(false);
    }
    if (mBossEvent.mDieStep == cBossDieStep_Done) mIsDead = true;
}

void EnemyTogegoma::moveForward()
{
    f32 x;
    if (mIsReflecting) {
        mMoveAngle = mReflectAngle;
        mIsReflecting = false;
        playSE(sead::SafeString("SE_Togegoma_REFLECT"), NULL);
    }
    s32 moveAngle = mMoveAngle;
    f32* sinCos = &sSinCosTable[((u32)moveAngle >> 0x18) * 4];
    f32 speed = mSpeed;
    mPosition.x = mPosition.x + (*sinCos + sinCos[1] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    mPosition.z = mPosition.z + (sinCos[2] + sinCos[3] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
}

// Turns a wall that was hit into the direction the top bounces off to.
bool EnemyTogegoma::onContact(ContactInfo* contact)
{
    s32 normalAngle;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f) {
        if ((contact->mAttribute & 0x1F) != 6) return false;
        f32 z = contact->mNormal.z;
        f32 x = contact->mNormal.x;
        if (z == 0.0f && x == 0.0f) {
            normalAngle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) {
                    normalAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                } else {
                    normalAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x)) {
                normalAngle = atanTable(-z / x) + 0x40000000;
            } else {
                normalAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
            }
        } else if (!(x >= 0.0f)) {
            if (!(z >= -x)) {
                normalAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
            } else {
                normalAngle = -atanTable(-x / z);
            }
        } else if (!(z >= x)) {
            normalAngle = 0x40000000 - atanTable(z / x);
        } else {
            normalAngle = atanTable(x / z);
        }
        s32 moveAngle = mMoveAngle;
        s32 angleDiff = normalAngle - (moveAngle + (s32)(s32)0x80000000);
        if ((u32)(angleDiff + 0x3FFFFFFF) < 0x7FFFFFFF) {
            mIsReflecting = true;
            mReflectAngle = angleDiff + moveAngle + angleDiff + (s32)(s32)0x80000000;
        }
    }
    return Actor::onContact(contact);
}

void EnemyTogegoma::updateDisks()
{
    u8 knockTimer = mKnockTimer;
    f32 offsetX = 0.0f;
    f32 offsetZ = offsetX;
    if (knockTimer != 0) {
        if (mDiskDamage >= 0x14) {
            s32 knockAngle = mKnockAngle;
            f32* p = &sSinCosTable[((u32)knockAngle >> 0x18) * 4];
            f32 slide = (30.0f - (f32)(u32)knockTimer) * 0.16666667f;
            offsetX = (*p + p[1] * ((f32)(u32)(knockAngle & 0xFFFFFF) * 5.9604645e-8f)) * slide;
            offsetZ = (p[2] + p[3] * ((f32)(u32)(knockAngle & 0xFFFFFF) * 5.9604645e-8f)) * slide;
        } else {
            s32 phase = toInt((f32)(u32)knockTimer * 0.08f * 1073741824.0f);
            f32* p2 = &sSinCosTable[((u32)phase >> 0x18) * 4];
            s32 knockAngle2 = mKnockAngle;
            f32* p3 = &sSinCosTable[((u32)knockAngle2 >> 0x18) * 4];
            f32 shake = (*p2 + p2[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f)) * 2.0f;
            offsetX = (*p3 + p3[1] * ((f32)(u32)(knockAngle2 & 0xFFFFFF) * 5.9604645e-8f)) * shake;
            offsetZ = (p3[2] + p3[3] * ((f32)(u32)(knockAngle2 & 0xFFFFFF) * 5.9604645e-8f)) * shake;
        }
        mKnockTimer = knockTimer - 1;
    }
    u8 bounceTimer = mBounceTimer;
    if (bounceTimer != 0) mBounceTimer = bounceTimer - 1;
    s8 state = mStateMachine.mState;
    if (state == 4) {
        s32 readySpin = getReadySpin(0x2F, mMaxSpeed * 483183840.0f);
        mDown01Angle = readySpin + mDown01Angle;
        s32 readySpin4 = getReadySpin(0x27, mMaxSpeed * 518975232.0f);
        mBody01Angle = readySpin4 + mBody01Angle;
        s32 readySpin7 = getReadySpin(0x1F, mMaxSpeed * 554766592.0f);
        mDown02Angle = readySpin7 + mDown02Angle;
        s32 readySpin10 = getReadySpin(0x17, mMaxSpeed * 590558016.0f);
        mBody02Angle = readySpin10 + mBody02Angle;
        s32 readySpin13 = getReadySpin(0xF, mMaxSpeed * 626349440.0f);
        mBody03Angle = readySpin13 + mBody03Angle;
        setDiskMatrices(0.0f, 0.0f);
        s32 readySpin16 = getReadySpin(0, 17895696.0f);
        s32 v4 = mBody04Angle + readySpin16;
        mBody04Angle = v4;
        setDiskMatrix(v4, mBody04Joint, false, 0.0f, 0.0f);
        return;
    }
    if (state != 5 && state != 0xC && state != 6 && state != 9 && state != 7 && state != 0xE) {
        mDown01Angle = 0;
        mBody01Angle = 0;
        mDown02Angle = 0;
        mBody02Angle = 0;
        mBody03Angle = 0;
        mBody04Angle = 0;
        return;
    }
    mDown01Angle = toInt(mMaxSpeed * 483183840.0f) + mDown01Angle;
    mBody01Angle = toInt(mMaxSpeed * 518975232.0f) + mBody01Angle;
    mDown02Angle = toInt(mMaxSpeed * 554766592.0f) + mDown02Angle;
    mBody02Angle = toInt(mMaxSpeed * 590558016.0f) + mBody02Angle;
    if (!mSpinsSlowly) {
        mBody03Angle = toInt(mMaxSpeed * 626349440.0f) + mBody03Angle;
    } else {
        mBody03Angle += 0xB60B60;
    }
    setDiskMatrices(offsetX, offsetZ);
    if ((u8)mStateMachine.mState == cState_Move) mBody04Angle += 0x1111110;
    setDiskMatrix(mBody04Angle, mBody04Joint, false, 0.0f, 0.0f);
}

void EnemyTogegoma::executeMove()
{
    f32 speed = mSpeed;
    f32 maxSpeed = mMaxSpeed;
    if (speed < maxSpeed) mSpeed = speed + maxSpeed * 0.011111111f;
    moveForward();
    s32 isBright = mKnockTimer != 0 && (s32)((u32)sSceneMgr->mFrame % 6) == 0 ? (!mIsBright ? 1 : 0) : 1;
    if (mIsBright != isBright) setBright(isBright);
    if (mSpeed > 0.0f) {
        TogegomaPhase phase = mPhase;
        if (phase == cTogegomaPhase_FiveDisks) {
            playSE2(sead::SafeString("SE_Togegoma_RotateHead3"), NULL);
            if (mLowerDiskNum != 0) playSE2(sead::SafeString("SE_Togegoma_RotateBody3"), NULL);
        } else if (phase == cTogegomaPhase_ThreeDisks) {
            playSE2(sead::SafeString("SE_Togegoma_RotateHead2"), NULL);
            if (mLowerDiskNum != 0) playSE2(sead::SafeString("SE_Togegoma_RotateBody2"), NULL);
        } else {
            playSE2(sead::SafeString("SE_Togegoma_RotateHead1"), NULL);
            if (mLowerDiskNum != 0) playSE2(sead::SafeString("SE_Togegoma_RotateBody1"), NULL);
        }
    }
    Animator* animator = mAnimator;
    s32 i = 0;
    f32 endFrame = animator->mTracks->mEndFrame;
    if (animator->mTrackNum <= 0) return;
    do {
        AnimTrack* tracks = animator->mTracks;
        if ((u32)animator->mTrackNum > (u32)i) tracks = &tracks[i];
        f32* p = &tracks->mFrame;
        if (!(1.0f >= 0.0f) && endFrame == 0.0f) {
            f32 p2 = p[3];
            p[1] = p2;
            *p = p2;
        } else {
            p[1] = endFrame;
            *p = endFrame;
        }
        i++;
        p[2] = 1.0f;
        p[4] = 0.0f;
        tracks->mIsFrameSet = true;
        tracks->mIsNew = true;
    } while (animator->mTrackNum > i);
}

void EnemyTogegoma::executeRide()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_Stun);
}

void EnemyTogegoma::executeSpin()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(mNextState);
}

void EnemyTogegoma::executeStun()
{
    xlink::EventELink* event;
    if (!sPlayerMgr->isBlinking()) {
        if ((s32)mStateMachine.mTimer < 0x78) return;
        if (mRideFrames == 0) {
            mStateMachine.change(cState_Ready);
        } else {
            mNextState = cEnemyTogegomaState_Ready;
            mStateMachine.change(cState_Spin);
        }
        if (!mStunEffect.isAlive()) return;
        event = mStunEffect.mEvent;
        if (!event || event->mId != mStunEffect.mId) return;
    } else {
        mMoveAngle = ((u32)(getAngleTo(&mCoreShape->mPosition, sPlayerMgr->mPlayerPosition, 0) + 0x40000000) >> 0x1E << 0x1E) + (s32)(s32)0xE0000000;
        mStateMachine.change(cState_Move);
        if (!mStunEffect.isAlive()) return;
        event = mStunEffect.mEvent;
        if (!event || event->mId != mStunEffect.mId) return;
    }
    event->mFlags = event->mFlags & ~0x44 | 8;
    event->killEmitterSet();
    return;
}

void EnemyTogegoma::executeWait()
{
    if (!isFlagOn(0)) return;
    mStateMachine.change(cState_OpeningPre);
    mEventPlayer.setVariation(mLowerDiskNum);
}

EnemyTogegoma::EnemyTogegoma(ActorParam* param)
    : Actor(param),
      mHit(new HitInfo()),
      mTouchDelegate(NULL, NULL),
      mAttackDelegate(this, &EnemyTogegoma::onAttackHit),
      mBossEvent(this, true, &EnemyTogegoma::startDie),
      mModel(NULL),
      mBodyShape(NULL),
      mBodyHalfHeight(0.0f),
      mRideBody(NULL),
      mCoreShape(NULL),
      mCoreWallShape(NULL),
      mCoreWallBody(NULL),
      mMoveWallShape(NULL),
      mMoveWallBody(NULL),
      mCoreHeight(0.0f),
      mTopShape(NULL),
      mTopHitAttr(NULL),
      mAnimator(NULL),
      mEyeAnimator(NULL),
      mMaterialAnimator(NULL),
      mShadow(NULL),
      mShadowModel(NULL),
      mShadowScale(1.0f),
      mMoveAngle(0),
      mReflectAngle(0),
      mEyeAngle(0),
      mDown01Angle(0),
      mBody01Angle(0),
      mDown02Angle(0),
      mBody02Angle(0),
      mBody03Angle(0),
      mBody04Angle(0),
      mSwayAngle(0),
      mSwaySpeedRate(1.0f),
      mKnockAngle(0),
      mLife(20),
      mEyeJoint(0xFFFF),
      mDown01Joint(0xFFFF),
      mBody01Joint(0xFFFF),
      mDown02Joint(0xFFFF),
      mBody02Joint(0xFFFF),
      mBody03Joint(0xFFFF),
      mBody04Joint(0xFFFF),
      mNextState(cEnemyTogegomaState_Ready),
      mSwaySize(0.0f),
      mMaxSpeed(0.08f),
      mSpeed(0.0f),
      mCameraTarget(mPosition),
      mJumpTarget(mPosition),
      mFreezeTimer(0xFFFF),
      mShakeAngle(0),
      mShakeRate(0.0f),
      mShakeOffset(sead::Vector3f::zero),
      mLowerDiskNum(0),
      mPhase(cTogegomaPhase_OneDisk),
      mRideFrames(0),
      mDiskDamage(0),
      mShakeDelay(0),
      mKnockTimer(0),
      mPlayerHitCooldown(0),
      mBounceTimer(0),
      mHitCooldown(0),
      mPotionDamage(0),
      mIsReflecting(false),
      mIsRidden(false),
      mIsBright(true),
      mIsEyeShut(false),
      mIsEyeOpening(false),
      mIsSwaying(false),
      mSpinsSlowly(false),
      mWasBodyHit(false),
      mKeepsArrows(true),
      mIsHitByDalian(false),
      mPlaysMaterialAnim(false),
      mHasMoveWall(false)
{
    mStunEffect.mEvent = NULL;

    sead::Vector3f cameraTarget;
    cameraTarget.setAdd(mPosition, sTogegomaOpeningCameraOffset);
    mCameraTarget = cameraTarget;
    mCoreHitDelegate = EnemyTogegomaDelegate(this, &EnemyTogegoma::onCoreHit);
    mBodyHitDelegate = EnemyTogegomaDelegate(this, &EnemyTogegoma::onBodyHit);
    mCollideDelegate = EnemyTogegomaDelegate(this, &EnemyTogegoma::onContact);
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;

    mModel = createModel(1, 0, 0, true, 0, 0);
    if (mModel != NULL) {
        H3dMaterialStates* materials = mModel->mMaterialStates;
        for (s32 i = 0; i < materials->mNum; i++) {
            H3dMaterialState* material = &materials->mStates[i];
            if (material != NULL) material->mFlags |= 0x400;
        }
    }
    mModel->mFlags |= 0x90000;
    updateModelMatrix();
    createCollision();
    createAnimators();
    findJoints();
    createShadowModel();

    mStateMachine.initialize(this, 18);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 18;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyTogegoma::enterWait, &EnemyTogegoma::executeWait, NULL);
    mStateMachine.registerState(cState_OpeningPre, "cState_OpeningPre", &EnemyTogegoma::enterOpeningPre, &EnemyTogegoma::executeOpeningPre, NULL);
    mStateMachine.registerState(cState_OpeningMain, "cState_OpeningMain", &EnemyTogegoma::enterOpeningMain, &EnemyTogegoma::executeOpeningMain, NULL);
    mStateMachine.registerState(cState_OpeningEnd, "cState_OpeningEnd", &EnemyTogegoma::enterOpeningEnd, &EnemyTogegoma::executeOpeningEnd, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &EnemyTogegoma::enterReady, &EnemyTogegoma::executeReady, &EnemyTogegoma::exitReady);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyTogegoma::enterMove, &EnemyTogegoma::executeMove, &EnemyTogegoma::exitMove);
    mStateMachine.registerState(cState_Tornado, "cState_Tornado", &EnemyTogegoma::enterTornado, &EnemyTogegoma::executeTornado, &EnemyTogegoma::exitTornado);
    mStateMachine.registerState(cState_Stun, "cState_Stun", &EnemyTogegoma::enterStun, &EnemyTogegoma::executeStun, &EnemyTogegoma::exitStun);
    mStateMachine.registerState(cState_Spin, "cState_Spin", &EnemyTogegoma::enterSpin, &EnemyTogegoma::executeSpin, NULL);
    mStateMachine.registerState(cState_Ride, "cState_Ride", &EnemyTogegoma::enterRide, &EnemyTogegoma::executeRide, &EnemyTogegoma::exitRide);
    mStateMachine.registerState(cState_JumpSt, "cState_JumpSt", &EnemyTogegoma::enterJumpSt, &EnemyTogegoma::executeJumpSt, NULL);
    mStateMachine.registerState(cState_JumpEd, "cState_JumpEd", &EnemyTogegoma::enterJumpEd, &EnemyTogegoma::executeJumpEd, NULL);
    mStateMachine.registerState(cState_Damage, "cState_Damage", &EnemyTogegoma::enterDamage, &EnemyTogegoma::executeDamage, NULL);
    mStateMachine.registerState(cState_Freeze, "cState_Freeze", &EnemyTogegoma::enterFreeze, &EnemyTogegoma::executeFreeze, &EnemyTogegoma::exitFreeze);
    mStateMachine.registerState(cState_Knockdown, "cState_Knockdown", &EnemyTogegoma::enterKnockdown, &EnemyTogegoma::executeKnockdown, NULL);
    mStateMachine.registerState(cState_Transform, "cState_Transform", &EnemyTogegoma::enterTransform, &EnemyTogegoma::executeTransform, NULL);
    mStateMachine.registerState(cState_Transformdown, "cState_Transformdown", &EnemyTogegoma::enterTransformdown, &EnemyTogegoma::executeTransformdown, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyTogegoma::enterDie, &EnemyTogegoma::executeDie, NULL);
    if (param->mFlagNums[0] != 0) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Ready);
    }
    sSoundMgr->prepareBossBgm(60);
}

EnemyTogegoma::~EnemyTogegoma()
{

}

void Actor::playDamageEffects(HitInfo* hit, sead::Vector3f* position)
{
    if (!position) {
        ::playDamageEffects(&mPosition, this, hit);
        return;
    }
    ::playDamageEffects(position, this, hit);
}

void playDamageEffects(sead::Vector3f* position, Actor* actor, HitInfo* hit)
{
    sead::Vector3f direction;
    sead::Vector3f hitPosition;
    s32 effect[2];
    s32 v;
    f32 x;
    f32 y;
    F3 q1;
    q1 = getHitDirection(position, hit);
    f32 hitDirection3 = q1.v[0];
    f32 hitDirection4 = q1.v[1];
    f32 hitDirection5 = q1.v[2];
    direction.x = hitDirection3;
    direction.y = hitDirection4;
    direction.z = hitDirection5;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    EnemyDamage damage;
    f32 hitEffectHeight = getHitEffectHeight();
    damage.set(hit, &direction, hit->mDamage, hitEffectHeight + playerPosition->y, actor->mAngle);
    s8 kind = damage.mKind;
    sead::Vector3f* damagePosition = damage.getPosition();
    f32 x4 = damagePosition->x;
    y = damagePosition->y;
    hitPosition.z = damagePosition->z;
    hitPosition.x = x4;
    hitPosition.y = y;
    if (kind != 9) {
        if (kind >= 9) {
            if (kind == 0xB) {
                if (damage.mDamage == 0) return;
                startCutEffect(actor, &damage, &actor->mPosition);
                return;
            }
            if (kind == 0xE) {
                if (damage.mDamage == 0) return;
                ((xlink::HandleELink*)effect)->mEvent = NULL;
                actor->mEventPlayer.startEffect(((xlink::HandleELink*)effect), "ReactHit");
                xlink::EventELink* event = ((xlink::HandleELink*)effect)->mEvent;
                if (!event || event->mId != ((xlink::HandleELink*)effect)->mId) goto L2E;
                ((xlink::HandleELink*)effect)->mEvent->setPosition((sead::Vector3f*)&damage);
                goto L2E;
            }
        } else {
            if (kind == 5) {
                if (damage.mDamage == 0) goto L46;
                startCutEffect(actor, &damage, NULL);
                goto L66;
            }
            if (kind == 7) {
                if (damage.mDamage != 0) goto L63;
                actor->createReactInvalidEffect(&hitPosition);
                goto L46;
            }
        }
        if (damage.mDamage == 0) return;
        goto L2E;
    }
    if (damage.mDamage != 0) goto L63;
L46:;
    startHitLight(&damage);
    return;
L63:;
    startStabEffect(actor, &damage);
L66:;
    startHitLight(&damage);
L2E:;
    playDamageSound(actor, &damage);
}

s32 playReflectSound(s32 attackKind, Actor* actor, s32 isThrown)
{
    return playReflectSound(attackKind, actor, &actor->mPosition, isThrown);
}

f32 getHitEffectHeight()
{
    return 1.2f;
}
