#include "Actor/Object/ObjPictureZelda.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Angle.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjPictureZelda::executeDisplay()
{

}

void ObjPictureZelda::enterDisplay()
{

}

void ObjPictureZelda::enterEventCamera()
{
    mFrames = 0;
    mCameraStep = 0;
}

f32 interpolateSmoothly(f32 start, f32 end, f32 rate)
{
    f32 t = rate / 1.0f;
    f32 x2 = t * t - t;
    f32 x3 = t * t - x2 * t * 2.0f;
    f32 smoothRate = (0.0f - x3 * 0.0f + x3 * 1.0f + (x2 * t - x2) * 1.5f + x2 * t * 0.0f) / 1.0f;
    f32 x5 = smoothRate * smoothRate - smoothRate;
    f32 x6 = smoothRate * smoothRate - x5 * smoothRate * 2.0f;
    return start - x6 * start + x6 * end + (x5 * smoothRate - x5) * 0.0f + x5 * smoothRate * 0.0f;
}

void ObjPictureZelda::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ObjPictureZelda::executeFall()
{
    f32 groundDistance = mGroundDistance;
    f32 fallOffset = mFallOffset;
    s32 hasLanded = 0;
    if (!(fallOffset > -groundDistance)) {
        s32 frames = mFrames + 1;
        mFrames = frames;
        if ((u32)frames >= 0x1E && mTiltAngle > -mLeanAngle) {
            if (0x2222222 > mTiltSpeed) chase(&mTiltSpeed, 0x2222222, 0x74822);
            s32 tiltAngle = mTiltAngle - mTiltSpeed;
            mTiltAngle = tiltAngle;
            s32 endAngle = -mLeanAngle;
            if (tiltAngle <= endAngle) {
                mTiltAngle = endAngle;
                mStateMachine.change(cState_Display);
                hasLanded = 1;
            }
        }
    } else {
        f32 velocityY = mVelocity.y - 0.06f;
        mVelocity.y = velocityY;
        mFallOffset = fallOffset + velocityY;
        if (fallOffset + velocityY <= -groundDistance) {
            if (velocityY >= -0.14999999f) {
                mFallOffset = -groundDistance;
                mFrames = 0;
            } else {
                f32 bounceY = velocityY * -0.5f;
                mVelocity.y = bounceY;
                mFallOffset = bounceY - groundDistance;
            }
        }
    }
    mPosition.y = mStartPosition.y + mFallOffset;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mTiltAngle, mAngle, &mPosition);
    if (hasLanded != 0) {
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        copyMatrix(&mBaseMatrix, &model2->mMatrix);
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void ObjPictureZelda::executeHide()
{
    if (!mModel->mIsVisible) {
        if (!isFlagOn(0)) return;
        mModel->setVisible(true);
        AnimRequest animRequest(3, 0, false);
        mAnimator->play(&animRequest);
        mAnimator->update();
        mAnimator->apply(mModel, 0);
    } else {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) goto L47;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                goto L47;
            }
            mStateMachine.change(cState_Float);
        }
    }
L47:;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mTiltAngle, mAngle, &mPosition);
    mModel->updateMatrix();
}

void ObjPictureZelda::executeMove()
{
    sead::Matrix33f newRotation;
    sead::Vector3f handPosition2;
    sead::Matrix34f handMatrix2;
    sead::Matrix33f baseRotation;
    sead::Vector3f handOffset;
    sead::Matrix33f rotation;
    sead::Vector3f handPosition;
    sead::Matrix33f handRotation;
    sead::Quatf newQuat;
    sead::Quatf from;
    sead::Quatf to;
    f32 x;
    Actor* actor = sActorMgr->mTable.findById(mTargetId);
    NpcMedium* yuga = sead::DynamicCast<NpcMedium>(actor);
    if (!yuga) return;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    Animator* animator = mAnimator;
    if (animator->mTracks->mAnim == 3) {
        s32 handJoint = (s16)yuga->mLeftHandJoint;
        sead::Matrix34f* handMatrix = &yuga->mModel->mSkeletonState->mMatrices[handJoint];
        handPosition.x = handMatrix->m[0][3];
        handPosition.y = handMatrix->m[1][3];
        handPosition.z = handMatrix->m[2][3];
        handOffset = *&sObjPictureZeldaHandOffset;
        rotateY(&handOffset, yuga->mAngle);
        handPosition.setAdd(handPosition, handOffset);
        chase(&mAngle, yuga->mAngle + (s32)(s32)0x80000000, 0x4444440);
        bool hasReached = chaseRate(&mPosition, handPosition, 0.1f, 0.05f, 3.40282347e38f);
        if (!mIsHeld && yuga->mAnim == 8) mIsHeld = hasReached;
        makeRotationXY(&rotation, mTiltAngle, mAngle);
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrix(&model->mMatrix, &rotation, &mPosition);
        makeMatrix(&mBaseMatrix, &rotation, &mPosition);
    } else if (animator->mPrevTracks->mAnim != 3 || (mFrames == 0 && !(animator->mPrevWeight > 0.0f))) {
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        s32 handJoint3 = (s16)yuga->mLeftHandJoint;
        copyMatrix(&model3->mMatrix, &yuga->mModel->mSkeletonState->mMatrices[handJoint3]);
    } else {
        s32 handJoint2 = (s16)yuga->mLeftHandJoint;
        nn::math::MTX34Copy(&handMatrix2, &yuga->mModel->mSkeletonState->mMatrices[handJoint2]);
        s32 frames = mFrames;
        if (frames != 0) mFrames = frames - 1;
        f32 rate = 1.0f - ((f32)(u32)mFrames - 0.0f) / 50.0f;
        copyRotation(&baseRotation, &mBaseMatrix);
        copyRotation(&handRotation, &handMatrix2);
        makeQuat(&from, &baseRotation);
        makeQuat(&to, &handRotation);
        slerp(&newQuat, &from, &to, rate);
        makeMatrix(&newRotation, &newQuat);
        mPosition.x = mBaseMatrix.m[0][3];
        mPosition.y = mBaseMatrix.m[1][3];
        mPosition.z = mBaseMatrix.m[2][3];
        handPosition2.x = handMatrix2.m[0][3];
        handPosition2.y = handMatrix2.m[1][3];
        handPosition2.z = handMatrix2.m[2][3];
        chaseRate(&mPosition, handPosition2, rate, 0.001f, 3.40282347e38f);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        makeMatrix(&model2->mMatrix, &newRotation, &mPosition);
    }
    mModel->updateMatrix();
}

void ObjPictureZelda::executeRail()
{
    sead::Vector3f railPosition;
    sead::Vector3f railRotation;
    sead::Vector3f railScale;
    f32 x;
    f32 y;
    f32 z;
    if (!mIsRailStarted) {
        if (isFlagOn(0) || isFlagOn(1)) mIsRailStarted = true;
    } else {
        mRailMover->update();
    }
    mRailMover->calcTransform(&railScale, &railRotation, &railPosition);
    mPosition = railPosition;
    s32 angleX = degToAngle(railRotation.x);
    s32 angleY = degToAngle(railRotation.y);
    s32 angleZ = degToAngle(railRotation.z);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, angleX, angleY, angleZ);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    CollisionShapeOrientedBox* shape = mShape;
    if (shape) {
        makeRotationXYZ(&shape->mRotation, angleX, angleY, angleZ);
        y = mPosition.y;
        z = mPosition.z;
        shape->mPosition.x = mPosition.x;
        shape->mPosition.y = y + 0.5f;
        shape->mPosition.z = z;
        shape->update();
    }
}

ObjPictureZelda::ObjPictureZelda(ActorParam* param)
    : Actor(param), mModel(createModel(1, 0, 0, true, 0, 0)), mColorFade(3), mCameraRequest(0)
{
    s32 ba4;
    f32 x;
    f32 y;
    f32 z;
    mStateMachine.mOwner = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mRailMover = NULL;
    mShape = NULL;
    mCollisionBody = NULL;
    mTiltAngle = (s32)(s32)0xC0000000;
    mTargetId = 0;
    mLeanAngle = 0;
    mTiltSpeed = 0;
    mMoveStartPosition.x = 0.0f;
    mMoveStartPosition.y = 0.0f;
    mMoveStartPosition.z = 0.0f;
    mGroundDistance = 0.0f;
    mFallOffset = 0.0f;
    mFrames = 0;
    mIsHeld = false;
    mIsAttached = false;
    mIsRailStarted = false;
    unk4A3 = 0;
    unk4A4 = 0;
    mCameraStep = 0;
    if (mModel) {
        ModelResource* modelResources = mProfile->mModelResources[0];
        mAnimator = createAnimator(0xA, true);
        Animator* p = new Animator(1, sEmptyString, 1);
        Animator* animator7 = mAnimator;
        s32 v4 = 0;
        if ((u32)(s32)animator7 != (u32)v4) {
            animator7 = p;
            v4 = 0;
        }
        mMaterialAnimator = p;
        if ((u32)(s32)animator7 != (u32)v4 && modelResources) {
            for (s32 i = 0; i < 0xA; i++) {
                mAnimator->loadResource_00169688(i, sObjPictureZeldaAnimNames[i], modelResources);
            }
            mAnimator->createBuffers(-1, -1, NULL);
            mMaterialAnimator->loadResource(0, sObjPictureZeldaMaterialAnimNames[0], modelResources);
            mMaterialAnimator->createBuffers(-1, -1, NULL);
            AnimRequest animRequest(0, 0, false);
            mAnimator->play(&animRequest);
            AnimRequest animRequest2(0, 0, false);
            mMaterialAnimator->play(&animRequest2);
            if (sEventMgr->isFlagOn(0x2CE)) {
                AnimTrack* tracks = mMaterialAnimator->mTracks;
                f32 endFrame = tracks->mEndFrame;
                if (tracks->mFrame != endFrame) {
                    tracks->mFrame = endFrame;
                    tracks->mIsFrameSet = true;
                }
            }
            mMaterialAnimator->mTracks->mSpeed = 0.0f;
            mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
            mEventPlayer.mStateNum = 0xC;
            mStateMachine.initialize(this, 12);
            mStateMachine.registerState(cState_Display, "cState_Display", &ObjPictureZelda::enterDisplay, &ObjPictureZelda::executeDisplay, NULL);
            mStateMachine.registerState(cState_Float, "cState_Float", &ObjPictureZelda::enterFloat, &ObjPictureZelda::executeFloat, NULL);
            mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjPictureZelda::enterFall, &ObjPictureZelda::executeFall, NULL);
            mStateMachine.registerState(cState_Carry, "cState_Carry", &ObjPictureZelda::enterCarry, &ObjPictureZelda::executeCarry, NULL);
            mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjPictureZelda::enterHide, &ObjPictureZelda::executeHide, NULL);
            mStateMachine.registerState(cState_Move, "cState_Move", &ObjPictureZelda::enterMove, &ObjPictureZelda::executeMove, NULL);
            mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjPictureZelda::enterAppear, &ObjPictureZelda::executeAppear, NULL);
            mStateMachine.registerState(cState_Rail, "cState_Rail", &ObjPictureZelda::enterRail, &ObjPictureZelda::executeRail, NULL);
            mStateMachine.registerState(cState_EventCamera, "cState_EventCamera", &ObjPictureZelda::enterEventCamera, &ObjPictureZelda::executeEventCamera, NULL);
            mStateMachine.registerState(cState_Flash, "cState_Flash", &ObjPictureZelda::enterFlash, &ObjPictureZelda::executeFlash, NULL);
            mStateMachine.registerState(cState_SenseTalk, "cState_SenseTalk", &ObjPictureZelda::enterSenseTalk, &ObjPictureZelda::executeSenseTalk, NULL);
            mStateMachine.registerState(cState_Revert, "cState_Revert", &ObjPictureZelda::enterRevert, &ObjPictureZelda::executeRevert, NULL);
            if ((u16)param->mArgs[1] == 0) {
                mStateMachine.change(cState_Hide);
            } else {
                if (sMapMgr->getRailPoint(param->mRails[0], param->mRails[1])) {
                    mRailMover = new RailMover(param);
                    if (param->mFlagNums[0] == 0 && param->mFlagNums[1] == 0) mIsRailStarted = true;
                }
                if ((u16)param->mArgs[2] != 0) {
                    mShape = (CollisionShapeOrientedBox*)createShape(0);
                    CollisionBody* p3 = new CollisionBody();
                    CollisionShapeOrientedBox* shape = mShape;
                    mCollisionBody = p3;
                    CollisionShapeOrientedBox* collisionShapeOrientedBox = shape;
                    s32 v23 = 0;
                    if ((u32)(s32)collisionShapeOrientedBox != (u32)v23) {
                        collisionShapeOrientedBox = (CollisionShapeOrientedBox*)p3;
                        v23 = 0;
                    }
                    if ((u32)(s32)collisionShapeOrientedBox == (u32)v23) {
                        mIsDead = true;
                        return;
                    }
                    f32 x53 = mPosition.x;
                    y = mPosition.y;
                    z = mPosition.z;
                    field<s32>(p3, 0x18) = (s32)shape;
                    ba4 = mId;
                    mCollisionBody->setOwner(&ba4);
                    mCollisionBody->mRoom = (u16)mRoom;
                    sead::Vector3f* vector3f = &mShape->mPosition;
                    vector3f->x = x53;
                    vector3f->y = y + 0.5f;
                    vector3f->z = z;
                    mShape->update();
                    sCollisionMgr->addBody(mCollisionBody, 2);
                }
                if (!mRailMover) {
                    mStateMachine.change(cState_Display);
                } else {
                    mStateMachine.change(cState_Rail);
                }
            }
            mFlags |= 2;
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            makeMatrixY(&model->mMatrix, mAngle, &mPosition);
            ActorModel* model2 = mModel;
            model2->mFlags |= 0x40000000;
            copyMatrix(&mBaseMatrix, &model2->mMatrix);
            mAnimator->update();
            mAnimator->apply(mModel, 0);
            mMaterialAnimator->apply(mModel, 0);
            mModel->updateMatrix();
            return;
        }
    }
    mIsDead = true;
}

ObjPictureZelda::~ObjPictureZelda()
{

}
