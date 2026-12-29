#include "Actor/Object/ObjPicture.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/PictureKind.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

bool ObjPicture::updateTalkAction(s32 action)
{
    ObjPicture* self = this;
    if (action != 0) self = (ObjPicture*)1;
    if (action == 0) {
        if ((u8)self->mStateMachine.mState != cState_SceneChange) self->mStateMachine.change(cState_SceneChange);
        self = NULL;
    }
    return (s32)self;
}

void ObjPicture::enterFall()
{
    mBody->mIsEnabled = false;
}

void ObjPicture::enterRail()
{

}

void ObjPicture::enterWait()
{

}

void ObjPicture::executeSceneChange()
{
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera && camera->mBlendFrames >= 0) return;
    }
    if (mBrightness != 0xFF && brighten()) mIsSceneChangeRequested = true;
}

void ObjPicture::onEventCalc(Event* event)
{
    s32 stageLocation[3];
    if (!mIsSceneChangeRequested) {
        if (mIsTalkRequested) {
            startTalk(&sObjPictureMessageLabels[mKind]);
            mIsTalkRequested = false;
        }
    } else {
        ((StageLocation*)stageLocation)->mCourse = cCourse_CaveDark;
        ((StageLocation*)stageLocation)->mEntrance = 0;
        ((StageLocation*)stageLocation)->mStage = 9;
        ((StageLocation*)stageLocation)->mHasEntrance = true;
        if (sPlayerMgr->startWarpSagesOut(((StageLocation*)stageLocation))) mIsSceneChangeRequested = false;
    }
}

void ObjPicture::enterSceneChange()
{

}

bool ObjPicture::brighten()
{
    s32 color[1];
    s32 nextBrightness;
    u8 brightness = mBrightness;
    if (brightness == 0xFF) return true;
    field<s32>(((sead::Color4u8*)color), 0x0) = brightness;
    s32 isDone = 0;
    s32 step = (u8)toUInt((f32)(0xFF - brightness) * 0.05f);
    if (step == 0) step = isDone;
    if ((u32)step < 1) {
        step = 1;
    } else if ((u32)step > 0xFF) {
        step = 0xFF;
    }
    if (brightness == 0xFF) isDone = 1;
    if (brightness >= 0xFF) {
        if (brightness <= 0xFF) goto L31;
        nextBrightness = (u8)(brightness - step);
        if ((u32)nextBrightness <= 0xFF || (u32)nextBrightness > brightness) goto L2D;
    } else {
        nextBrightness = (u8)(step + brightness);
        if ((u32)nextBrightness >= 0xFF || (u32)nextBrightness < brightness) goto L2D;
    }
    mBrightness = nextBrightness;
    goto L31;
L2D:;
    isDone = 1;
    mBrightness = 0xFF;
L31:;
    u8 brightness2 = mBrightness;
    ((sead::Color4u8*)color)->r = brightness2;
    ((sead::Color4u8*)color)->g = brightness2;
    ((sead::Color4u8*)color)->b = brightness2;
    ((sead::Color4u8*)color)->a = 0xFF;
    ActorModel* model = mModel;
    if (model) {
        for (s32 i = 0; model->mMaterialStates->mNum > i; i++) {
            model->setMaterialColor(i, 1, ((sead::Color4u8*)color));
        }
    }
    return isDone;
}

void ObjPicture::calc()
{
    sead::Vector3f lookAt;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x6 = mPosition.x;
    f32 z = mPosition.z;
    f32 distanceX = playerPosition->x - x6;
    f32 distanceZ = playerPosition->z - z;
    if (distanceX * distanceX + distanceZ * distanceZ < 16.0f) {
        f32 y = mPosition.y;
        lookAt.z = z;
        lookAt.x = x6;
        lookAt.y = y + 0.5f;
        sPlayerMgr->requestLookAt(&lookAt, 1, 0.07f);
    }
}

void ObjPicture::executeFall()
{
    if (mIsMoving) {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        return;
    }
    if (isFlagOn(0)) {
        mIsMoving = true;
        mAnimator->mTracks->mSpeed = 1.0f;
        mBody->mIsEnabled = true;
    }
}

void ObjPicture::executeRail()
{
    sead::Vector3f center;
    sead::Vector3f railPosition;
    sead::Vector3f angles;
    sead::Vector3f scale;
    f32 y;
    f32 z;
    f32 x;
    if (!mIsMoving) {
        bool v = isFlagOn(0);
        if (v) mIsMoving = true;
    } else {
        mRailMover->update();
    }
    mRailMover->calcTransform(&scale, &angles, &railPosition);
    mPosition = railPosition;
    s32 angleX = degToAngle(angles.x);
    s32 angleY = degToAngle(angles.y);
    ActorModel* model = mModel;
    s32 angleZ = degToAngle(angles.z);
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, angleX, angleY, angleZ);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    makeRotationXYZ((sead::Matrix33f*)((u8*)shape + 0x64), 0, angleY, 0);
    y = mPosition.y;
    z = mPosition.z;
    center.x = mPosition.x;
    center.y = y;
    center.z = z;
    center.y = y + 0.5f;
    moveByAngle(&center, mAngle, -0.5f);
    shape->mPosition = center;
    shape->update();
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    f32 center2 = mPosition.x;
    center.y = y2;
    f32 x30 = mKind == cPictureKind_Inpa ? y2 + -2.0f : y2 + 0.5f;
    CollisionShape* interactShape = mInteractShape;
    interactShape->mPosition.x = center2;
    interactShape->mPosition.y = x30;
    interactShape->mPosition.z = z2;
    interactShape->update();
}

void ObjPicture::executeWait()
{

}

ObjPicture::ObjPicture(ActorParam* param)
    : TalkActor(param, 16)
{
    AnimRequest request;
    sead::Vector3f position;
    s32 ownerId;
    s32 kind;
    mModel = NULL;
    mStateMachine.mOwner = NULL;
    mAnimator = NULL;
    mShape = createShape(1);
    mBody = new CollisionBody();
    mRailMover = NULL;
    mAngleX = param->mAngleX;
    mBrightness = 0x7F;
    mKind = cPictureKind_Maple;
    mIsSceneChangeRequested = false;
    mIsMoving = false;
    s32 actorId = getActorId();
    if (actorId == cActorId_ObjPictureMaple) {
        mKind = cPictureKind_Maple;
    } else if (actorId == cActorId_ObjPictureBlacksmithBoy) {
        mKind = cPictureKind_BlacksmithBoy;
    } else if (actorId == cActorId_ObjPictureSahasPupilWarp) {
        mKind = cPictureKind_SahasPupilWarp;
    } else if (actorId == cActorId_ObjPicturePriestGirl) {
        mKind = cPictureKind_PriestGirl;
    } else if (actorId == cActorId_ObjPictureInpa) {
        mKind = cPictureKind_Inpa;
    } else {
        if (actorId == cActorId_ObjPictureMountaineer) {
            kind = 5;
        } else {
            if (actorId != cActorId_ObjPictureZoraQueen) goto L52;
            kind = 6;
        }
        mKind = (PictureKind)kind;
    }
L52:;
    createInteractShape(0);
    mModelResource = mProfile->mModelResources[0];
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    s32 i = 0;
    actorModel->mFlags |= 0x90000;
    for (;;) {
        ActorModel* model = mModel;
        if (model->mMaterialStates->mNum <= i) break;
        model->setMaterialFlag400(1, i);
        i++;
    }
    if (mKind == cPictureKind_BlacksmithBoy) {
        mAnimator = createAnimator(1, true);
        mAnimator->loadResource_00169688(0, "fall", mModelResource);
        mAnimator->createBuffers(-1, -1, NULL);
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        mAnimator->mTracks->mSpeed = 0.0f;
        mAnimator->apply(mModel, 0);
    } else if (sMapMgr->getRailPoint(param->mRails[0], param->mRails[1])) {
        mRailMover = new RailMover(param);
        if (param->mFlagNums[0] == 0 && param->mFlagNums[1] == 0) mIsMoving = true;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjPicture::enterWait, &ObjPicture::executeWait, NULL);
    mStateMachine.registerState(cState_Rail, "cState_Rail", &ObjPicture::enterRail, &ObjPicture::executeRail, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjPicture::enterFall, &ObjPicture::executeFall, NULL);
    mStateMachine.registerState(cState_SceneChange, "cState_SceneChange", &ObjPicture::enterSceneChange, &ObjPicture::executeSceneChange, NULL);
    if (mKind == cPictureKind_BlacksmithBoy) {
        mStateMachine.change(cState_Fall);
    } else if (!mRailMover) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Rail);
    }
    position = mPosition;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrix(&model2->mMatrix, mAngleX, mAngle, &position);
    mModel->updateMatrix();
    makeRotationXYZ((sead::Matrix33f*)((u8*)mShape + 0x64), 0, mAngle, 0);
    mBody->mShape = mShape;
    ownerId = mId;
    mBody->setOwner(&ownerId);
    mBody->mRoom = (u16)mRoom;
    position.y += 0.5f;
    moveByAngle(&position, mAngle, -0.5f);
    CollisionShape* shape = mShape;
    shape->mPosition = position;
    mShape->update();
    registerInteractCollider();
    if (mRailMover || mKind == cPictureKind_BlacksmithBoy) {
        mViewDistanceSq = -1.0f;
        mFlags |= 4;
        sCollisionMgr->addBody(mBody, 2);
    } else {
        sCollisionMgr->addStaticBody(mBody, 2);
    }
}

ObjPicture::~ObjPicture()
{

}

void ObjPicture::init()
{
    registerEventReceiver();
    TalkActor::init();
}

bool PlayerMgr::startWarpSagesOut(StageLocation* location)
{
    return mStateMgr->startWarpSagesOut(location);
}

s32 ObjPicture::getAction(ActionInfo* info)
{
    s32 isMoving = TalkActor::getAction(info);
    if (isMoving != 0) {
        if (mKind == cPictureKind_BlacksmithBoy) {
            isMoving = mIsMoving;
            if (isMoving == 0) return isMoving;
        }
        isMoving = 16;
    }
    return isMoving;
}
