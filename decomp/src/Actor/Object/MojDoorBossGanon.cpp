#include "Actor/Object/MojDoorBossGanon.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojBoardFall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays3.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void DoorBase::setSubAnimSpeed(f32 speed)
{
    Animator* subAnimator = mSubAnimator;
    if (subAnimator) subAnimator->mTracks->mSpeed = speed;
}

void MojDoorBossGanon::enterWait()
{

}

void MojDoorBossGanon::executeOpenDoor()
{
    u32 timer = mStateMachine.mTimer;
    if (!mIsAllUnlocked) {
        if ((s32)timer > 0x3C) {
            mCameraEvent->requestEnd(sCameraParams[11].mEndFrames);
            mStateMachine.change(cState_Wait);
        }
    } else if ((s32)timer > 0x3C) {
        setAnimSpeed(1.0f);
        setSubAnimSpeed(1.0f);
        if (isAnimEnd()) {
            setFlag(0, true);
            mCollisionBody->mIsEnabled = false;
            mOpenBody->mIsEnabled = true;
            mStateMachine.change(cState_Stay);
        }
    }
}

void MojDoorBossGanon::executeUnlockKey()
{
    MainCamera* camera = sCameraMgr->mCamera;
    if (camera && camera->mBlendFrames >= 0) return;
    u8 unlockedKey = mUnlockedKey;
    EventMgr* sEventMgr2 = sEventMgr;
    if (unlockedKey == 0) {
        mKeyAnimators[0]->mTracks->mSpeed = 1.0f;
        AnimTrack* tracks = mKeyAnimators[0]->mTracks;
        if (!tracks->mIsLoop && tracks->mFrame == tracks->mEndFrame) {
            sEventMgr2->setFlag(0x2C7, true);
            mStateMachine.change(cState_OpenDoor);
        }
    } else if (unlockedKey == 1) {
        mKeyAnimators[1]->mTracks->mSpeed = 1.0f;
        AnimTrack* tracks2 = mKeyAnimators[1]->mTracks;
        if (!tracks2->mIsLoop && tracks2->mFrame == tracks2->mEndFrame) {
            sEventMgr2->setFlag(0x2C9, true);
            mStateMachine.change(cState_OpenDoor);
        }
    } else if (unlockedKey == 2) {
        mKeyAnimators[2]->mTracks->mSpeed = 1.0f;
        AnimTrack* tracks3 = mKeyAnimators[2]->mTracks;
        if (!tracks3->mIsLoop && tracks3->mFrame == tracks3->mEndFrame) {
            sEventMgr2->setFlag(0x2CB, true);
            mStateMachine.change(cState_OpenDoor);
        }
    } else if (unlockedKey == 3) {
        mKeyAnimators[3]->mTracks->mSpeed = 1.0f;
        AnimTrack* tracks4 = mKeyAnimators[3]->mTracks;
        if (!tracks4->mIsLoop && tracks4->mFrame == tracks4->mEndFrame) {
            sEventMgr2->setFlag(0x2CD, true);
            mStateMachine.change(cState_OpenDoor);
        }
    }
}

void MojDoorBossGanon::enterOpenDoor()
{
    s32 v5;
    if (sEventMgr->isFlagOn(0x2C7) && sEventMgr->isFlagOn(0x2C9) && sEventMgr->isFlagOn(0x2CB) && sEventMgr->isFlagOn(0x2CD)) {
        v5 = 1;
    } else {
        v5 = 0;
    }
    mIsAllUnlocked = v5;
    if (v5 != 0) playSE(sead::SafeString("SE_DoorBossGanon_OPEN"), NULL);
}

void MojDoorBossGanon::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f position;
    bool isEventRequested = mIsEventRequested;
    if (isEventRequested) {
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
        position = mPosition;
        CameraEvent* cameraEvent = mCameraEvent;
        isEventRequested = false;
        if (cameraEvent->requestWithCamera(&position, &cameraParam, false)) mIsEventRequested = isEventRequested;
    }
}

void MojDoorBossGanon::enterUnlockKey()
{

}

void MojDoorBossGanon::createKeyAnimators()
{
    Animator* animator2_;
    Animator* animator3_;
    Animator* animator0;
    Animator* animator1;
    initSubAnimator(1);
    setSubAnimResource(0, sMojDoorBossGanonMaterialAnimNames[4]);
    startSubAnimator();
    setSubAnimSpeed(0.0f);
    animator0 = new Animator(1, sMojDoorBossGanonMaterialAnimNames[0], 1);
    mKeyAnimators[0] = animator0;
    (animator0)->loadResource(0, sMojDoorBossGanonMaterialAnimNames[0], mProfile->mModelResources[0]);
    mKeyAnimators[0]->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mKeyAnimators[0]->play(&request);
    AnimTrack* tracks = mKeyAnimators[0]->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mKeyAnimators[0]->mTracks->mSpeed = 0.0f;
    animator1 = new Animator(1, sMojDoorBossGanonMaterialAnimNames[1], 1);
    mKeyAnimators[1] = animator1;
    (animator1)->loadResource(0, sMojDoorBossGanonMaterialAnimNames[1], mProfile->mModelResources[0]);
    mKeyAnimators[1]->createBuffers(-1, -1, NULL);
    AnimRequest request2(0, 0xA, false);
    mKeyAnimators[1]->play(&request2);
    AnimTrack* tracks2 = mKeyAnimators[1]->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mKeyAnimators[1]->mTracks->mSpeed = 0.0f;
    animator2_ = new Animator(1, sMojDoorBossGanonMaterialAnimNames[2], 1);
    mKeyAnimators[2] = animator2_;
    (animator2_)->loadResource(0, sMojDoorBossGanonMaterialAnimNames[2], mProfile->mModelResources[0]);
    mKeyAnimators[2]->createBuffers(-1, -1, NULL);
    AnimRequest request3(0, 0xA, false);
    mKeyAnimators[2]->play(&request3);
    AnimTrack* tracks3 = mKeyAnimators[2]->mTracks;
    if (tracks3->mFrame != 0.0f) {
        tracks3->mFrame = 0.0f;
        tracks3->mIsFrameSet = true;
    }
    mKeyAnimators[2]->mTracks->mSpeed = 0.0f;
    animator3_ = new Animator(1, sMojDoorBossGanonMaterialAnimNames[3], 1);
    mKeyAnimators[3] = animator3_;
    (animator3_)->loadResource(0, sMojDoorBossGanonMaterialAnimNames[3], mProfile->mModelResources[0]);
    mKeyAnimators[3]->createBuffers(-1, -1, NULL);
    AnimRequest request4(0, 0xA, false);
    mKeyAnimators[3]->play(&request4);
    AnimTrack* tracks4 = mKeyAnimators[3]->mTracks;
    if (tracks4->mFrame != 0.0f) {
        tracks4->mFrame = 0.0f;
        tracks4->mIsFrameSet = true;
    }
    mKeyAnimators[3]->mTracks->mSpeed = 0.0f;
}

void MojDoorBossGanon::updateKeyAnims()
{
    updateSubAnim();
    mKeyAnimators[0]->update();
    mKeyAnimators[1]->update();
    mKeyAnimators[2]->update();
    mKeyAnimators[3]->update();
    mKeyAnimators[0]->apply(mModel, 0);
    mKeyAnimators[1]->apply(mModel, 0);
    mKeyAnimators[2]->apply(mModel, 0);
    mKeyAnimators[3]->apply(mModel, 0);
}

void MojDoorBossGanon::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (events) events->update(true, (f32)(u32)newTimer);
    updateAnim();
    updateKeyAnims();
    mModel->updateMatrix();
}

void MojDoorBossGanon::executeStay()
{
    if ((s32)mStateMachine.mTimer == 0xF) sSoundMgr->playRiddleSound(0);
    if ((s32)mStateMachine.mTimer == 0x7D) mCameraEvent->requestEnd(sCameraParams[11].mEndFrames);
    s32 currentRoom = sMapMgr->getCurrentRoom();
    if (mDoorRoom != currentRoom) {
        u32 time = mEraseTimer.mTime;
        if (time < mEraseTimer.mDuration) {
            mEraseTimer.mTime = (s32)time + 1;
        } else {
            mIsDead = true;
        }
    }
}

void MojDoorBossGanon::executeWait()
{
    if (sEventMgr->isFlagOn(0x2C6) && !sEventMgr->isFlagOn(0x2C7)) {
        mIsEventRequested = true;
        mUnlockedKey = 0;
        mStateMachine.change(cState_UnlockKey);
        return;
    }
    if (sEventMgr->isFlagOn(0x2C8) && !sEventMgr->isFlagOn(0x2C9)) {
        mIsEventRequested = true;
        mUnlockedKey = 1;
        mStateMachine.change(cState_UnlockKey);
        return;
    }
    if (sEventMgr->isFlagOn(0x2CA) && !sEventMgr->isFlagOn(0x2CB)) {
        mIsEventRequested = true;
        mUnlockedKey = 2;
        mStateMachine.change(cState_UnlockKey);
        return;
    }
    if (sEventMgr->isFlagOn(0x2CC) && !sEventMgr->isFlagOn(0x2CD)) {
        mIsEventRequested = true;
        mUnlockedKey = 3;
        mStateMachine.change(cState_UnlockKey);
    }
}

MojDoorBossGanon::MojDoorBossGanon(ActorParam* param)
    : DoorBase(param)
{
    sead::Matrix33f doorRotation2;
    sead::Matrix33f bodyRotation;
    s32 ownerId2;
    sead::Matrix33f doorRotation;
    s32 path[28];
    s32 ownerId;
    mStateMachine.mOwner = NULL;
    mKeyAnimators[0] = NULL;
    mKeyAnimators[1] = NULL;
    mKeyAnimators[2] = NULL;
    mKeyAnimators[3] = NULL;
    mCameraEvent = NULL;
    mOpenBody = NULL;
    mUnlockedKey = 4;
    mEraseTimer.mTime = 0;
    mEraseTimer.mDuration = 6;
    mEraseTimer.mRate = 1.0f;
    mDoorRoom = 0;
    mIsAllUnlocked = false;
    mIsEventRequested = false;
    if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        mModel = createModel(1, 0, 0, true, 0, 0);
        mDoorRoom = sMapMgr->getCurrentRoom();
        updateModelMatrix();
        CollisionBody* closedBody = new CollisionBody();
        mCollisionBody = closedBody;
        if (closedBody) {
            field<s32>(path, 0x8) = (s32)path + 16;
            field<s32>(path, 0xC) = 64;
            field<u8>(path, 0x4F) = 0;
            field<u8>(path, 0x10) = 0;
            field<s32>(path, 0x4) = (s32)data_006F5C98;
            ((sead::BufferedSafeString*)((s32)path + 4))->copy("Actor/DoorBossGanon.kcl");
            mCollisionBody->loadModel(*(sead::SafeString*)((s32)path + 4));
            bodyRotation.m[0][0] = 1.0f;
            bodyRotation.m[0][1] = 0.0f;
            bodyRotation.m[0][2] = 0.0f;
            bodyRotation.m[1][0] = 0.0f;
            bodyRotation.m[1][1] = 1.0f;
            bodyRotation.m[1][2] = 0.0f;
            bodyRotation.m[2][0] = 0.0f;
            bodyRotation.m[2][1] = 0.0f;
            bodyRotation.m[2][2] = 1.0f;
            makeRotationXYZ(&doorRotation, 0, mAngle, 0);
            multiplyMatrix(&bodyRotation, &bodyRotation, &doorRotation);
            mCollisionBody->mModel->setRotation(&bodyRotation);
            mCollisionBody->mModel->setPosition(&mPosition);
            mCollisionBody->mModel->setScale(&param->mScale);
            ownerId = mId;
            mCollisionBody->setOwner(&ownerId);
            mCollisionBody->mRoom = (u16)mRoom;
            mCollisionBody->update();
            sCollisionMgr->addStaticBody(mCollisionBody, 0);
        }
        CollisionBody* openBody = new CollisionBody();
        mOpenBody = openBody;
        if (openBody) {
            field<s32>(path, 0x4) = (s32)path + 0xC;
            field<s32>(path, 0x8) = 64;
            field<u8>(path, 0x4B) = 0;
            field<u8>(path, 0xC) = 0;
            field<s32>(path, 0x0) = (s32)data_006F5C98;
            ((sead::BufferedSafeString*)path)->copy("Actor/DoorBossGanon_open.kcl");
            mOpenBody->loadModel(*(sead::SafeString*)path);
            field<f32>(path, 0x4C) = 1.0f;
            field<f32>(path, 0x50) = 0.0f;
            field<f32>(path, 0x54) = 0.0f;
            field<f32>(path, 0x58) = 0.0f;
            field<f32>(path, 0x5C) = 1.0f;
            field<f32>(path, 0x60) = 0.0f;
            field<f32>(path, 0x64) = 0.0f;
            field<f32>(path, 0x68) = 0.0f;
            field<f32>(path, 0x6C) = 1.0f;
            makeRotationXYZ(&doorRotation2, 0, mAngle, 0);
            multiplyMatrix((sead::Matrix33f*)((s32)path + 0x4C), (sead::Matrix33f*)((s32)path + 0x4C), &doorRotation2);
            mOpenBody->mModel->setRotation((sead::Matrix33f*)((s32)path + 0x4C));
            mOpenBody->mModel->setPosition(&mPosition);
            mOpenBody->mModel->setScale(&param->mScale);
            ownerId2 = mId;
            mOpenBody->setOwner(&ownerId2);
            mOpenBody->mRoom = (u16)mRoom;
            mOpenBody->update();
            sCollisionMgr->addStaticBody(mOpenBody, 0);
            mOpenBody->mIsEnabled = false;
        }
        initAnimator(1);
        setAnimResource(0, sMojDoorBossGanonAnimNames[0]);
        startAnimator();
        setAnimSpeed(0.0f);
        createKeyAnimators();
        if (sEventMgr->isFlagOn(0x2C7)) {
            mKeyAnimators[0]->mTracks->mSpeed = 1.0f;
            AnimTrack* tracks = mKeyAnimators[0]->mTracks;
            f32 endFrame = tracks->mEndFrame;
            if (tracks->mFrame != endFrame) {
                tracks->mFrame = endFrame;
                tracks->mIsFrameSet = true;
            }
        }
        if (sEventMgr->isFlagOn(0x2C9)) {
            mKeyAnimators[1]->mTracks->mSpeed = 1.0f;
            AnimTrack* tracks2 = mKeyAnimators[1]->mTracks;
            f32 endFrame2 = tracks2->mEndFrame;
            if (tracks2->mFrame != endFrame2) {
                tracks2->mFrame = endFrame2;
                tracks2->mIsFrameSet = true;
            }
        }
        if (sEventMgr->isFlagOn(0x2CB)) {
            mKeyAnimators[2]->mTracks->mSpeed = 1.0f;
            AnimTrack* tracks3 = mKeyAnimators[2]->mTracks;
            f32 endFrame3 = tracks3->mEndFrame;
            if (tracks3->mFrame != endFrame3) {
                tracks3->mFrame = endFrame3;
                tracks3->mIsFrameSet = true;
            }
        }
        if (sEventMgr->isFlagOn(0x2CD)) {
            mKeyAnimators[3]->mTracks->mSpeed = 1.0f;
            AnimTrack* tracks4 = mKeyAnimators[3]->mTracks;
            f32 endFrame4 = tracks4->mEndFrame;
            if (tracks4->mFrame != endFrame4) {
                tracks4->mFrame = endFrame4;
                tracks4->mIsFrameSet = true;
            }
        }
        updateKeyAnims();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 4;
        mStateMachine.initialize(this, 4);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &MojDoorBossGanon::enterWait, &MojDoorBossGanon::executeWait, NULL);
        mStateMachine.registerState(cState_UnlockKey, "cState_UnlockKey", &MojDoorBossGanon::enterUnlockKey, &MojDoorBossGanon::executeUnlockKey, NULL);
        mStateMachine.registerState(cState_OpenDoor, "cState_OpenDoor", &MojDoorBossGanon::enterOpenDoor, &MojDoorBossGanon::executeOpenDoor, NULL);
        mStateMachine.registerState(cState_Stay, "cState_Stay", NULL, &MojDoorBossGanon::executeStay, NULL);
        mStateMachine.change(cState_Wait);
        void* cameraEvent_ = operator new(0x108);
        void* newCameraEvent = cameraEvent_;
        if (newCameraEvent) {
            new (newCameraEvent) CameraEvent("\203\215\203\105\203\211\203\213\217\351\221\345\224\340\203\103\203\170\203\223\203\147" /* ロウラル城大扉イベント */, mId, 2, true);
            cameraEvent_ = newCameraEvent;
        }
        mCameraEvent = (CameraEvent*)cameraEvent_;
        registerEventReceiver();
    }
}

MojDoorBossGanon::~MojDoorBossGanon()
{

}
