#include "Actor/Object/MojLoruleBarrier.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojLoruleBarrierPhase.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraParam.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

extern f32 data_0069D498;
extern f32 data_0069D4A4;
extern f32 data_0069D4A8;
extern f32 data_0069D4AC;
extern f32 data_0069D4B0;
extern s32 data_0069D4C0;

void MojLoruleBarrier::createAnimators()
{
    AnimRequest request;
    ActorProfile* profile = mProfile;
    void* waitAnimator = operator new(0xA8);
    void* p2 = waitAnimator;
    if (p2) {
        new (p2) Animator(1, sEmptyString.cstr(), 1);
        waitAnimator = p2;
    }
    mWaitAnimator = (Animator*)waitAnimator;
    void* breakAnimator = operator new(0xA8);
    void* p4 = breakAnimator;
    if (p4) {
        new (p4) Animator(1, sEmptyString.cstr(), 1);
        breakAnimator = p4;
    }
    mBreakAnimator = (Animator*)breakAnimator;
    mWaitAnimator->loadResource(0, sMojLoruleBarrierMaterialAnimNames[0], profile->mModelResources[0]);
    mBreakAnimator->loadResource(0, sMojLoruleBarrierMaterialAnimNames[1], profile->mModelResources[0]);
    mWaitAnimator->createBuffers(-1, -1, NULL);
    mBreakAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mWaitAnimator->play(&request);
}

void MojLoruleBarrier::updateAnim()
{
    f32 x;
    f32 y;
    mWaitAnimator->update();
    mBreakAnimator->update();
    mWaitAnimator->apply(mModel, 1);
    mBreakAnimator->apply(mModel, 1);
    if (mBreakAnimator->mTrackNum > 0) {
        mTextureOffsets[0].y += 0.007f;
        mTextureOffsets[1].y += 0.003f;
        mModel->mMaterialStates->mStates->mTexCoordTranslation0 = mTextureOffsets[0];
        y = mTextureOffsets[1].y;
        H3dMaterialState* states = mModel->mMaterialStates->mStates;
        states->mTexCoordTranslation1.x = mTextureOffsets[1].x;
        states->mTexCoordTranslation1.y = y;
    }
}

void MojLoruleBarrier::executeOnBreak()
{
    if (mPhase == cMojLoruleBarrierPhase_Breaks) {
        AnimTrack* tracks = mBreakAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            Event* current = sEventMgr->mCurrent;
            if (current && current == &mEvent && !mEvent.mIsEndRequested) {
                s32 frames = mFrames;
                if (frames != 0x5A) {
                    mFrames = frames + 1;
                } else {
                    mStateMachine.change(cState_WaitOpen);
                }
            }
        }
    }
}

void MojLoruleBarrier::executeOnStart()
{
    if (mPhase == cMojLoruleBarrierPhase_CameraMoves) {
        if (mFrames == 0x5A) {
            mPhase = cMojLoruleBarrierPhase_Breaks;
            mStateMachine.change(cState_OnBreak);
        }
        mFrames++;
    }
}

void MojLoruleBarrier::startBreakAnim()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mBreakAnimator->play(&request);
    s32 v3 = 0;
    do {
        s32 v4 = v3 * 3;
        s32 v5 = (s32)((u8*)this + v3 * 8);
        v3 = (u16)(v3 + 1);
        s32 v6 = (s32)((u8*)mModel->mMaterialStates->mStates + v4 * 8 + 0x54);
        s32 v7 = field<s32>(v6, 0xA8);
        field<s32>(v5, 0x438) = field<s32>(v6, 0xA4);
        field<s32>(v5, 0x43C) = v7;
    } while ((u32)v3 < 2);
}

void MojLoruleBarrier::enterWait()
{

}

void MojLoruleBarrier::executeWaitOpen()
{
    s32 frames = mFrames + 1;
    mFrames = frames;
    if ((u32)frames > 0xC8) {
        Event* current = sEventMgr->mCurrent;
        if (current && current == &mEvent && !mEvent.mIsEndRequested) mEvent.requestEnd(0x3C);
        Event* current2 = sEventMgr->mCurrent;
        if (!current2 || current2 != &mEvent) mIsDead = true;
    }
}

void MojLoruleBarrier::enterOnBreak()
{
    startBreakAnim();
    mFrames = 0;
}

void MojLoruleBarrier::enterOnStart()
{

}

void MojLoruleBarrier::enterWaitOpen()
{
    sMapMgr->setFlag(0x32, 3, true);
    mFrames = 0;
}

void MojLoruleBarrier::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f target;
    sead::Vector3f vector;
    if (mPhase == cMojLoruleBarrierPhase_CameraWanted) {
        mPhase = cMojLoruleBarrierPhase_CameraMoves;
        f32 x = data_0069D4A4;
        f32 x2 = data_0069D4A8;
        f32 x3 = data_0069D4AC;
        f32 x4 = data_0069D4B0;
        cameraParam.mFovy = data_0069D498;
        cameraParam.mDistance = x;
        cameraParam.mStereoParam.mLevelDistance = x2;
        cameraParam.mStereoParam.mFactor = x3;
        field<f32>(&cameraParam, 0x18) = x4;
        field<s32>(&cameraParam, 0x28) = data_0069D4C0;
        cameraParam.mAngleX = sMojLoruleBarrierCameraAngleX;
        cameraParam.mAngleY = sMojLoruleBarrierCameraAngleY;
        cameraParam.mAtOffset = *&sMojLoruleBarrierCameraOffset;
        vector.setAdd(mPosition, sMojLoruleBarrierCameraOffset);
        target = vector;
        mEvent.CameraEvent::requestWithCamera(&target, &cameraParam, false);
    }
}

bool MojLoruleBarrier::isInRange()
{
    return true;
}

void MojLoruleBarrier::calc()
{
    sead::Vector3f modelPosition;
    sead::Vector3f vector;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateAnim();
    vector.setAdd(mPosition, sMojLoruleBarrierModelOffset);
    modelPosition = vector;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &modelPosition);
    mModel->updateMatrix();
}

void MojLoruleBarrier::executeWait()
{
    playSE2(sead::SafeString("SE_Barrier_EXIST"), NULL);
    if (isFlagOn(0)) {
        mPhase = cMojLoruleBarrierPhase_CameraWanted;
        mStateMachine.change(cState_OnStart);
    }
}

MojLoruleBarrier::MojLoruleBarrier(ActorParam* param)
    : Actor(param), mEvent("\214\213\212\105\224\152\211\363\203\103\203\170\203\223\203\147" /* 結界破壊イベント */, mId, 0, true)
{
    s32 b50;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    mStateMachine.mOwner = NULL;
    mBodyShape = NULL;
    mCollisionBody = NULL;
    mModel = NULL;
    mWaitAnimator = NULL;
    mBreakAnimator = NULL;
    field<f32>(this, 0x454) = 1.0f;
    mPhase = (MojLoruleBarrierPhase)0;
    mFrames = 0;
    CollisionShape* collisionShape = createShape(0);
    collisionShape->mPosition = mPosition;
    collisionShape->update();
    CollisionShape* collisionShape2 = createShape(0);
    mBodyShape = collisionShape2;
    collisionShape2->mPosition = mPosition;
    s32 v6 = (s32)((u8*)mBodyShape + 0x58);
    vector.setMul(*(sead::Vector3f*)((u8*)collisionShape + 0x58), 0.9f);
    copy<3>((void*)v6, &vector);
    mBodyShape->update();
    CollisionShape* bodyShape = mBodyShape;
    field<u16>(&vector2, 0x8) = 0xA4;
    bodyShape->mAttribute = 0xA4;
    CollisionBody* p2 = new CollisionBody();
    mCollisionBody = p2;
    field<s32>(p2, 0x18) = (s32)mBodyShape;
    b50 = mId;
    mCollisionBody->setOwner(&b50);
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojLoruleBarrier::enterWait, &MojLoruleBarrier::executeWait, NULL);
    mStateMachine.registerState(cState_OnStart, "cState_OnStart", &MojLoruleBarrier::enterOnStart, &MojLoruleBarrier::executeOnStart, NULL);
    mStateMachine.registerState(cState_OnBreak, "cState_OnBreak", &MojLoruleBarrier::enterOnBreak, &MojLoruleBarrier::executeOnBreak, NULL);
    mStateMachine.registerState(cState_WaitOpen, "cState_WaitOpen", &MojLoruleBarrier::enterWaitOpen, &MojLoruleBarrier::executeWaitOpen, NULL);
    mStateMachine.change(cState_Wait);
    b50 = 0;
    vector2.x = 0.0f;
    vector2.y = 0.0f;
    mModel = createModel(1, 0, 0, b50, bits(vector2.x), bits(vector2.y));
    vector.setAdd(mPosition, sMojLoruleBarrierModelOffset);
    vector2 = vector;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &vector2);
    mModel->updateMatrix();
    createAnimators();
    mFlags |= 2;
    registerEventReceiver();
}

MojLoruleBarrier::~MojLoruleBarrier()
{
}
