#include "Actor/Object/MojBarrier.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojBarrierPhase.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraParam.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069C85C;
extern s32 data_0069C860;
extern f32 data_0069C8A4;
extern f32 data_0069C8B0;
extern f32 data_0069C8B4;
extern f32 data_0069C8B8;
extern f32 data_0069C8BC;
extern s32 data_0069C8CC;
extern const char* sMojBarrierBgmName;

void MojBarrier::createAnimators()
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
    mWaitAnimator->loadResource(0, sMojBarrierMaterialAnimNames[0], profile->mModelResources[0]);
    mBreakAnimator->loadResource(0, sMojBarrierMaterialAnimNames[1], profile->mModelResources[0]);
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

void MojBarrier::executeOnBreak()
{
    if (mPhase == cMojBarrierPhase_Break) {
        AnimTrack* track = mBreakAnimator->mTracks;
        if (!track->mIsLoop) {
            if (!(track->mSpeed >= 0.0f)) {
                if (!(track->mFrame <= 0.0f)) return;
            } else if (track->mFrame != track->mEndFrame) {
                return;
            }
            Event* current = sEventMgr->mCurrent;
            if (current && current == &mEvent && !mEvent.mIsEndRequested) {
                mEvent.requestEnd(0x3C);
                setFlag(1, true);
            }
            Event* current2 = sEventMgr->mCurrent;
            if (!current2 || current2 != &mEvent) mIsDead = true;
        }
    }
}

// Counts only if the sword is the one that the story needs; another one hurts the player.
bool MojBarrier::onHit(ContactInfo* contact)
{
    if (mPhase == cMojBarrierPhase_Wait) {
        mHitInfo.add(mHitAttr, contact);
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            if (hitKind == cHitKind_Sword || hitKind == cHitKind_Hammer) {
                if ((mHitInfo.mSwordBits & 0xC000000) == 0x4000000) {
                    mPhase = cMojBarrierPhase_Hit;
                } else {
                    sPlayerMgr->damageWithElectricity(-mCollider->mAttr.mDamage);
                }
            }
        }
    }
    return false;
}

void MojBarrier::enterWait()
{

}

void MojBarrier::enterOnHit()
{
    sPlayerMgr->clearPlayerActiveInEvents();
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** found = sActorMgr2->findNextActor(cActorId_ObjSwordBeam, sActorMgr2->mTable.mActors);
    ActorBase* swordBeam = *found;
    if (swordBeam) mEvent.addActiveActor(swordBeam->mId);
    playSE(sead::SafeString("SE_Barrier_VANISH"), NULL);
    sSoundMgr->stopBgm(0xF);
}

void MojBarrier::enterOnBreak()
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
    sPlayerMgr->setPlayerActiveInEvents();
    playSE(sead::SafeString("SE_Barrier_VANISH_FIN"), NULL);
    sSoundMgr->playBgmAfterEvent((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(sMojBarrierBgmName), 0);
}

void MojBarrier::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f cameraTarget;
    sead::Vector3f vector;
    if (mPhase == cMojBarrierPhase_Hit) {
        mPhase = cMojBarrierPhase_Event;
        f32 x = data_0069C8B0;
        f32 x2 = data_0069C8B4;
        f32 x3 = data_0069C8B8;
        f32 x4 = data_0069C8BC;
        cameraParam.mFovy = data_0069C8A4;
        cameraParam.mDistance = x;
        cameraParam.mStereoParam.mLevelDistance = x2;
        cameraParam.mStereoParam.mFactor = x3;
        field<f32>(&cameraParam, 0x18) = x4;
        field<s32>(&cameraParam, 0x28) = data_0069C8CC;
        cameraParam.mAngleX = sMojBarrierCameraAngleX;
        cameraParam.mAngleY = sMojBarrierCameraAngleY;
        cameraParam.mAtOffset = *&sMojBarrierCameraOffset;
        vector.setAdd(mPosition, sMojBarrierCameraOffset);
        cameraTarget = vector;
        mEvent.CameraEvent::requestWithCamera(&cameraTarget, &cameraParam, false);
    }
}

bool MojBarrier::isInRange()
{
    return true;
}

void MojBarrier::calc()
{
    sead::Vector3f modelPosition;
    sead::Vector3f vector;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mWaitAnimator->update();
    mBreakAnimator->update();
    mWaitAnimator->apply(mModel, 1);
    mBreakAnimator->apply(mModel, 1);
    vector.setAdd(mPosition, sMojBarrierModelOffset);
    modelPosition = vector;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &modelPosition);
    mModel->updateMatrix();
    mHitInfo.clear();
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1F00, NULL, NULL);
}

void MojBarrier::executeWait()
{
    playSE2(sead::SafeString("SE_Barrier_EXIST"), NULL);
    Event* current = sEventMgr->mCurrent;
    if (current && current == &mEvent) mStateMachine.change(cState_OnHit);
}

MojBarrier::MojBarrier(ActorParam* param)
    : Actor(param), mHitShape(createShape(0)), mBodyShape(createShape(0)), mCollider(new Collider()), mEvent("\214\213\212\105\224\152\211\363\203\103\203\170\203\223\203\147" /* 結界破壊イベント */, mId, 0, true)
{
    s32 b203c;
    sead::Vector3f vector2;
    s32 b103c;
    sead::Vector3f vector;
    s32 b3c;
    sead::Vector3f modelPosition;
    s32 v = data_0069C85C;
    mHitDelegate.mFunction[1] = data_0069C860;
    mHitDelegate.mFunction[0] = v;
    mHitDelegate.mOwner = this;
    mStateMachine.mOwner = NULL;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mHasAppearFlag = flagNums;
    s32 flagNums2 = param->mFlagNums[1];
    if (flagNums2 != 0) flagNums2 = 1;
    mHasBrokenFlag = flagNums2;
    unk4E4 = 0xFFFF;
    unk4E8 = 0.000015259022f;
    unk4E0 = 0;
    mModel = NULL;
    mWaitAnimator = NULL;
    mBreakAnimator = NULL;
    unk4F8 = 1.0f;
    mPhase = cMojBarrierPhase_Wait;
    mBreakTimer = 0;
    if ((!mHasAppearFlag || isFlagOn(0)) && (!mHasBrokenFlag || !isFlagOn(1))) {
        mHitShape->mPosition = mPosition;
        mHitShape->update();
        mBodyShape->mPosition = mPosition;
        s32 bodySize = (s32)((u8*)mBodyShape + 0x58);
        vector.setMul(*(sead::Vector3f*)((u8*)mHitShape + 0x58), 0.9f);
        copy<3>((void*)bodySize, &vector);
        mBodyShape->update();
        CollisionShape* bodyShape = mBodyShape;
        field<u16>(&vector, 0x0) = 0xA4;
        bodyShape->mAttribute = 0xA4;
        b3c = mId;
        initCollider(mCollider, mHitShape, mHitAttr, &b3c, mRoom, NULL, 0xFFFF);
        b103c = mId;
        initCollider(mCollider, mBodyShape, mHitAttr, &b103c, mRoom, NULL, 0xFFFF);
        mBody.mShape = mBodyShape;
        b203c = mId;
        mBody.setOwner(&b203c);
        mBody.mRoom = (u16)mRoom;
        sCollisionMgr->addStaticBody(&mBody, 2);
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 3;
        mStateMachine.initialize(this, 3);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &MojBarrier::enterWait, &MojBarrier::executeWait, NULL);
        mStateMachine.registerState(cState_OnHit, "cState_OnHit", &MojBarrier::enterOnHit, &MojBarrier::executeOnHit, NULL);
        mStateMachine.registerState(cState_OnBreak, "cState_OnBreak", &MojBarrier::enterOnBreak, &MojBarrier::executeOnBreak, NULL);
        mStateMachine.change(cState_Wait);
        mModel = createModel(1, 0, 0, false, 0, 0);
        modelPosition.setAdd(mPosition, sMojBarrierModelOffset);
        vector2 = modelPosition;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &vector2);
        mModel->updateMatrix();
        createAnimators();
        mFlags |= 2;
        registerEventReceiver();
    } else {
        mIsDead = true;
    }
}

MojBarrier::~MojBarrier()
{
}
