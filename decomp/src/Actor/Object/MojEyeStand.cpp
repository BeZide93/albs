#include "Actor/Object/MojEyeStand.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);

f32 getEyeBallHeight()
{
    return 0.95f;
}

void MojEyeStand::executeUnlock()
{
    u32 time = mUnlockTimer.mTime;
    if (mUnlockTimer.mDuration > time) {
        mUnlockTimer.mTime = (s32)time + 1;
    } else {
        mUnlockEvent->requestEnd();
        if (!isFlagOn(0)) {
            setFlag(0, true);
        } else {
            setFlag(1, true);
        }
        mStateMachine.change(cState_Unlocked);
    }
}

bool MojEyeStand::unlock()
{
    s32 isChanged;
    if ((u8)mStateMachine.mState != cState_Wait) {
        isChanged = 0;
    } else {
        mStateMachine.change(cState_Unlock);
        playSE(sead::SafeString("SE_EyeStand_ON"), NULL);
        isChanged = 1;
    }
    return isChanged;
}

void MojEyeStand::enterWait()
{

}

void MojEyeStand::executeUnlocked()
{

}

void MojEyeStand::exitUnlock(s32 next)
{

}

void MojEyeStand::enterUnlock()
{
    mIsEventPending = true;
    mUnlockTimer.mDuration = 0x3C;
    mUnlockTimer.mRate = 0.016666668f;
    mUnlockTimer.mTime = 0;
}

void MojEyeStand::createCollisionBody()
{
    s32 ownerId;
    mCollisionBody = new CollisionBody();
    CollisionShape* collisionShape = createShape(0);
    collisionShape->mAttribute = 0xA0;
    mCollisionBody->mShape = collisionShape;
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->mShape->mAttribute = 4;
    mCollisionBody->update();
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
}

void MojEyeStand::enterUnlocked()
{

}

void MojEyeStand::onEventCalc(Event* event)
{
    bool isEventPending = mIsEventPending;
    if (isEventPending) {
        isEventPending = false;
        if (mUnlockEvent->request(0x3C)) mIsEventPending = isEventPending;
    }
}

void MojEyeStand::calc()
{
    sead::Vector3f correction;
    sead::Vector3f shapeOffset;
    f32 y = mVelocity.y;
    f32 x = y;
    if (x < 0.0f || x > 0.0f) y = 0.0f;
    mVelocity.y = y;
    f32 x2 = func_00115C54(&mPosition, &mPosition, &mVelocity);
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    correction.x = 0.0f;
    correction.y = 0.0f;
    correction.z = 0.0f;
    shapeOffset.x = 0.0f;
    shapeOffset.y = 0.5f;
    shapeOffset.z = 0.5f;
    if (moveAndCollide(&correction, &shapeOffset, 0xDDF, 0.5f) != 0) {
        mPosition.setAdd(mPosition, correction);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    CollisionShape* shape = mCollisionBody->mShape;
    shape->mPosition = mPosition;
    mCollisionBody->update();
}

void MojEyeStand::executeWait()
{

}

MojEyeStand::MojEyeStand(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f eyeBallPosition;
    f32 x;
    mCollisionBody = NULL;
    mModel = NULL;
    mEyeBallModel = NULL;
    mStateMachine.mOwner = NULL;
    mUnlockEvent = NULL;
    mUnlockTimer.mTime = 0;
    mUnlockTimer.mDuration = 0;
    mUnlockTimer.mRate = 1.0f;
    mIsEventPending = false;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->setVisible(true);
    if (mFlagNums[0] == 0) mEyeBallModel = createActorModel(mProfile, 0, 1, 0, 0, 0);
    createCollisionBody();
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    if (mEyeBallModel) {
        f32 x21 = mPosition.x;
        f32 y = mPosition.y;
        eyeBallPosition.z = mPosition.z;
        eyeBallPosition.x = x21;
        eyeBallPosition.y = getEyeBallHeight() + y;
        ActorModel* eyeBallModel = mEyeBallModel;
        eyeBallModel->mFlags |= 0x40000000;
        makeMatrixY(&eyeBallModel->mMatrix, 0, &eyeBallPosition);
        mEyeBallModel->updateMatrix();
    }
    mUnlockEvent = new WaitEvent(mId, 0);
    registerEventReceiver();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojEyeStand::enterWait, &MojEyeStand::executeWait, NULL);
    mStateMachine.registerState(cState_Unlock, "cState_Unlock", &MojEyeStand::enterUnlock, &MojEyeStand::executeUnlock, &MojEyeStand::exitUnlock);
    mStateMachine.registerState(cState_Unlocked, "cState_Unlocked", &MojEyeStand::enterUnlocked, &MojEyeStand::executeUnlocked, NULL);
    if (mFlagNums[0] == 0) {
        mStateMachine.change(cState_Unlocked);
    } else {
        mStateMachine.change(cState_Wait);
    }
}

MojEyeStand::~MojEyeStand()
{

}
