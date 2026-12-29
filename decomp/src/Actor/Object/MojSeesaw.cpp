#include "Actor/Object/MojSeesaw.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069D7A8[];
extern s32 data_0069D7B0;
extern s32 data_0069D7B4;
extern u8 data_0069D7B8[];

bool MojSeesaw::onHit(ContactInfo* contact)
{
    sead::Vector3f right;
    sead::Vector3f offset;
    sead::Vector3f hitPosition;
    f32 x;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Ice) {
        hitPosition = contact->mPosition;
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            x = actor->mPosition.x;
            f32 y = actor->mPosition.y;
            hitPosition.z = actor->mPosition.z;
            hitPosition.x = x;
            hitPosition.y = y;
        }
        f32 offsetX = mPosition.x - hitPosition.x;
        f32 offsetZ = mPosition.z - hitPosition.z;
        if (offsetX * offsetX + offsetZ * offsetZ < 4.0f) {
            mStateMachine.change(cState_Freeze);
            return true;
        }
        if ((u8)mStateMachine.mState == cState_Wait) {
            s32 groundActorId = sPlayerMgr->getGroundActorId();
            if (groundActorId != mId) {
                s32 targetAngle = mTargetAngle;
                offset.setSub(hitPosition, mPosition);
                right = *&sead::Vector3f::ex;
                rotateY(&right, mAngle);
                f32 side = offset.x * right.x + offset.z * right.z;
                if (!(side > 0.0f)) {
                    if (side < 0.0f) mTargetAngle = sMojSeesawTiltAngle;
                } else {
                    mTargetAngle = toInt(-((f32)sMojSeesawTiltAngle));
                }
                if (mTargetAngle != targetAngle) {
                    mHasReachedTarget = false;
                    mHasBounced = false;
                }
            }
        }
    }
    return false;
}

bool MojSeesaw::isIceContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    return otherAttr && otherAttr->mHitKind == cHitKind_Ice ? 1 : 0;
}

void MojSeesaw::executeFreeze()
{
    if ((s32)mStateMachine.mTimer >= 0xF0) mStateMachine.change(cState_Recover);
}

void MojSeesaw::updateTilt()
{
    s32 targetAngle = mTargetAngle;
    if ((u8)mStateMachine.mState == cState_Wait || mJointCallback.mAngle != targetAngle) {
        s32 sMojSeesawBounceSpeedMin2 = sMojSeesawBounceSpeedMin;
        s32 sMojSeesawBounceSpeedMax2 = sMojSeesawBounceSpeedMax;
        if (!mHasBounced) {
            if (mHasReachedTarget) {
                s32 sMojSeesawBounceAngle2 = sMojSeesawBounceAngle;
                if (targetAngle != sMojSeesawTiltAngle) sMojSeesawBounceAngle2 = toInt(-((f32)sMojSeesawBounceAngle2));
                mHasBounced = chaseRate(&mJointCallback.mAngle, sMojSeesawBounceAngle2, sMojSeesawBounceSpeedMax2, sMojSeesawBounceSpeedMin2, 0.2f);
                return;
            }
            bool hasReachedTarget = chaseRate(&mJointCallback.mAngle, targetAngle, sMojSeesawTiltSpeedMax, sMojSeesawTiltSpeedMin, 0.4f);
            mHasReachedTarget = hasReachedTarget;
            if (hasReachedTarget) playSE(sead::SafeString("SE_Seesaw_BoundFloor"), NULL);
        } else {
            bool isAtRest = mIsAtRest;
            bool isAtRestNow = chaseRate(&mJointCallback.mAngle, targetAngle, sMojSeesawBounceSpeedMax2, sMojSeesawBounceSpeedMin2, 0.2f);
            mIsAtRest = isAtRestNow;
            if (isAtRestNow && !isAtRest) playSE(sead::SafeString("SE_Seesaw_BoundFixFloor"), NULL);
        }
    }
}

void MojSeesaw::executeRecover()
{
    s32 a2;                                                 // the declaration lacks this one
    u32 duration = mRecoverTimer.mDuration;
    if ((s32)duration != 0) a2 = mRecoverTimer.mTime;
    f32 rate = (s32)duration == 0 || (s32)a2 == 0 ? 0.0f : (duration <= a2 ? 1.0f : (f32)(u32)a2 * mRecoverTimer.mRate);
    if (rate >= 0.15f) {
        if (rate <= 0.7f) {
            mShakeRate = 1.0f;
        } else {
            s32 framesToEnd = toInt((1.0f - rate) * (f32)(u32)duration);
            if (framesToEnd <= 1) framesToEnd = 1;
            f32 shakeRate = mShakeRate;
            mShakeRate = shakeRate + (0.0f - shakeRate) * (1.0f / (f32)framesToEnd);
        }
    } else {
        s32 framesToFull = toInt((0.15f - rate) * (f32)(u32)duration);
        if (framesToFull <= 1) framesToFull = 1;
        f32 shakeRate2 = mShakeRate;
        mShakeRate = shakeRate2 + (1.0f - shakeRate2) * (1.0f / (f32)framesToFull);
    }
    s32 shakeAngle = mShakeAngle;
    f32* sinEntry = &sSinCosTable[((u32)shakeAngle >> 0x18) * 4];
    f32 shake = (*sinEntry + sinEntry[1] * ((f32)(u32)(shakeAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.02f * mShakeRate;
    mShakeOffset.z = shake;
    mShakeOffset.x = shake;
    mShakeAngle = shakeAngle + sMojSeesawShakeSpeed;
    u32 time = mRecoverTimer.mTime;
    if (time < mRecoverTimer.mDuration) {
        mRecoverTimer.mTime = (s32)time + 1;
        playSE2(sead::SafeString("SE_Seesaw_MELT_PRE"), NULL);
        return;
    }
    mStateMachine.change(cState_Wait);
    playSE(sead::SafeString("SE_Seesaw_MELT"), NULL);
}

void MojSeesaw::enterWait()
{

}

void MojSeesaw::enterFreeze()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 1;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->playIfChanged(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
}

void MojSeesaw::calc()
{
    sead::Vector3f position;
    f32 x;
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1000, (ContactDelegate*)&mHitFilter, NULL);
    mStateMachine.execute();
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateTilt();
    position.setAdd(mPosition, mShakeOffset);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = position.x;
    model->mMatrix.m[1][3] = position.y;
    model->mMatrix.m[2][3] = position.z;
    mModel->updateMatrix();
    updateShapes();
}

void MojSeesaw::updateShapes()
{
    sead::Vector3f hitShapePosition;
    sead::Vector3f shapePosition;
    sead::Vector3f vector;
    f32 x;
    vector = *&sead::Vector3f::zero;
    CollisionShapeOrientedBox* shape = mShape;
    makeRotationZXY(&shape->mRotation, 0, mAngle, mJointCallback.mAngle);
    shapePosition.setAdd(mPosition, sMojSeesawShapeOffset);
    shape->mPosition = shapePosition;
    f32 x9 = sMojSeesawShapeSize.x;
    f32 heap = flt((s32)data_0075D524);
    shape->mSize.z = data_0075D528;
    shape->mSize.x = x9;
    shape->mSize.y = heap;
    shape->update();
    CollisionShapeOrientedBox* hitShape = mHitShape;
    makeRotationZXY(&hitShape->mRotation, 0, mAngle, mJointCallback.mAngle);
    hitShapePosition.setAdd(mPosition, sMojSeesawHitShapeOffset);
    hitShape->mPosition = hitShapePosition;
    f32 x22 = sMojSeesawHitShapeSize.x;
    f32 heap2 = flt((s32)data_0075D53C);
    hitShape->mSize.z = data_0075D540;
    hitShape->mSize.x = x22;
    hitShape->mSize.y = heap2;
    hitShape->update();
}

void MojSeesaw::onTouch(s32* actorId, bool isTouching)
{
    sead::Vector3f offset;
    sead::Vector3f right;
    f32 x;
    if ((u8)mStateMachine.mState == cState_Wait && isPlayerId(actorId)) {
        Animator* animator = mAnimator;
        if (animator->mTracks->mAnim != 1 || animator->mTracks->mFrame == 0.0f) {
            s32 groundActorId = sPlayerMgr->getGroundActorId();
            if (groundActorId == mId && !sPlayerMgr->isPlayerState(0x14)) {
                s32 targetAngle = mTargetAngle;
                offset.setSub(*Actor::getPlayerPosition(), mPosition);
                right = *&sead::Vector3f::ex;
                rotateY(&right, mAngle);
                f32 side = offset.x * right.x + offset.z * right.z;
                if (!(side > 0.0f)) {
                    if (side < 0.0f) mTargetAngle = sMojSeesawTiltAngle;
                } else {
                    mTargetAngle = toInt(-((f32)sMojSeesawTiltAngle));
                }
                if (mTargetAngle != targetAngle) {
                    mHasReachedTarget = false;
                    mHasBounced = false;
                }
            }
        }
    }
}

void MojSeesaw::exitRecover(s32 next)
{
    mShakeOffset.x = 0.0f;
    mShakeOffset.y = 0.0f;
    mShakeOffset.z = 0.0f;
    mAnimator->mTracks->mSpeed = -1.0f;
}

void MojSeesaw::enterRecover()
{
    mRecoverTimer.mDuration = 0x3C;
    mRecoverTimer.mRate = 0.016666668f;
    mRecoverTimer.mTime = 0;
    mShakeAngle = 0;
    mShakeRate = 0.0f;
}

void MojSeesaw::executeWait()
{
    AnimRequest request;
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    f32 frame = tracks->mFrame;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(frame <= 0.0f)) return;
    } else if (frame != tracks->mEndFrame) {
        return;
    }
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->playIfChanged(&request);
}

MojSeesaw::MojSeesaw(ActorParam* param)
    : Actor(param), mBody(new CollisionBody()), mModelBody(new CollisionBody()), mShape((CollisionShapeOrientedBox*)createShape(0)), mHitShape((CollisionShapeOrientedBox*)createShape(0))
{
    s32 bb8[28];
    sead::Vector3f& vector = *(sead::Vector3f*)&bb8[1];
    s32* ba8 = &bb8[4];
    s32* ba4 = &bb8[5];
    s32* b84 = &bb8[13];
    s32* b78 = &bb8[16];
    f32 x;
    s32 v41;
    s32 v43;
    s32 v44;
    s32 v45;
    mModel = NULL;
    mAnimator = NULL;
    mTargetAngle = 0;
    mHasReachedTarget = true;
    mHasBounced = true;
    mIsAtRest = true;
    f32 x17 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mShakeOffset.z = sead::Vector3f::zero.z;
    mRecoverTimer.mTime = 0;
    mRecoverTimer.mDuration = 0;
    mShakeOffset.x = x17;
    mShakeOffset.y = y;
    mRecoverTimer.mRate = 1.0f;
    mShakeAngle = 0;
    mShakeRate = 0.0f;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mJoint = 0;
    mJointCallback.mAngle = 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D7A8);
    mHitDelegate.mOwner = this;
    s32 v6 = data_0069D7B0;
    s32 v5 = data_0069D7B4;
    mHitFilter.mOwner = this;
    mHitFilter.mFunction[0] = v6;
    mHitFilter.mFunction[1] = v5;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069D7B8);
    mTouchDelegate.mOwner = this;
    field<s32>(bb8, 0x0) = 1;
    vector.x = 0.0f;
    vector.y = 0.0f;
    ActorModel* actorModel = createModel(1, 0, 0, field<s32>(bb8, 0x0), bits(vector.x), bits(vector.y));
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeRotationZXY(&actorModel->mMatrix, 0, mAngle, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    mAnimator = createAnimator(2, true);
    for (s32 i = 0; i < 2; i++) {
        mAnimator->loadResource(i, sMojSeesawMaterialAnimNames[i], mProfile->mModelResources[0]);
        mAnimator->bind(i, mModel);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    (s32&)vector.y = 3;
    vector.z = flt((s32)ba8);
    field<s32>(b78, 0x18) = 0xA;
    field<u8>(b78, 0x1C) = 0;
    (s32&)vector.x = 1;
    field<s32>(ba8, 0x0) = 0;
    field<f32>(ba4, 0x0) = 0.0f;
    field<f32>(ba4, 0x4) = 1.0f;
    field<f32>(ba4, 0x8) = -1.0f;
    field<f32>(ba4, 0xC) = 1.0f;
    field<s8>(ba4, 0x10) = -1;
    mAnimator->play((AnimRequest*)&vector);
    (s32&)vector.x = (s32)"point";
    s32 joint = mModel->findJoint("point");
    mJointCallback.mJoint = joint;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[joint];
    h3dBoneTransform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    s32 x50 = bits(sead::Vector3f::zero.x);
    s32 y2 = bits(sead::Vector3f::zero.y);
    field<s32>(ba4, 0x8) = bits(sead::Vector3f::zero.z);
    field<s32>(ba4, 0x0) = x50;
    field<s32>(ba4, 0x4) = y2;
    CollisionShapeOrientedBox* shape = mShape;
    makeRotationZXY(&shape->mRotation, 0, mAngle, mJointCallback.mAngle);
    ((sead::Vector3f*)ba4)->setAdd(mPosition, sMojSeesawShapeOffset);
    shape->mPosition.x = field<f32>(ba4, 0x0);
    shape->mPosition.y = field<f32>(ba4, 0x4);
    shape->mPosition.z = field<f32>(ba4, 0x8);
    f32 x59 = sMojSeesawShapeSize.x;
    f32 heap = flt((s32)data_0075D524);
    shape->mSize.z = data_0075D528;
    shape->mSize.x = x59;
    shape->mSize.y = heap;
    field<u16>(bb8, 0x0) = 0xA1;
    field<s32>(bb8, 0x0) = 0xA1;
    shape->mAttribute = field<u16>(bb8, 0x0);
    shape->update();
    CollisionShapeOrientedBox* hitShape = mHitShape;
    makeRotationZXY(&hitShape->mRotation, 0, mAngle, mJointCallback.mAngle);
    ((sead::Vector3f*)ba4)->setAdd(mPosition, sMojSeesawHitShapeOffset);
    hitShape->mPosition.x = field<f32>(ba4, 0x0);
    hitShape->mPosition.y = field<f32>(ba4, 0x4);
    hitShape->mPosition.z = field<f32>(ba4, 0x8);
    f32 x72 = sMojSeesawHitShapeSize.x;
    f32 heap2 = flt((s32)data_0075D53C);
    hitShape->mSize.z = data_0075D540;
    hitShape->mSize.x = x72;
    hitShape->mSize.y = heap2;
    hitShape->update();
    mBody->mShape = mShape;
    mBody->update();
    field<s32>(b84, 0x0) = mId;
    mBody->setOwner((s32*)b84);
    mBody->mRoom = (u16)param->mRoom;
    mBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    sCollisionMgr->addBody(mBody, 3);
    mModelBody->loadModel("Actor/Seesaw.kcl");
    makeRotationXYZ((sead::Matrix33f*)ba8, 0, mAngle, 0);
    CollisionModel* model3 = mModelBody->mModel;
    f32 x89 = field<f32>(ba8, 0x0) - model3->mRotation.m[0][0];
    if (-1.1920929e-7f <= x89 && x89 <= 1.1920929e-7f) {
        f32 x90 = field<f32>(ba4, 0x0) - model3->mRotation.m[0][1];
        if (-1.1920929e-7f <= x90 && x90 <= 1.1920929e-7f) {
            f32 x91 = field<f32>(ba4, 0x4) - model3->mRotation.m[0][2];
            if (-1.1920929e-7f <= x91 && x91 <= 1.1920929e-7f) {
                f32 x92 = field<f32>(ba4, 0x8) - model3->mRotation.m[1][0];
                if (-1.1920929e-7f <= x92 && x92 <= 1.1920929e-7f) {
                    f32 x93 = field<f32>(ba4, 0xC) - model3->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x93 && x93 <= 1.1920929e-7f) {
                        f32 x94 = field<f32>(ba4, 0x10) - model3->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x94 && x94 <= 1.1920929e-7f) {
                            f32 x95 = field<f32>(ba4, 0x14) - model3->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x95 && x95 <= 1.1920929e-7f) {
                                f32 x96 = field<f32>(ba4, 0x18) - model3->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x96 && x96 <= 1.1920929e-7f) {
                                    f32 x97 = field<f32>(ba4, 0x1C) - model3->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x97 && x97 <= 1.1920929e-7f) {
                                        v41 = 1;
                                        goto L18C;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v41 = 0;
L18C:;
    if ((v41 ^ 1) != 0) {
        s32 v42 = model3->mFlags | 8;
        model3->mFlags = v42;
        if (field<s32>(ba8, 0x0) == 0x3F800000 && field<f32>(ba4, 0x0) == 0.0f && field<f32>(ba4, 0x4) == 0.0f && field<f32>(ba4, 0x8) == 0.0f && field<s32>(ba4, 0xC) == 0x3F800000 && field<f32>(ba4, 0x10) == 0.0f && field<f32>(ba4, 0x14) == 0.0f && field<f32>(ba4, 0x18) == 0.0f && field<s32>(ba4, 0x1C) == 0x3F800000) {
            model3->mRotation.m[0][0] = 1.0f;
            model3->mRotation.m[0][1] = 0.0f;
            model3->mRotation.m[0][2] = 0.0f;
            v43 = v42 & ~4;
            model3->mRotation.m[1][0] = 0.0f;
            model3->mRotation.m[1][1] = 1.0f;
            model3->mRotation.m[1][2] = 0.0f;
            model3->mRotation.m[2][0] = 0.0f;
            model3->mRotation.m[2][1] = 0.0f;
            model3->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model3->mRotation, (sead::Matrix33f*)ba8);
            v43 = model3->mFlags | 4;
        }
        model3->mFlags = v43;
    }
    CollisionModel* model4 = mModelBody->mModel;
    f32 x102 = param->mScale.x - model4->mScale.x;
    if (-1.1920929e-7f <= x102 && x102 <= 1.1920929e-7f) {
        f32 x103 = param->mScale.y - model4->mScale.y;
        if (-1.1920929e-7f <= x103 && x103 <= 1.1920929e-7f) {
            f32 x104 = param->mScale.z - model4->mScale.z;
            if (-1.1920929e-7f <= x104 && x104 <= 1.1920929e-7f) {
                v44 = 1;
                goto L1D1;
            }
        }
    }
    v44 = 0;
L1D1:;
    if ((v44 ^ 1) != 0) {
        model4->mFlags |= 8;
        f32 x105 = param->mScale.x;
        f32 x106 = x105 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x106 && x106 <= 1.1920929e-7f) {
            f32 x107 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x107 && x107 <= 1.1920929e-7f) {
                f32 x108 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x108 && x108 <= 1.1920929e-7f) {
                    model4->mScale.x = sead::Vector3f::ones.x;
                    model4->mScale.y = flt((s32)data_007A9258);
                    model4->mScale.z = flt((s32)data_007A925C);
                    v45 = model4->mFlags & ~2;
                    goto L214;
                }
            }
        }
        model4->mScale.x = x105;
        model4->mScale.y = param->mScale.y;
        model4->mScale.z = param->mScale.z;
        v45 = model4->mFlags | 2;
    L214:;
        model4->mFlags = v45;
    }
    mModelBody->mModel->setPosition(&mPosition);
    mModelBody->update();
    field<s32>(b84, 0x0) = mId;
    mModelBody->setOwner((s32*)b84);
    mModelBody->mRoom = (u16)param->mRoom;
    sCollisionMgr->addBody(mModelBody, 2);
    field<s32>(ba4, 0x8) = (s32)&mStateMachine;
    mEventPlayer.mStateMachine = (StateMachineBase*)field<s32>(ba4, 0x8);
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSeesaw::enterWait, &MojSeesaw::executeWait, NULL);
    mStateMachine.registerState(cState_Freeze, "cState_Freeze", &MojSeesaw::enterFreeze, &MojSeesaw::executeFreeze, NULL);
    mStateMachine.registerState(cState_Recover, "cState_Recover", &MojSeesaw::enterRecover, &MojSeesaw::executeRecover, &MojSeesaw::exitRecover);
    ((StateMachine<MojSeesaw>*)field<s32>(ba4, 0x8))->change(cState_Wait);
    s32 startAngle = (u16)param->mArgs[0] == 0 ? sMojSeesawTiltAngle : toInt(-((f32)sMojSeesawTiltAngle));
    mTargetAngle = startAngle;
    mJointCallback.mAngle = startAngle;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateTilt();
    vector.setAdd(mPosition, mShakeOffset);
    ActorModel* model5 = mModel;
    model5->mFlags |= 0x40000000;
    model5->mMatrix.m[0][3] = vector.x;
    model5->mMatrix.m[1][3] = vector.y;
    model5->mMatrix.m[2][3] = vector.z;
    mModel->updateMatrix();
    updateShapes();
}

MojSeesaw::~MojSeesaw()
{

}
