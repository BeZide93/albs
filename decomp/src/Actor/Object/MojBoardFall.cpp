#include "Actor/Object/MojBoardFall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern u8 data_0069C9B8[];

bool MojBoardFall::onContact()
{
    mStateMachine.change(cState_FallDown);
    return false;
}

void MojBoardFall::executeFallDown()
{
    chase(&mAngularVelocity, sMojBoardFallMaxSpeed, sMojBoardFallAcceleration);
    s32 angleX = mAngularVelocity + mAngleX;
    mAngleX = angleX;
    if ((u32)angleX > 0x40000000) {
        mAngularVelocity = 0;
        mAngleX = 0x40000000;
        playSE(sead::SafeString("SE_BoardFall_DOWN_END"), NULL);
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateAttackShape();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L43;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L43;
        }
        mCameraEvent->requestEnd(sCameraParams[11].mEndFrames);
        mStateMachine.change(cState_FallDownStay);
    }
L43:;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

void MojBoardFall::enterWait()
{

}

void MojBoardFall::registerCollisionBody()
{
    sead::Vector3f position;
    sead::Vector3f vector;
    sead::Vector3f offset;
    s32 b10;
    position = mPosition;
    f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
    position.y = shapeHalfSize3 + position.y;
    updateDirections();
    offset.setMul(mForward, -1.6f);
    vector = offset;
    position.setAdd(position, vector);
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mPosition = position;
    mBodyShape->update();
    mCollisionBody->mShape = mBodyShape;
    b10 = mId;
    mCollisionBody->setOwner(&b10);
    mCollisionBody->mShape->mAttribute = 0x1C4;
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 1);
}

void MojBoardFall::executeFallDownStay()
{

}

void MojBoardFall::enterFallDown()
{
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** entry = sActorMgr2->findNextActor(cActorId_ObjBombS, sActorMgr2->mTable.mActors);
    while (sActorMgr->mTable.mEnd != entry) {
        mCameraEvent->addActiveActor((*entry)->mId);
        entry = sActorMgr->findNextActor(cActorId_ObjBombS, &entry[1]);
    }
    mIsCameraRequested = true;
    mAnimator->mTracks->mSpeed = 1.0f;
    CollisionShape* bodyShape = mBodyShape;
    f32 centerY = mPosition.y + 3.5f;
    f32 z = mPosition.z;
    bodyShape->mPosition.x = mPosition.x;
    bodyShape->mPosition.y = centerY;
    bodyShape->mPosition.z = z;
    mBodyShape->update();
    mAttackCollider->mIsEnabled = true;
    playSE(sead::SafeString("SE_BoardFall_DOWN"), NULL);
}

void MojBoardFall::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f vector;
    sead::Vector3f target;
    sead::Vector3f offset;
    bool isCameraRequested = mIsCameraRequested;
    if (isCameraRequested) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 angleX = flt(sCameraParams[11].mAngleX);
        f32 angleY = flt(sCameraParams[11].mAngleY);
        f32 distance = sCameraParams[11].mDistance;
        f32 levelDistance = sCameraParams[11].mStereoParam.mLevelDistance;
        f32 factor = sCameraParams[11].mStereoParam.mFactor;
        f32 x = data_00708C9C;
        f32 x2 = sCameraParams[11].mAtOffset.x;
        cameraParam.mFovy = sCameraParams[11].mFovy;
        (f32&)cameraParam.mAngleX = angleX;
        (f32&)cameraParam.mAngleY = angleY;
        cameraParam.mDistance = distance;
        cameraParam.mStereoParam.mLevelDistance = levelDistance;
        cameraParam.mStereoParam.mFactor = factor;
        field<f32>(&cameraParam, 0x18) = x;
        cameraParam.mAtOffset.x = x2;
        s32 v = data_00708CAC;
        copy<2>(&cameraParam.mAtOffset.y, (void*)data_00708CA4);
        field<s32>(&cameraParam, 0x28) = v;
        cameraParam.mAngleY = camera->mAngleY;
        target = mPosition;
        offset.setMul(mForward, 3.5f);
        vector = offset;
        f32 x6 = func_00115C54(&target, &target, &vector);
        CameraEvent* cameraEvent = mCameraEvent;
        isCameraRequested = false;
        if (cameraEvent->requestWithCamera(&target, &cameraParam, false)) mIsCameraRequested = isCameraRequested;
    }
}

void MojBoardFall::updateAttackShape()
{
    sead::Vector3f position;
    sead::Vector3f center;
    sead::Matrix34f matrix;
    sead::Matrix33f turn;
    f32 x;
    makeRotationXYZ(&turn, mAngularVelocity, 0, 0);
    CollisionShape* attackShape = mAttackShape;
    multiplyMatrix((sead::Matrix33f*)((u8*)attackShape + 0x64), (sead::Matrix33f*)((u8*)attackShape + 0x64), &turn);
    makeMatrix(&matrix, (sead::Matrix33f*)((u8*)mAttackShape + 0x64), (sead::Vector3f*)&sead::Vector3f::zero);
    center.x = 0.0f;
    center.y = 3.5f;
    center.z = 0.0f;
    transformPoint(&position, &matrix, &center);
    position.setAdd(position, mPosition);
    CollisionShape* attackShape2 = mAttackShape;
    attackShape2->mPosition = position;
    mAttackShape->update();
}

bool MojBoardFall::isInRange()
{
    return Actor::isInRange();
}

void MojBoardFall::enterFallDownStay()
{
    sead::Vector3f position;
    sead::Vector3f center;
    sead::Matrix34f matrix;
    sead::Matrix33f turn;
    f32 x;
    makeRotationXYZ(&turn, 0x40000000, 0, 0);
    CollisionShape* bodyShape = mBodyShape;
    multiplyMatrix((sead::Matrix33f*)((u8*)bodyShape + 0x64), (sead::Matrix33f*)((u8*)bodyShape + 0x64), &turn);
    makeMatrix(&matrix, (sead::Matrix33f*)((u8*)mBodyShape + 0x64), (sead::Vector3f*)&sead::Vector3f::zero);
    center.x = 0.0f;
    center.y = 3.5f;
    center.z = 0.0f;
    transformPoint(&position, &matrix, &center);
    position.setAdd(position, mPosition);
    f32 x21 = position.y - 0.2f;
    CollisionShape* bodyShape2 = mBodyShape;
    bodyShape2->mPosition.x = position.x;
    bodyShape2->mPosition.y = x21;
    bodyShape2->mPosition.z = position.z;
    mBodyShape->update();
    mAttackCollider->mIsEnabled = false;
    mCollisionBody->mIsEnabled = true;
    setFlag(0, true);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

void MojBoardFall::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void MojBoardFall::executeWait()
{
    CollisionBody* collisionBody = mCollisionBody;
    if (bits(sPlayerMgr->mWallInfo->mScale) == 0x3F800000) {
        collisionBody->mIsEnabled = true;
    } else {
        collisionBody->mIsEnabled = false;
    }
    checkHitInRoom(mContactShape, (ContactDelegate*)&mOwnContactDelegate, 0x100, NULL, NULL);
}

MojBoardFall::MojBoardFall(ActorParam* param)
    : Actor(param)
{
    AnimRequest animRequest;
    sead::Vector3f vector3;
    s32 b94;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    void* p = operator new(0x108);
    void* p2 = p;
    if (p2) {
        new (p2) CameraEvent("\227\247\202\304\224\302\203\103\203\170\203\223\203\147" /* 立て板イベント */, mId, 2, true);
        p = p2;
    }
    mCameraEvent = (CameraEvent*)p;
    mBodyShape = createShape(0);
    mContactShape = createShape(1);
    mCollisionBody = new CollisionBody();
    mAttackShape = NULL;
    mAttackCollider = NULL;
    mAngularVelocity = 0;
    mAngleX = param->mAngleX;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_0069C9B8);
    mOwnContactDelegate.mOwner = this;
    mIsCameraRequested = false;
    registerCollisionBody();
    vector3 = mPosition;
    f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
    vector3.y = shapeHalfSize3 + vector3.y;
    vector.setMul(mForward, -1.8f);
    vector2 = vector;
    vector3.setAdd(vector3, vector2);
    CollisionShape* contactShape = mContactShape;
    contactShape->mPosition = vector3;
    mContactShape->update();
    mModel = createModel(0, 0, 0, true, 0, 0);
    Animator* p4 = new Animator(1, sMojBoardFallAnimNames[0], 1);
    mAnimator = p4;
    (p4)->loadResource_00169688(0, sMojBoardFallAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mTrackNum = 1;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    registerEventReceiver();
    CollisionShape* collisionShape = createShape(0);
    f32 z = mPosition.z;
    f32 x72 = mPosition.y + 3.5f;
    collisionShape->mPosition.x = mPosition.x;
    collisionShape->mPosition.y = x72;
    collisionShape->mPosition.z = z;
    collisionShape->update();
    mAttackShape = collisionShape;
    Collider* p5 = new Collider();
    mAttackCollider = p5;
    b94 = mId;
    initCollider(p5, mAttackShape, mHitAttr, &b94, mRoom, NULL, 0xFFFF);
    mAttackShape->mAttribute = 0x1A0;
    mAttackCollider->mIsEnabled = false;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojBoardFall::enterWait, &MojBoardFall::executeWait, NULL);
    mStateMachine.registerState(cState_FallDown, "cState_FallDown", &MojBoardFall::enterFallDown, &MojBoardFall::executeFallDown, NULL);
    mStateMachine.registerState(cState_FallDownStay, "cState_FallDownStay", &MojBoardFall::enterFallDownStay, &MojBoardFall::executeFallDownStay, NULL);
    if ((mFlagNums[0] != 0 && isFlagOn(0)) || (u16)mArgs[0] == 1) {
        mStateMachine.change(cState_FallDownStay);
        AnimTrack* tracks2 = mAnimator->mTracks;
        f32 endFrame = tracks2->mEndFrame;
        if (tracks2->mFrame != endFrame) {
            tracks2->mFrame = endFrame;
            tracks2->mIsFrameSet = true;
        }
        mAnimator->mTracks->mSpeed = 1.0f;
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        makeMatrixY(&model2->mMatrix, mAngle, &mPosition);
        mModel->updateMatrix();
    } else {
        mStateMachine.change(cState_Wait);
    }
}

MojBoardFall::~MojBoardFall()
{

}
