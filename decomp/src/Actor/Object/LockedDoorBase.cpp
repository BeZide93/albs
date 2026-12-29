#include "Actor/Object/LockedDoorBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/MojDoorChurch.hpp"
#include "Actor/Object/MojDoorHyrule.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Event/Event.hpp"
#include "Event/MessageEvent.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_00726274;

s32 LockedDoorBase::startAction(ActionInfo* info)
{
    s32 action = getAction(info);
    if (action == 2) {
        mIsEventRequested = true;
        mIsMessageRequested = true;
        action = 0;
    }
    return action;
}

void LockedDoorBase::executeClose()
{
    if (isAnimEnd()) mStateMachine.change(cState_CloseStay);
}

void LockedDoorBase::enterOpen()
{
    mIsOpened = true;
    playAnim(0);
    setAnimSpeed(1.0f);
    mCollisionBody->mIsEnabled = false;
    removeInteractCollider();
}

void LockedDoorBase::executeOpenStay()
{
    Actor* actor = sActorMgr->mTable.findById(mId);
    s32 v = data_00726274;
    MojDoorHyrule* mojDoorHyrule = sead::DynamicCast<MojDoorHyrule>(actor);
    if (!mojDoorHyrule) {
        if ((u16)mArgs[0] == 0) {
            v = isFlagOn(0);
            if (v != 0) return;
        } else {
            v = isFlagOn(0);
            if (v == 0) return;
        }
        mStateMachine.change(cState_Close);
    }
}

void LockedDoorBase::executeCloseStay()
{
    Actor* actor = sActorMgr->mTable.findById(mId);
    MojDoorHyrule* mojDoorHyrule = sead::DynamicCast<MojDoorHyrule>(actor);
    if (!mojDoorHyrule) {
        if ((u16)mArgs[0] == 0) {
            if (!isFlagOn(0)) return;
        } else if (isFlagOn(0)) {
            return;
        }
    } else if (!isFlagOn(0)) {
        return;
    }
    mStateMachine.change(cState_Open);
}

void LockedDoorBase::enterClose()
{
    Actor* actor = sActorMgr->mTable.findById(mId);
    MojDoorChurch* mojDoorChurch = sead::DynamicCast<MojDoorChurch>(actor);
    if (mojDoorChurch) playSE(sead::SafeString("SE_DoorChurch_CLOSE"), NULL);
    mIsOpened = false;
    playAnim(1);
    setAnimSpeed(1.0f);
    if ((u16)mArgs[1] == 0) registerInteractCollider();
    mCollisionBody->mIsEnabled = true;
}

void LockedDoorBase::enterOpenStay()
{

}

void LockedDoorBase::onEventCalc(Event* event)
{
    if (mIsEventRequested) {
        if (!mIsMessageRequested) {
            if (mWaitEvent->request((u16)toUInt(getAnimEndFrame()))) mIsEventRequested = false;
            return;
        }
        MessageEvent* messageEvent = mMessageEvent;
        messageEvent->requestFlow(mMessageLabel, false);
        mIsMessageRequested = false;
        mIsEventRequested = false;
    }
}

void LockedDoorBase::enterCloseStay()
{

}

void LockedDoorBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateAnim();
    mModel->updateMatrix();
}

void LockedDoorBase::executeOpen()
{
    if (isAnimEnd()) mStateMachine.change(cState_OpenStay);
}

LockedDoorBase::LockedDoorBase(ActorParam* param)
    : DoorBase(param), mMessageLabel((const char*)data_006C57E0)
{
    mStateMachine.mOwner = NULL;
    mMessageEvent = NULL;
    mWaitEvent = NULL;
    mIsEventRequested = false;
    mIsMessageRequested = false;
    createInteractShape(0);
    registerInteractCollider();
    mModel = createModel(0, 0, 0, true, 0, 0);
    if ((u16)mArgs[1] == 1) removeInteractCollider();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Open, "cState_Open", &LockedDoorBase::enterOpen, &LockedDoorBase::executeOpen, NULL);
    mStateMachine.registerState(cState_OpenStay, "cState_OpenStay", &LockedDoorBase::enterOpenStay, &LockedDoorBase::executeOpenStay, NULL);
    mStateMachine.registerState(cState_Close, "cState_Close", &LockedDoorBase::enterClose, &LockedDoorBase::executeClose, NULL);
    mStateMachine.registerState(cState_CloseStay, "cState_CloseStay", &LockedDoorBase::enterCloseStay, &LockedDoorBase::executeCloseStay, NULL);
    mFlags |= 2;
    mWaitEvent = new WaitEvent(mId, 0);
    registerEventReceiver();
}

s32 LockedDoorBase::getAction(ActionInfo* info)
{
    s32 action;
    if (!mIsOpened) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 distanceX = mPosition.x - playerPosition->x;
        f32 distanceY = mPosition.y - playerPosition->y;
        f32 distanceZ = mPosition.z - playerPosition->z;
        if (distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ < 0.8f) {
            action = 2;
            return action;
        }
    }
    action = 0;
    return action;
}
