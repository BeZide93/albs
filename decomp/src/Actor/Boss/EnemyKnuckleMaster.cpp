#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEvent.hpp"
#include "Actor/Boss/EnemyKnuckleMaster.hpp"
#include "Actor/Boss/EnemyKnuckleMasterStates.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/MojFloorBreakBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CompareText.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_00697514;
extern s32 data_00697518;
extern s32 data_0069751C;
extern s32 data_00697520;

void EnemyKnuckleMaster::postCalc(s32 result)
{
    sead::Vector3f shadowPosition;
    sead::Vector3f focus;
    sead::Matrix33f rotation;
    sead::Vector3f offset;
    sead::Vector3f toJoint;
    sead::Vector3f up;
    sead::Quatf quat;
    f32 y;
    f32 z;
    f32 x;
    s32 isShown = isModelVisible();
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled()) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (!sCameraMgr2) return;
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera) {
            if (isShown == 0) {
                f32 focusRate = mFocusRate;
                mFocusRate = focusRate + -focusRate * 0.05f;
            } else {
                y = mStartPosition.y;
                z = mPosition.z;
                mFocusPosition.x = mPosition.x;
                mFocusPosition.y = y;
                mFocusPosition.z = z;
                f32 focusRate2 = mFocusRate;
                mFocusRate = focusRate2 + (1.0f - focusRate2) * 0.03f;
            }
            sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
            f32 y2 = mStartPosition.y;
            x = playerPosition->x;
            f32 z2 = playerPosition->z;
            f32 focusRate3 = mFocusRate;
            focus.x = x + (mFocusPosition.x - x) * focusRate3;
            focus.y = y2 + (mFocusPosition.y - y2) * focusRate3;
            focus.z = z2 + (mFocusPosition.z - z2) * focusRate3;
            camera->addFocus(&focus, 1);
        }
    }
    ActorModel* shadowModel = mShadowModel;
    if (shadowModel) {
        ShadowVolume* volume = mFistShadow->mVolume;
        shadowModel->mFlags |= 0x40000000;
        makeMatrix(&shadowModel->mMatrix, &volume->mRotation, &volume->mPosition);
        ActorModel* shadowModel2 = mShadowModel;
        shadowModel2->mFlags |= 0x40000000;
        shadowModel2->mScale = volume->mScale;
        mShadowModel->updateMatrix();
        f32 y3 = volume->mPosition.y;
        f32 z3 = volume->mPosition.z;
        H3dSkeletonState* skeletonState = mShadowModel->mSkeletonState;
        H3dSkeletonState* skeletonState2 = mModel->mSkeletonState;
        f32 heightScale = volume->mScale.y;
        shadowPosition.x = volume->mPosition.x;
        shadowPosition.y = y3;
        shadowPosition.z = z3;
        f32 minY = mStartPosition.y + 0.1f;
        if (y3 < minY) shadowPosition.y = minY;
        s32 transformNum = skeletonState->mTransformNum;
        f32 shadowY = shadowPosition.y;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        rotateY(&offset, mAngle);
        shadowPosition.setAdd(shadowPosition, offset);
        up.x = 0.0f;
        up.y = 1.0f;
        s32 i = 0;
        up.z = 0.0f;
        if (transformNum > 0) {
            do {
                s16 joint = *((u32)mShadowJointNum > (u32)i ? &mShadowJoints[i] : mShadowJoints);
                sead::Matrix34f* jointMatrix = &skeletonState2->mMatrices[joint];
                f32 x23 = jointMatrix->m[2][3] - shadowPosition.z;
                toJoint.x = jointMatrix->m[0][3] - shadowPosition.x;
                toJoint.y = heightScale * 0.85f;
                toJoint.z = x23;
                toJoint.normalize();
                bool isRotated = makeVectorRotation(&quat, &up, &toJoint);
                if (!isRotated) {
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
                    makeMatrix(&rotation, &quat);
                }
                s32 row = i * 3;
                f32* shadowMatrix = &skeletonState->mMatrices->m[row][0];
                multiplyMatrix((sead::Matrix34f*)shadowMatrix, &rotation, (sead::Matrix34f*)shadowMatrix);
                i++;
                skeletonState->mMatrices->m[row][3] = jointMatrix->m[0][3];
                skeletonState->mMatrices->m[row + 1][3] = shadowY;
                skeletonState->mMatrices->m[row + 2][3] = jointMatrix->m[2][3];
            } while (i < transformNum);
        }
    }
    EnemyBase::postCalc(result);
}

void EnemyKnuckleMaster::executeFAppear()
{
    f32 sine;
    f32 cosine;
    sead::Vector3f target;
    sead::Vector3f toTarget;
    sead::Vector3f shadowPosition;
    f32 progress;
    mCameraTarget = mStartPosition;
    mCameraTarget.y += 2.5f;
    mCameraTarget.z += 1.0f;
    u32 duration = mStateTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mStateTimer.mTime;
        if ((s32)time != 0) {
            progress = duration <= time ? 1.0f : (f32)(u32)time * mStateTimer.mRate;
            goto L22;
        }
    }
    progress = 0.0f;
L22:;
    u32 time2 = mStateTimer.mTime;
    if (time2 < duration) mStateTimer.mTime = (s32)time2 + 1;
    s32 isStateDone = time2 < duration ? 0 : 1;
    bool v2 = mBossEvent.updateEntry();
    ActorModel* model = mModel;
    s32 isEntryDone = v2;
    if (model) {
        if (isStateDone == 0) {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            mPosition.y = mStateValue + 14.0f;
        } else {
            mEnemyFlags |= 1;
            u32 time3 = mFadeTimer.mTime;
            u32 duration2 = mFadeTimer.mDuration;
            if (time3 >= duration2) {
                model->mAlpha = 1.0f;
            } else {
                u32 v5 = duration2;
                s32 v6 = 0;
                if ((s32)v5 != v6) {
                    v5 = (s32)time3 + 1;
                    v6 = 0;
                }
                mFadeTimer.mTime = (s32)time3 + 1;
                model->mAlpha = (s32)v5 == v6 ? 0.0f : (duration2 <= (s32)time3 + 1 ? 1.0f : (f32)(u32)((s32)time3 + 1) * mFadeTimer.mRate);
            }
        }
    }
    f32 height = mPosition.y - mStartPosition.y;
    u16 step = mStep;
    if (height < 0.0f) height = 0.0f;
    f32 heightBits = height;
    if (step == 1) {
        bool isOnFloor = isOnGround();
        if (!isOnFloor) {
            s32 flags = mContactFlags.mFlags;
            if ((flags & 0x400) == 0 && (flags & 0x800) == 0 && heightBits >= 0.01f) goto L7A;
        }
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        playSE(sead::SafeString("SE_KnuckleMaster_HIT_GROUND"), NULL);
        mStep = 2;
        mBossEvent.shakeCamera(2);
    }
L7A:;
    s32 step2 = (s16)mStep;
    if (step2 == 2) {
        s32 anim = getAnim();
        if (anim == 1 && isAnimEnd()) {
            changeAnim(0, -1, 0);
            mStep = 3;
            mAppearTimer.mDuration = 0x1E;
            mAppearTimer.mRate = 0.033333335f;
            mAppearTimer.mTime = 0;
        }
    } else if (step2 == 3) {
        u32 time4 = mAppearTimer.mTime;
        if (time4 >= mAppearTimer.mDuration) {
            BossEvent::startFight();
            mBossEvent.endEntry();
            mStep = 4;
            return;
        }
        mAppearTimer.mTime = (s32)time4 + 1;
    } else if (step2 == 4) {
        if (isEntryDone != 0) mStateMachine.change(cState_Wait);
    } else {
        target.x = mFollowPosition.x;
        target.z = mFollowPosition.z;
        target.y = mPosition.y;
        toTarget.setSub(target, mFollowPosition);
        s32 isDone = 0;
        f32 heightDistance = mStateValue + 6.0f - mPosition.y;
        if (isStateDone != 0) {
            u32 time5 = mAppearTimer.mTime;
            if (mAppearTimer.mDuration > time5) {
                isDone = 0;
                mAppearTimer.mTime = (s32)time5 + 1;
            } else {
                isDone = 1;
            }
        }
        if (heightDistance <= 0.1f || isDone == 0) {
            if (mStep == 0) mVelocity.y = (mVelocity.y + heightDistance * 0.1f) * 0.9f;
        } else if (mStep == 0) {
            mStep = 1;
            mVelocity.y = 0.8f;
            mIsAttacking = true;
            playAnim(1, -1, 0);
        }
        mFollowPosition.y = mPosition.y;
        mPosition.x = mFollowPosition.x;
        mPosition.z = mFollowPosition.z;
        if (mFistShadow) {
            shadowPosition = mFollowPosition;
            f32 maxShadowY = mStateValue + (1.0f - progress * 0.75f) * 14.0f;
            if (mPosition.y > maxShadowY) shadowPosition.y = maxShadowY;
            mFistShadow->setPosition(&shadowPosition);
            sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
            sinCos(&sine, &cosine, mAngle);
            f32 sine2 = sine;
            f32 cosine3 = cosine;
            shadowMatrix->m[1][1] = 1.0f;
            shadowMatrix->m[2][1] = 0.0f;
            shadowMatrix->m[1][0] = 0.0f;
            shadowMatrix->m[1][2] = 0.0f;
            shadowMatrix->m[0][1] = 0.0f;
            shadowMatrix->m[0][0] = cosine3;
            shadowMatrix->m[0][2] = sine2;
            shadowMatrix->m[2][0] = -sine2;
            shadowMatrix->m[2][2] = cosine3;
        }
    }
}

void EnemyKnuckleMaster::enterDie()
{
    f32 x;
    mPosition.y = mFollowPosition.y;
    mGravity = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = 0;
    xlink::EventELink* event = mStunEffect.mEvent;
    if (event && event->mId == mStunEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    mAttackTimer.mDuration = 0x3C;
    mAttackTimer.mRate = 0.016666668f;
    mAttackTimer.mTime = 0;
    mEnemyFlags &= ~0x84;
    playAnim(0xB, -1, 0);
    playMaterialAnim(1, 0);
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(1.0f);
    ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel->mFlags |= 0x90000;
    mEnemyFlags |= 0x200;
    mBossEvent.mCameraMode = cBossCameraMode_Fixed;
    mBossEvent.startDie();
}

void EnemyKnuckleMaster::executeLevelUp()
{
    s32 isDone = mBossEvent.update();
    s32 anim = getAnim();
    if (anim != 0 && anim == 0xD) {
        f32 frame = getAnimFrame();
        if ((u32)(bits(frame) + (s32)(s32)0xBDBFFFFF) < 0x4FFFFF) approachIn(&mAngle, 0, toInt(72.0f - frame));
        if (isAnimEnd()) {
            mBossEvent.end();
            playAnim(0, -1, 0);
        }
    }
    mVelocity.setMul(mVelocity, 0.85f);
    f32 y = mStartPosition.y;
    if (mPosition.y < y) {
        mPosition.y = y;
        mVelocity.y = getGroundVelocityY();
    }
    updateShadow();
    if (isDone != 0) mStateMachine.change(cState_Disappear);
}

void EnemyKnuckleMaster::follow(sead::Vector3f* target, bool movesSideways, f32 height)
{
    sead::Vector3f shadowPosition;
    f32 sine;
    f32 cosine;
    sead::Vector3f toTarget;
    f32 y;
    f32 heightAbove = mPosition.y - target->y;
    if (heightAbove < 0.0f) heightAbove = 0.0f;
    f32 heightRate = heightAbove * 0.071428575f;
    toTarget.setSub(*target, mFollowPosition);
    f32 x7 = toTarget.x;
    y = mPosition.y;
    f32 z = toTarget.z;
    f32 lift = (target->y + height - y) * 0.1f;
    f32 maxLift = mGravity + 0.04f;
    if (lift < -0.05f) {
        lift = -0.05f;
    } else if (lift > maxLift) {
        lift = maxLift;
    }
    f32 velocityY = (mVelocity.y + lift) * 0.9f;
    mVelocity.y = velocityY;
    if (velocityY < -0.8f) {
        velocityY = -0.8f;
    } else if (velocityY > 0.7f) {
        velocityY = 0.7f;
    }
    mVelocity.y = velocityY;
    if (!movesSideways) {
        mFollowRate = 0.05f;
        mTargetAngle = mAngle;
        mFollowPosition.y = y;
        mFollowPosition.x = mPosition.x;
        mFollowPosition.z = mPosition.z;
    } else {
        chaseRate(&mTargetAngle, angleOf(toTarget), 0xB60B60, 0x15555555, 0.5f);
        f32 distanceRate = (x7 * x7 + z * z) * 0.25f;
        if (distanceRate < 0.0f) {
            distanceRate = 0.0f;
        } else if (distanceRate > 1.0f) {
            distanceRate = 1.0f;
        }
        chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x15555555, distanceRate * 0.4f);
        f32 nearRate = 1.0f - heightRate;
        if (nearRate < 0.0f) {
            nearRate = 0.0f;
        } else if (nearRate > 1.0f) {
            nearRate = 1.0f;
        }
        mFollowRate = 0.05f + nearRate * 0.06999999f;
        u32 time = mFollowStartTimer.mTime;
        if (time < mFollowStartTimer.mDuration) {
            mFollowStartTimer.mTime = (s32)time + 1;
        } else {
            chase(&mMaxFollowSpeed, 0.2f, 0.01f);
        }
        f32 maxFollowSpeed = mMaxFollowSpeed;
        chaseRate(&mFollowPosition, *target, mFollowRate, maxFollowSpeed < 0.06f ? maxFollowSpeed : 0.06f, maxFollowSpeed);
        mFollowPosition.y = mPosition.y;
        mPosition.x = mFollowPosition.x;
        mPosition.z = mFollowPosition.z;
    }
    if (mFistShadow) {
        shadowPosition = mFollowPosition;
        f32 maxShadowY = mStartPosition.y + 3.5f;
        if (mPosition.y > maxShadowY) shadowPosition.y = maxShadowY;
        mFistShadow->setPosition(&shadowPosition);
        sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
        sinCos(&sine, &cosine, mAngle);
        f32 sine2 = sine;
        f32 cosine2 = cosine;
        shadowMatrix->m[1][1] = 1.0f;
        shadowMatrix->m[2][1] = 0.0f;
        shadowMatrix->m[1][0] = 0.0f;
        shadowMatrix->m[1][2] = 0.0f;
        shadowMatrix->m[0][1] = 0.0f;
        shadowMatrix->m[0][0] = cosine2;
        shadowMatrix->m[0][2] = sine2;
        shadowMatrix->m[2][0] = -sine2;
        shadowMatrix->m[2][2] = cosine2;
    }
}

void EnemyKnuckleMaster::exitDown(s32 next)
{
    if (mDownTimer.mTime < mDownTimer.mDuration) {
        if (mLife <= 0) {
            xlink::EventELink* event = mStunEffect.mEvent;
            if (event && event->mId == mStunEffect.mId) {
                event->mFlags = event->mFlags & ~0x44 | 8;
                event->killEmitterSet();
            }
        }
    } else {
        xlink::EventELink* event2 = mStunEffect.mEvent;
        if (event2 && event2->mId == mStunEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event2->mEffect.mEmitterSet;
            if (emitterSet && event2->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event2->mFlags = event2->mFlags & ~4 | 8;
        }
    }
    if (next != 4) {
        if ((u32)(mLife - 1) <= 0xEF && !mIsLeveledUp) {
            mIsLeveledUp = true;
            setLife(0xF0);
            field<u8>(this, 0x9EC) = 1;
        }
        enableAttack();
        changeHitAttr(mDefaultHitAttr);
        setShapeAttribute(mBodyShape, 7, 0, 1);
        setShapeAttribute(mBody2Shape, 7, 0, 1);
        mEnemyFlags &= ~0x84;
    }
}

void EnemyKnuckleMaster::enterDown()
{
    s32 string[3];
    s32 v9;
    f32 x10;
    f32 x;
    mGravity = 0.05f;
    if (mHitAttr != mDownHitAttr && (u8)mStateMachine.mPrevState != cState_Reaction) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mEnemyFlags &= ~128;
        playAnim(7, -1, 0);
        changeHitAttr(mDownHitAttr);
        setShapeAttribute(mBodyShape, 0, 0, 1);
        setShapeAttribute(mBody2Shape, 0, 0, 1);
        disableAttack();
        if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled()) {
            v9 = 0;
            x10 = 0.016666668f;
            mDownTimer.mDuration = 0x3C;
        } else {
            x10 = 0.0055555557f;
            v9 = 0;
            mDownTimer.mDuration = 0xB4;
        }
        mDownTimer.mRate = x10;
        mDownTimer.mTime = v9;
        mStep = 0;
        new (((sead::SafeString*)string)) sead::SafeString("SE_KnuckleMaster_HIT_WALL");
        playSE(sead::SafeString("SE_KnuckleMaster_HIT_WALL"), NULL);
        sCameraMgr->shake(7);
        mTargetAngle = angleOf(mContactNormal) + (s32)(s32)0x80000000;
        if (!mEventPlayer.mEffects) {
            mStunEffect.mEvent = NULL;
            mStunEffect.mId = 0;
        } else {
            xlink::EventELink* event = mStunEffect.mEvent;
            if (event && event->mId == mStunEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((sead::SafeString*)string), mEventPlayer.mEffects, "ReactStun");
            copy<2>(&mStunEffect, ((sead::SafeString*)string));
        }
        mDownStartLife = mLife;
    }
}

void EnemyKnuckleMaster::enterHide()
{
    mCodeMask = 0xD9F;
    mEnemyFlags &= ~0xB7;
    mFistShadow->setVisible(false);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mGravity = 0.0f;
    if (mLife <= 0) setLife(getLifeMax());
    mStateTimer.mDuration = 0x1E;
    mStateTimer.mRate = 0.033333335f;
    mStateTimer.mTime = 0;
}

void EnemyKnuckleMaster::enterWait()
{
    mCodeMask = 0xD9F;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.05f;
    changeAnim(0, -1, 0);
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
}

void EnemyKnuckleMaster::executeReaction()
{
    updateShadow();
    s8 prevState = mStateMachine.mPrevState;
    if (prevState == 8) {
        u32 time = mDownTimer.mTime;
        if (time < mDownTimer.mDuration) mDownTimer.mTime = (s32)time + 1;
    }
    if ((u8)mReaction->mStateMachine.mState == cState_Hide) {
        if (mLife > 0) {
            if (prevState == 8) {
                mStateMachine.change(cState_Down);
                return;
            }
            if (prevState == 6 || prevState == 7) {
                mStateMachine.change(prevState);
                return;
            }
            mStateMachine.change(cState_Wait);
            return;
        }
        xlink::EventELink* event = mStunEffect.mEvent;
        if (event && event->mId == mStunEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemyKnuckleMaster::getTargetPosition(sead::Vector3f* out)
{
    f32 y;
    f32 z;
    f32 x;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2) {
        *out = mPlayerPosition;
    } else if (!sPlayerMgr2->isPlayerScaled()) {
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        y = mStartPosition.y;
        z = playerPosition->z;
        out->x = playerPosition->x;
        out->y = y;
        out->z = z;
        f32 y2 = mStartPosition.y;
        f32 z2 = playerPosition->z;
        mPlayerPosition.x = playerPosition->x;
        mPlayerPosition.y = y2;
        mPlayerPosition.z = z2;
    } else {
        sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
        f32 y3 = mStartPosition.y;
        f32 z3 = playerPosition2->z;
        out->x = playerPosition2->x;
        out->y = y3;
        out->z = z3;
    }
    keepInArea(out);
}

void EnemyKnuckleMaster::keepInArea(sead::Vector3f* position)
{
    sead::Vector3f offset;
    sead::Vector3f center;
    f32 x;
    center.setAdd(mStartPosition, sEnemyKnuckleMasterAreaOffset);
    f32 y = position->y;
    offset.setSub(*position, center);
    offset.y = 0.0f;
    f32 z = offset.z;
    if (!(z < 0.0f)) {
        if (offset.x <= 8.65f) goto L38;
        offset.x = 8.65f;
    } else {
        f32 x9 = offset.x;
        if (__builtin_sqrtf(x9 * x9 + z * z) <= 8.65f) goto L38;
        f32 distance = __builtin_sqrtf(x9 * x9 + 0.0f * 0.0f + z * z);
        if (distance > 0.0f) {
            f32 scale = 8.65f / distance;
            offset.x = x9 * scale;
            offset.y = 0.0f * scale;
            offset.z = z * scale;
        }
    }
    position->setAdd(offset, center);
    position->y = y;
L38:;
    sead::Vector3f* z2 = (sead::Vector3f*)bits(offset.z);
    if (0x40800000 < (s32)z2) {
        offset.z = 4.0f;
        z2 = position;
        z2->setAdd(offset, center);
        position->y = y;
    }
}

void EnemyKnuckleMaster::executeDisappear()
{
    f32 sine;
    f32 cosine;
    sead::Vector3f shadowPosition;
    f32 y;
    f32 velocityY = mVelocity.y + 0.04f;
    if (velocityY > 0.7f) velocityY = 0.7f;
    mVelocity.y = velocityY;
    y = mStartPosition.y;
    f32 y2 = mPosition.y;
    mFollowPosition.y = y2;
    f32 height = y2 - y;
    mPosition.x = mFollowPosition.x;
    mPosition.z = mFollowPosition.z;
    Shadow* fistShadow = mFistShadow;
    f32 alpha = 0.0f;
    if (height > 14.0f) height = 14.0f;
    f32 heightRate = height * 0.071428575f;
    if (fistShadow) {
        shadowPosition = mFollowPosition;
        mFistShadow->setPosition(&shadowPosition);
        sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
        sinCos(&sine, &cosine, mAngle);
        f32 sine2 = sine;
        f32 cosine2 = cosine;
        shadowMatrix->m[1][1] = 1.0f;
        shadowMatrix->m[2][1] = alpha;
        shadowMatrix->m[1][0] = alpha;
        shadowMatrix->m[1][2] = alpha;
        shadowMatrix->m[0][1] = alpha;
        shadowMatrix->m[0][0] = cosine2;
        shadowMatrix->m[0][2] = sine2;
        shadowMatrix->m[2][0] = -sine2;
        shadowMatrix->m[2][2] = cosine2;
    }
    if (heightRate <= 0.75f) {
        alpha = 1.0f;
    } else if (!(heightRate >= 1.0f)) {
        alpha = -1.0f * (heightRate - 0.75f) / 0.25f + 1.0f;
    }
    mModel->mAlpha = alpha;
    if (heightRate >= 1.0f) {
        mEnemyFlags |= 4;
        mParts.enableAttacks(1);
        mStateMachine.change(cState_Hide);
    }
}

f32 EnemyKnuckleMaster::getDamageRate(HitInfo* hit)
{
    s32 shapeMaterial = getShapeMaterial(mHitBody == 0 ? mBodyShape : mBody2Shape);
    return shapeMaterial != 7 && (mFireTimer.mDuration <= mFireTimer.mTime || hit->mKind != cHitKind_Fire) && mDownTimer.mDuration > mDownTimer.mTime ? 1.0f : 0.0f;
}

void EnemyKnuckleMaster::updateShadow()
{
    f32 sine;
    f32 cosine;
    sead::Vector3f shadowPosition;
    mFollowPosition = mPosition;
    if (mFistShadow) {
        shadowPosition = mFollowPosition;
        mFistShadow->setPosition(&shadowPosition);
        sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
        sinCos(&sine, &cosine, mAngle);
        f32 cosine2 = cosine;
        f32 sine2 = sine;
        shadowMatrix->m[1][1] = 1.0f;
        shadowMatrix->m[2][1] = 0.0f;
        shadowMatrix->m[1][0] = 0.0f;
        shadowMatrix->m[1][2] = 0.0f;
        shadowMatrix->m[0][1] = 0.0f;
        shadowMatrix->m[0][0] = cosine2;
        shadowMatrix->m[0][2] = sine2;
        shadowMatrix->m[2][0] = -sine2;
        shadowMatrix->m[2][2] = cosine2;
    }
}

void EnemyKnuckleMaster::keepDistance(sead::Vector3f* target, f32 height, f32 distance)
{
    f32 b64[15];
    f32 x;
    f32 y;
    ((sead::Vector3f*)&b64[1])->setSub(*target, mFollowPosition);
    f32 x5 = b64[1];
    f32 x6 = b64[3];
    f32 flatDistance = __builtin_sqrtf(x5 * x5 + x6 * x6);
    f32 maxLift = mGravity + 0.04f;
    f32 lift = (target->y + height - mPosition.y) * 0.1f;
    if (lift < -0.05f) {
        lift = -0.05f;
    } else if (lift > maxLift) {
        lift = maxLift;
    }
    f32 velocityY = (mVelocity.y + lift) * 0.9f;
    mVelocity.y = velocityY;
    if (velocityY < -0.8f) {
        velocityY = -0.8f;
    } else if (velocityY > 0.7f) {
        velocityY = 0.7f;
    }
    mVelocity.y = velocityY;
    if (flatDistance < 0.01f) {
        makeVector((sead::Vector3f*)&b64[1], mAngle, 0.01f);
        b64[2] = 0.0f;
    }
    f32 excess = flatDistance - distance;
    s32 targetAngle = angleOf(*(sead::Vector3f*)&b64[1]);
    if (excess < -0.5f) {
        excess = -0.5f;
    } else if (excess > 0.5f) {
        excess = 0.5f;
    }
    f32 speed = excess * 0.1f;
    chaseRate(&mTargetAngle, targetAngle, 0xB60B60, 0x15555555, 0.5f);
    chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x38E38E3, 0.25f);
    s32 v9 = bits(b64[1]);
    s32 v10 = bits(b64[2]);
    s32 v11 = bits(b64[3]);
    b64[5] = flt(v9);
    b64[6] = flt(v10);
    b64[7] = flt(v11);
    f32 length = __builtin_sqrtf(flt(v9) * flt(v9) + flt(v10) * flt(v10) + flt(v11) * flt(v11));
    if (length > 0.0f) {
        f32 x25 = speed / length;
        b64[5] = flt(v9) * x25;
        b64[6] = flt(v10) * x25;
        b64[7] = flt(v11) * x25;
    }
    ((sead::Vector3f*)&b64[12])->setAdd(mStartPosition, sEnemyKnuckleMasterAreaOffset);
    ((sead::Vector3f*)&b64[9])->setSub(*(sead::Vector3f*)&b64[12], mFollowPosition);
    ((sead::Vector3f*)&b64[9])->normalize();
    ((sead::Vector3f*)&b64[5])->setMulAdd(0.03f, *(sead::Vector3f*)&b64[9], *(sead::Vector3f*)&b64[5]);
    mVelocity.setAdd(mVelocity, *(sead::Vector3f*)&b64[5]);
    mVelocity.setMul(mVelocity, 0.75f);
    f32 x48 = mVelocity.x;
    f32 z = mVelocity.z;
    if (x48 * x48 + z * z > 0.040000003f) {
        y = mVelocity.y;
        f32 x49 = __builtin_sqrtf(x48 * x48 + y * y + z * z);
        if (x49 > 0.0f) {
            f32 x50 = 0.2f / x49;
            mVelocity.z = z * x50;
            mVelocity.x = x48 * x50;
            mVelocity.y = y * x50;
        }
    }
    mFollowPosition.y = mPosition.y;
    mFollowPosition.x = mPosition.x;
    mFollowPosition.z = mPosition.z;
    if (mFistShadow) {
        copy<3>(&b64[5], &mFollowPosition);
        f32 maxShadowY = mStartPosition.y + 3.5f;
        if (mPosition.y > maxShadowY) b64[6] = maxShadowY;
        mFistShadow->setPosition((sead::Vector3f*)&b64[5]);
        sead::Matrix33f* shadowMatrix = mFistShadow->editRotation();
        sinCos((f32*)b64, &b64[4], mAngle);
        f32 x60 = b64[4];
        f32 x61 = b64[0];
        shadowMatrix->m[1][1] = 1.0f;
        shadowMatrix->m[2][1] = 0.0f;
        shadowMatrix->m[1][0] = 0.0f;
        shadowMatrix->m[1][2] = 0.0f;
        shadowMatrix->m[0][1] = 0.0f;
        shadowMatrix->m[0][0] = x60;
        shadowMatrix->m[0][2] = x61;
        shadowMatrix->m[2][0] = -x61;
        shadowMatrix->m[2][2] = x60;
    }
}

bool EnemyKnuckleMaster::isInRange()
{
    EnemyBase::isInRange();
    return true;
}

void EnemyKnuckleMaster::exitKnuckleAttack(s32 next)
{
    ActorModel* model = mModel;
    if (model) {
        model->mAlpha = 1.0f;
        mEnemyFlags |= 1;
    }
    if (next != 4) {
        mIsAttacking = false;
        changeHitAttr(mDefaultHitAttr);
        mStateValue = 0.0f;
    }
}

void EnemyKnuckleMaster::enterKnuckleAttack()
{
    f32 x;
    mCodeMask = 0xD9F;
    mEnemyFlags |= 0xB7;
    mFollowRate = 0.05f;
    mMaxFollowSpeed = 0.0f;
    mGravity = 0.0f;
    mTurnRate = 0.0f;
    if ((u8)mStateMachine.mPrevState == cState_Reaction) return;
    f32 lifeRate_ = getLifeRate();
    s32 waitFrames = toInt(lifeRate_ * 120.0f + (1.0f - lifeRate_) * 0.0f);
    mAttackTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mAttackTimer.mRate = 0.0f;
    } else {
        mAttackTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mAttackTimer.mTime = 0;
    mStep = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsAttacking = true;
    mWasBlocked = false;
    changeHitAttr(mKnuckleHitAttr);
    playAnim(4, -1, 0);
}

void EnemyKnuckleMaster::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s8 kind = damage->mKind;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (mHitAttr == mDownHitAttr && reaction != cRT_None && ((u8)mStateMachine.mState == cState_Down && mStep == 2 ? 1 : 0) == 0) {
        playAnim(0xA, -1, 0);
        return;
    }
    if (kind != 5) return;
    sPlayerMgr2->startSwordRecoil(false, 0.5f);
}

EnemyReactionKind EnemyKnuckleMaster::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 isBlocked;
    s8 kind = damage->mKind;
    s16 life = mLife;
    s32 isDamage = (u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3 ? 1 : 0;
    if (life > 0 || isDamage == 0) {
        s32 v2 = kind;
        s32 v3 = 7;
        if (v2 != v3) {
            v2 = kind;
            v3 = 0xA;
            if (v2 != v3) {
                v2 = kind;
                v3 = 9;
            }
        }
        if (v2 == v3) {
            showHit(mHit, 0xC, 1, 1);
            return (EnemyReactionKind)33;
        }
        if (kind != 1) {
            if (mIsAttacking == 1) {
                if (reaction == cRT_AttackBack || reaction == cRT_KnockBack) {
                    showHit(mHit, 0xC, 1, 1);
                    return cRT_None;
                }
                if (kind == 6 || kind == 5) return cRT_ZeroKnockBack;
            } else {
                if (isDamage != 0) {
                    if (mDownStartLife - life < 0x5A && mDownTimer.mTime < mDownTimer.mDuration) return cRT_ZeroKnockBack;
                    if ((u8)mStateMachine.mState == cState_Down && mStep == 1) {
                        mDownTimer.mDuration = 0;
                        mDownTimer.mRate = 0.0f;
                        mDownTimer.mTime = 0;
                    }
                    if (mLife <= 0) return (EnemyReactionKind)33;
                    s32 shapeMaterial = getShapeMaterial(mHitBody == 0 ? mBodyShape : mBody2Shape);
                    if (shapeMaterial == 7) {
                        s8 state = mStateMachine.mState;
                        if (state != 8 && state != 0xA) {
                            isBlocked = 1;
                            goto L87;
                        }
                    }
                    isBlocked = 0;
                L87:;
                    setShapeAttribute(mBodyShape, 7, 0, 1);
                    setShapeAttribute(mBody2Shape, 7, 0, 1);
                    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                    if (isBlocked == 0 || kind != 5) return (EnemyReactionKind)33;
                    sPlayerMgr2->startSwordRecoil(&mPosition, false, 0.5f);
                    return (EnemyReactionKind)33;
                }
                if ((reaction == cRT_AttackBack || reaction == cRT_SandRodFaint) && (u8)mStateMachine.mState == cState_Down) return (EnemyReactionKind)33;
            }
            return reaction;
        }
        if (mDownStartLife - life < 0x5A && mDownTimer.mTime < mDownTimer.mDuration) {
            if (mFireTimer.mTime >= mFireTimer.mDuration) {
                mFireTimer.mDuration = 0x3C;
                mFireTimer.mRate = 0.016666668f;
                mFireTimer.mTime = 0;
                return cRT_ZeroKnockBack;
            }
        } else if ((u8)mStateMachine.mState == cState_Down && mStep == 1) {
            mDownTimer.mDuration = 0;
            mDownTimer.mRate = 0.0f;
            mDownTimer.mTime = 0;
        }
        return (EnemyReactionKind)33;
    }
    mEnemyFlags |= 0x4000;
    mBossEvent.mCameraMode = cBossCameraMode_Fixed;
    mBossEvent.startDie();
    return cRT_None;
}

void EnemyKnuckleMaster::startDie()
{
    mStateMachine.change(cState_Die);
}

bool EnemyKnuckleMaster::onCollide(ContactInfo* contact)
{
    sead::Vector3f toFloor;
    f32 x;
    f32 y;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if ((u8)mStateMachine.mState == cState_SlapAttack) {
        s32 step = (s16)mStep;
        if ((step == 0 || step == 1) && mIsLeveledUp == 1) {
            ActorMgr* sActorMgr2 = sActorMgr;
            if (sActorMgr2) {
                ActorBase** actors = sActorMgr2->mTable.mActors;
                ActorBase** end = sActorMgr2->mTable.mEnd;
                while (actors != end) {
                    ActorBase** found = sActorMgr2->findNextActor(cActorId_MojFloorBreakDokuro, actors);
                    actors = found;
                    if (found == end) break;
                    ActorBase* floor = *actors;
                    floor = sead::DynamicCast<MojFloorBreakBase>(floor);
                    if (floor) {
                        toFloor.setSub(*(sead::Vector3f*)((u8*)floor + 0x3D0), mPosition);
                        y = toFloor.y;
                        if (y < 1.0f && y > -1.0f) {
                            f32 x9 = toFloor.x;
                            f32 z = toFloor.z;
                            if (x9 * x9 + z * z < 4.0f) ((MojFloorBreakBase*)floor)->requestBreak();
                        }
                        actors = &actors[1];
                    }
                }
            }
        }
    }
    if (contact->mNormal.y < 0.1f) {
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MojFloorBreakDokuro) return false;
        }
        mContactNormal.setAdd(mContactNormal, contact->mNormal);
    }
    return EnemyBase::onCollide(contact);
}

void EnemyKnuckleMaster::calc()
{
    s32 nextPulseKind;
    f32 x;
    u8 pulseKind = mPulseKind;
    if (pulseKind == 0) {
        f32 lifeRate_ = getLifeRate();
        if (lifeRate_ > 0.4f) goto L21;
        nextPulseKind = 1;
        if (mLife > 0) goto L20;
    } else {
        if (pulseKind != 1 || getLifeRate() > 0.2f) goto L21;
        nextPulseKind = 2;
        if (mLife > 0) goto L20;
    }
    nextPulseKind = 0;
L20:;
    mPulseKind = nextPulseKind;
L21:;
    s32 state = updateDamage();
    if (state != 0) {
        s8 state2 = mStateMachine.mState;
        if (state2 != 4 && state2 != 0xA && state2 != 5 && state2 != 9 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        u32 time = mFireTimer.mTime;
        if (time < mFireTimer.mDuration) mFireTimer.mTime = (s32)time + 1;
        f32 velocityY = mVelocity.y - mGravity;
        if (velocityY < -0.8f) velocityY = -0.8f;
        mVelocity.y = velocityY;
        mContactNormal.x = 0.0f;
        mContactNormal.y = 0.0f;
        mContactNormal.z = 0.0f;
        s8 state3 = mStateMachine.mState;
        if ((state3 == 8 || state3 == 4) && mStunEffect.mEvent && (state3 == 8 && mStep == 2 ? 1 : 0) == 0) playSE2(sead::SafeString("SE_EN_FAINT"), NULL);
        move();
        updateCollision();
        updateModel(NULL, 0);
        state = mStateMachine.mState;
        if (state != 0 && state != 3) setPlayerLook(2, 4.0f);
    }
}

void EnemyKnuckleMaster::executeDie()
{
    s32 isShown;
    s32 nextFlags;
    if (mStep == 0) {
        u32 time = mAttackTimer.mTime;
        u32 duration = mAttackTimer.mDuration;
        u32 oldTime = time;
        if (oldTime < duration) time = (s32)time + 1;
        s32 framesLeft = duration - time;
        if (oldTime < duration) mAttackTimer.mTime = time;
        approachIn(&mAngle, 0, framesLeft);
        if (isAnimEnd()) {
            playAnim(0xC, -1, 0);
            mStep++;
        }
        updateShadow();
    }
    s32 isDone = mBossEvent.updateDie();
    s32 enemyFlags = mEnemyFlags;
    if (mBossEvent.mExplosionTimer.mTime < mBossEvent.mExplosionTimer.mDuration) {
        isShown = 1;
        nextFlags = enemyFlags | 1;
    } else {
        isShown = 0;
        nextFlags = enemyFlags & ~1;
    }
    mEnemyFlags = nextFlags;
    mFistShadow->setVisible(isShown);
    if (isDone != 0) mEnemyFlags |= 0x2000;
}

void EnemyKnuckleMaster::executeDown()
{
    s32 step = (s16)mStep;
    if (step == 0) {
        if (isAnimFrame(54.0f)) {
            makeVector(&mVelocity, mAngle, -0.45f);
            mStep++;
        }
        approach(&mAngle, mTargetAngle, 0.25f);
    } else if (step == 1) {
        s32 takenDamage = mDownStartLife - mLife;
        s32 anim_ = getAnim();
        if (takenDamage <= 0x5A) {
            u32 time = mDownTimer.mTime;
            if (time < mDownTimer.mDuration) {
                s32 v19 = anim_;
                s32 v20 = 7;
                if (v19 != v20) {
                    v19 = anim_;
                    v20 = 0xA;
                }
                mDownTimer.mTime = (s32)time + 1;
                if (v19 != v20) goto L9D;
                if (isAnimEnd()) {
                    playAnim(8, -1, 0);
                    goto L9D;
                }
                if (anim_ != 7 || !isAnimFrame(75.0f)) goto L9D;
                mEnemyFlags |= 128;
                goto L9D;
            }
        }
        changeHitAttr(mDefaultHitAttr);
        disableAttack();
        setShapeAttribute(mBodyShape, 7, 0, 1);
        setShapeAttribute(mBody2Shape, 7, 0, 1);
        playAnim(9, -1, 0);
        if (!mIsLeveledUp && mLife <= 0xF0) {
            xlink::EventELink* event2 = mStunEffect.mEvent;
            if (event2 && event2->mId == mStunEffect.mId) {
                event2->mFlags = event2->mFlags & ~0x44 | 8;
                event2->killEmitterSet();
            }
            mStateMachine.change(cState_LevelUp);
            return;
        }
        xlink::EventELink* event = mStunEffect.mEvent;
        if (event && event->mId == mStunEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mStep++;
    } else if (step == 2 && isAnimEnd()) {
        mStateMachine.change(cState_Disappear);
        return;
    }
L9D:;
    mVelocity.setMul(mVelocity, 0.85f);
    f32 y = mStartPosition.y;
    if (y > mPosition.y) {
        mPosition.y = y;
        mVelocity.y = getGroundVelocityY();
    }
    updateShadow();
}

void EnemyKnuckleMaster::executeHide()
{
    mPosition = mStartPosition;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    if (!sPlayerMgr) return;
    mStateMachine.change(cState_Appear);
}

void EnemyKnuckleMaster::executeWait()
{
    sead::Vector3f target;
    s32 nextState;
    getTargetPosition(&target);
    target.y = mStartPosition.y;
    follow(&target, true, 6.0f);
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled()) {
            if (mIsLeveledUp == 1 && mSlapRepeats <= 1) {
                nextState = 6;
            } else {
                mSlapRepeats = 0;
                nextState = 7;
            }
            mStateMachine.change(nextState);
        }
    }
}

EnemyKnuckleMaster::EnemyKnuckleMaster(ActorParam* param)
    : EnemyBase(param, &sEnemyKnuckleMasterParam), mBossEvent(this, true)
{
    s32 modelArg[15];
    s32 b40[5];
    f32 x;
    s32 v21;
    mAnimHeap.mHeap = NULL;
    mDownHitAttr = NULL;
    mKnuckleHitAttr = NULL;
    s32 v = data_00697514;
    s32 v2 = data_00697518;
    mBossEvent.mDieFunction[0] = v;
    mBossEvent.mDieFunction[1] = v2;
    mStateValue = 0.0f;
    mFollowRate = 0.0f;
    mGravity = 0.0f;
    mTurnRate = 0.0f;
    mDownStartLife = mLife;
    mStep = 0;
    mIsAttacking = false;
    mWasBlocked = false;
    field<u8>(this, 0x9EC) = 0;
    mHasPlayerFallen = false;
    mWasPlayerInWall = false;
    mSlapRepeats = 0;
    mIsLeveledUp = false;
    mCenterJoint = 0xFFFF;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mFadeTimer.mTime = 0;
    mFadeTimer.mDuration = 0;
    mFadeTimer.mRate = 1.0f;
    mAppearTimer.mTime = 0;
    mAppearTimer.mDuration = 0;
    mAppearTimer.mRate = 1.0f;
    mAttackTimer.mTime = 0;
    mAttackTimer.mDuration = 0;
    mAttackTimer.mRate = 1.0f;
    mDownTimer.mTime = 0;
    mDownTimer.mDuration = 0;
    mDownTimer.mRate = 1.0f;
    mFireTimer.mTime = 0;
    mFireTimer.mDuration = 0;
    mFireTimer.mRate = 1.0f;
    mBlockedTimer.mDuration = 0xFFFF;
    mBlockedTimer.mRate = 0.000015259022f;
    mBlockedTimer.mTime = 0;
    mFollowStartTimer.mDuration = 0xFFFF;
    mFollowStartTimer.mRate = 0.000015259022f;
    mFollowStartTimer.mTime = 0;
    mTargetAngle = 0;
    mStateMachine.mOwner = NULL;
    mStunEffect.mEvent = NULL;
    mFistShadow = NULL;
    mFollowPosition = *&sead::Vector3f::zero;
    mPlayerPosition = *&sead::Vector3f::zero;
    mSlapPoints.mPtrNum = 0;
    mSlapPoints.mPtrNumMax = 0;
    mSlapPoints.mPtrs = NULL;
    mFreeSlapPoint = NULL;
    mSlapPointWork = NULL;
    if (mSlapPointBuffer) {
        s32 v3 = 0;
        s32 i = 7;
        mFreeSlapPoint = (void*)mSlapPointBuffer;
        do {
            i--;
            field<s32>(this, v3 * 4 + 0xAF4) = (s32)((u8*)this + v3 * 4 + 0xB00);
            v3 += 3;
        } while (i != 0);
        mSlapPointBuffer[7].x = 0.0f;
        mSlapPointWork = (void*)mSlapPointBuffer;
        mSlapPoints.setBuffer(8, (void*)mSlapPointPtrs);
    }
    mContactNormal = *&sead::Vector3f::zero;
    mFocusPosition = mStartPosition;
    mFocusRate = 0.0f;
    s32 v5 = data_0069751C;
    s32 v6 = data_00697520;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v5;
    mCollideDelegate.mFunction[1] = v6;
    mShadowModel = NULL;
    mShadowJointNum = 0;
    mShadowJoints = NULL;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    Shadow* shadow = createShadow(0);
    mFistShadow = shadow;
    if (shadow) shadow->followActor();
    mDownHitAttr = getHitAttr(1);
    mKnuckleHitAttr = getHitAttr(2);
    ModelData* model = sShadowMgr->getModel(5, mProfile->mModelResources[1]);
    new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelArg)->mModelData = model;
    ((ModelCreateArg*)modelArg)->mSource = NULL;
    ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelArg)->unk1D = 1;
    ((ModelCreateArg*)modelArg)->mFlags = 0;
    ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelArg)->mModelKind = 1;
    ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelArg)->unk2C = 0;
    ((ModelCreateArg*)modelArg)->unk28 = 0;
    ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelArg));
    mShadowModel = actorModel;
    mFistShadow->mVolume->setModel(actorModel);
    ModelData* modelData = mModel->mModelData;
    H3dModel* model2 = mShadowModel->mModelData->mModel;
    field<s32>(b40, 0xC) = (s32)model2;
    H3dModel* model3 = modelData->mModel;
    u16 v12 = field<u16>(model2, 0x74);
    field<s32>(b40, 0x8) = v12;
    u16 v13 = field<u16>(model3, 0x74);
    if (v12 > 0) {
        void* p = operator new[](v12 << 1, NULL, 4);
        if (p) {
            mShadowJoints = (s16*)p;
            mShadowJointNum = v12;
        }
    }
    for (s32 j = 0; j < field<s32>(b40, 0x8); j++) {
        s32 k = 0;
        s32 v15 = field<s32>(field<s32>(field<s32>(b40, 0xC), 0x70), j * 100 + 0x5C);
        *((u32)mShadowJointNum > (u32)j ? &mShadowJoints[j] : mShadowJoints) = -1;
        if (v13 > 0) {
            for (;;) {
                bool v16 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v15))->isEqual((const char*)field<s32>(model3->mBones, k * 100 + 0x5C));
                s32 v17 = v16 ? 1 : 0;
                if (v17 != 0) break;
                k++;
                if (k >= v13) goto L13A;
            }
            *((u32)mShadowJointNum > (u32)j ? &mShadowJoints[j] : mShadowJoints) = k;
        }
    L13A:;
    }
    disablePush();
    mAnimHeap.create(false);
    sead::Heap* heap = mAnimHeap.mHeap;
    if (!heap) {
        v21 = 1;
    } else {
        v21 = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    createAnim(0xE);
    addAnim(0, "wait00");
    addAnim(1, "op00");
    addAnim(2, "slap00");
    addAnim(3, "charge_st");
    addAnim(4, "charge_st_loop");
    addAnim(5, "charge_md");
    addAnim(6, "charge_ed");
    addAnim(7, "down_st");
    addAnim(8, "down_md");
    addAnim(9, "down_ed");
    addAnim(0xA, "down_damage");
    addAnim(0xB, "end_st");
    addAnim(0xC, "end_ed");
    addAnim(0xD, "change00");
    startAnim();
    createMaterialAnim(2);
    addMaterialAnim(0, "change00");
    addMaterialAnim(1, "end_st");
    startMaterialAnim();
    sead::Heap* heap2 = (sead::Heap*)v21;
    if (v21 != 1) sHeapMgr->setCurrentHeap(heap2);
    mEnemyFlags &= ~0x200;
    mCenterJoint = mModel->findJoint("center");
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyKnuckleMaster::enterHide, &EnemyKnuckleMaster::executeHide, NULL);
    mStateMachine.registerState(cState_FAppear, "cState_FAppear", &EnemyKnuckleMaster::enterFAppear, &EnemyKnuckleMaster::executeFAppear, &EnemyKnuckleMaster::exitFAppear);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyKnuckleMaster::enterAppear, &EnemyKnuckleMaster::executeAppear, &EnemyKnuckleMaster::exitAppear);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyKnuckleMaster::enterWait, &EnemyKnuckleMaster::executeWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyKnuckleMaster::enterReaction, &EnemyKnuckleMaster::executeReaction, NULL);
    mStateMachine.registerState(cState_Disappear, "cState_Disappear", &EnemyKnuckleMaster::enterDisappear, &EnemyKnuckleMaster::executeDisappear, NULL);
    mStateMachine.registerState(cState_SlapAttack, "cState_SlapAttack", &EnemyKnuckleMaster::enterSlapAttack, &EnemyKnuckleMaster::executeSlapAttack, &EnemyKnuckleMaster::exitSlapAttack);
    mStateMachine.registerState(cState_KnuckleAttack, "cState_KnuckleAttack", &EnemyKnuckleMaster::enterKnuckleAttack, &EnemyKnuckleMaster::executeKnuckleAttack, &EnemyKnuckleMaster::exitKnuckleAttack);
    mStateMachine.registerState(cState_Down, "cState_Down", &EnemyKnuckleMaster::enterDown, &EnemyKnuckleMaster::executeDown, &EnemyKnuckleMaster::exitDown);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyKnuckleMaster::enterDie, &EnemyKnuckleMaster::executeDie, NULL);
    mStateMachine.registerState(cState_LevelUp, "cState_LevelUp", &EnemyKnuckleMaster::enterLevelUp, &EnemyKnuckleMaster::executeLevelUp, &EnemyKnuckleMaster::enableAttacks);
    mEnemyFlags |= 0x8000;
    setMoveKind(1);
    mStateMachine.change(cState_FAppear);
    setShapeAttribute(mBodyShape, 7, 0, 1);
    setShapeAttribute(mBody2Shape, 7, 0, 1);
    sSoundMgr->prepareBossBgm(0x3C);
    ActorModel* actorModel2 = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel2->mFlags |= 0x90000;
    mIceReaction = 5;
    setFreezeFrames(-1, -1);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
}

EnemyKnuckleMaster::~EnemyKnuckleMaster()
{

}

void multiplyMatrix(sead::Matrix34f* out, sead::Matrix33f* a, sead::Matrix34f* b)
{
    f32 m = a->m[0][0];
    f32 m2 = b->m[0][0];
    f32 m3 = b->m[0][1];
    f32 m4 = a->m[1][0];
    f32 m5 = b->m[0][2];
    f32 m6 = b->m[0][3];
    f32 m7 = a->m[2][0];
    f32 m8 = b->m[1][1];
    f32 m9 = b->m[1][2];
    f32 m10 = a->m[0][1];
    f32 m11 = b->m[1][0];
    f32 m12 = b->m[1][3];
    f32 m13 = a->m[1][1];
    f32 m14 = a->m[2][1];
    f32 m15 = a->m[0][2];
    f32 m16 = b->m[2][2];
    f32 m17 = b->m[2][3];
    f32 m18 = b->m[2][0];
    f32 m19 = a->m[1][2];
    f32 m20 = b->m[2][1];
    f32 m21 = a->m[2][2];
    out->m[0][2] = m * m5 + m10 * m9 + m15 * m16;
    out->m[0][3] = m * m6 + m10 * m12 + m15 * m17;
    out->m[1][0] = m4 * m2 + m13 * m11 + m19 * m18;
    out->m[1][1] = m4 * m3 + m13 * m8 + m19 * m20;
    out->m[1][2] = m4 * m5 + m13 * m9 + m19 * m16;
    out->m[1][3] = m4 * m6 + m13 * m12 + m19 * m17;
    out->m[2][0] = m7 * m2 + m14 * m11 + m21 * m18;
    out->m[2][3] = m7 * m6 + m14 * m12 + m21 * m17;
    out->m[0][0] = m * m2 + m10 * m11 + m15 * m18;
    out->m[0][1] = m * m3 + m10 * m8 + m15 * m20;
    out->m[2][1] = m7 * m3 + m14 * m8 + m21 * m20;
    out->m[2][2] = m7 * m5 + m14 * m9 + m21 * m16;
}
