#include "Actor/Object/ObjTriForceBrave.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/TriForceBraveGetEvent.hpp"
#include "Field/Course.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_006A2D48;
extern s32 data_006A2D4C;
extern s32 data_006A2DC8;
extern s32 data_006A2DCC;
extern u8 data_006DE798[];
extern u8 data_006F4A10[];

bool ObjTriForceBrave::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

void ObjTriForceBrave::enterWait()
{
    playAnim(1);
}

// 0 rises, 1 waits, 2 is taken.
void ObjTriForceBrave::playAnim(s32 anim)
{
    AnimRequest request(anim, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 1.0f;
    if (anim == 0) {
        AnimRequest materialRequest(anim, 0, false);
        mMaterialAnimator->play(&materialRequest);
        mMaterialAnimator->mTracks->mSpeed = 1.0f;
    }
}

void ObjTriForceBrave::init()
{
    registerEventReceiver();
    ActorBase::init();
}

void ObjTriForceBrave::onEventCalc(Event* event)
{
    if (!mIsStageChangeWanted) {
        if (mIsEventWanted) {
            TriForceBraveGetEvent* getEvent = mGetEvent;
            if (getEvent->requestFlow(sTriForceGetEventLabel, false)) mIsEventWanted = false;
        }
    } else if (sStageMgr->requestChange(&mNextStage, cFaderKind_LoadingWhite, false)) {
        mIsStageChangeWanted = false;
    }
}

void ObjTriForceBrave::enterUpEndWait()
{
    playAnim(1);
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorBase** stepEntry = sActorMgr2->findNextActor(cActorId_MojSagesPlaceStep, sActorMgr2->mTable.mActors);
        while (sActorMgr2->mTable.mEnd != stepEntry) {
            ActorBase* step = *stepEntry;
            if (step) {
                mStepId = step->mId;
                break;
            }
            stepEntry = sActorMgr2->findNextActor(cActorId_MojSagesPlaceStep, &stepEntry[1]);
        }
    }
}

void ObjTriForceBrave::enterUpEndAction()
{

}

void ObjTriForceBrave::calc()
{
    sead::Vector3f position;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
}

void ObjTriForceBrave::executeWait()
{

}

ObjTriForceBrave::ObjTriForceBrave(ActorParam* param)
    : Actor(param), mShape(createShape(0)), mCameraRequest(0)
{
    sead::Vector3f position;
    s32 ownerId;
    f32 x;
    mModelResource = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mGetEvent = NULL;
    mHitInfo = NULL;
    s32 v2 = data_006A2D48;
    s32 v3 = data_006A2D4C;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v2;
    mHitDelegate.mFunction[1] = v3;
    mStateMachine.mOwner = NULL;
    mSageId = 0;
    mStepId = 0;
    mAlpha = 1.0f;
    mRiseSpeed = 0.0f;
    mEventStep = 0;
    mVanishFrames = 1;
    mPlayerWaitFrames = 1;
    mTwinkleEndFrames = 1;
    mIsEventWanted = false;
    mIsStageChangeWanted = false;
    mIsLastTurn = false;
    unk4F8 = 0;
    unk4FC = 0;
    mNextStage.mCourse = cCourse_FieldLight;
    mNextStage.mStage = 0;
    mNextStage.mEntrance = 0;
    mNextStage.mHasEntrance = false;
    mCameraMgrId = 0;
    mModelResource = mProfile->mModelResources[0];
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = createAnimator(3, true);
    for (s32 i = 0; i < 3; i++) {
        mAnimator->loadResource_00169688(i, sObjTriForceBraveAnimNames[i], mModelResource);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0, false);
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->apply(mModel, 0);
    Animator* animator = createAnimator(1, false);
    mMaterialAnimator = animator;
    animator->loadResource(0, sObjTriForceBraveAnimNames[0], mModelResource);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request2(0, 0, false);
    mMaterialAnimator->play(&request2);
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    mMaterialAnimator->apply(mModel, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjTriForceBrave::enterWait, &ObjTriForceBrave::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjTriForceBrave::enterAppear, &ObjTriForceBrave::executeAppear, NULL);
    mStateMachine.registerState(cState_UpEndWait, "cState_UpEndWait", &ObjTriForceBrave::enterUpEndWait, &ObjTriForceBrave::executeUpEndWait, NULL);
    mStateMachine.registerState(cState_UpEndAction, "cState_UpEndAction", &ObjTriForceBrave::enterUpEndAction, &ObjTriForceBrave::executeUpEndAction, NULL);
    mStateMachine.registerState(cState_GetWait, "cState_GetWait", &ObjTriForceBrave::enterGetWait, &ObjTriForceBrave::executeGetWait, NULL);
    mStateMachine.registerState(cState_GetEvent, "cState_GetEvent", &ObjTriForceBrave::enterGetEvent, &ObjTriForceBrave::executeGetEvent, NULL);
    mStateMachine.registerState(cState_Twinkle, "cState_Twinkle", &ObjTriForceBrave::enterTwinkle, &ObjTriForceBrave::executeTwinkle, NULL);
    mStateMachine.change(cState_Wait);
    position = mPosition;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    mHitInfo = new HitInfo();
    f32 x65 = position.y + 0.5f;
    CollisionShape* shape = mShape;
    shape->mPosition.x = position.x;
    shape->mPosition.y = x65;
    shape->mPosition.z = position.z;
    mShape->update();
    mCollider.mShape = mShape;
    ownerId = mId;
    mCollider.setOwner(&ownerId);
    mCollider.mRoom = (u16)mRoom;
    mCollider.mIsEnabled = false;
    sCollisionMgr->addCollider(&mCollider, 5);
    void* getEvent = operator new(0x2E0);
    if (getEvent) {
        new (getEvent) TriForceBraveGetEvent(sEmptyString, 0, 7, true);
        field<s32>(getEvent, 0x2CC) = (s32)data_006F4A10;
        s32 v37 = data_006A2DC8;
        s32 v38 = data_006A2DCC;
        field<s32>(getEvent, 0x2D0) = (s32)getEvent;
        field<s32>(getEvent, 0x2D4) = v37;
        field<s32>(getEvent, 0x2D8) = v38;
        field<s32>(getEvent, 0x2B8) = (s32)((u8*)getEvent + 0x2CC);
    }
    mGetEvent = (TriForceBraveGetEvent*)getEvent;
    mViewDistanceSq = -1.0f;
    mFlags |= 2;
}

ObjTriForceBrave::~ObjTriForceBrave()
{

}
