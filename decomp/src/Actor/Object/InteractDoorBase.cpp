#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/InteractDoorBase.hpp"
#include "Actor/Object/InteractDoorState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/Event.hpp"
#include "Event/MessageEvent.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

s32 InteractDoorBase::startAction(ActionInfo* info)
{
    if ((!mIsLockedByFlag && isFlagOn(0)) || (mIsLockedByFlag == 1 && !isFlagOn(0))) {
        mIsEventWanted = true;
        mIsMessageWanted = true;
        return 3;
    }
    mIsOpened = true;
    open();
    return 2;
}

void InteractDoorBase::onEventCalc(Event* event)
{
    if (mIsEventWanted) {
        if (!mIsMessageWanted) {
            if (mWaitEvent->request((u16)toUInt(getAnimEndFrame()))) mIsEventWanted = false;
            return;
        }
        MessageEvent* messageEvent = mMessageEvent;
        messageEvent->requestFlow(mMessageLabel, false);
        mIsMessageWanted = false;
        mIsEventWanted = false;
    }
}

void InteractDoorBase::calc()
{
    s32 actorId;
    s32 nextState;
    switch (mState) {
    case cInteractDoorState_Closed:
        actorId = getActorId();
        if (actorId != cActorId_MojDoorHouse) {
            s32 actorId2 = getActorId();
            if (actorId2 != cActorId_MojDoorOre) return;
        }
        if (mFlagNums[1] == 0 || !isFlagOn(1)) return;
        open();
        return;
    case cInteractDoorState_Opening:
        updateAnim();
        mModel->updateMatrix();
        if (!isAnimEnd()) return;
        nextState = 3;
        break;
    case cInteractDoorState_Closing:
        updateAnim();
        mModel->updateMatrix();
        if (!isAnimEnd()) return;
        registerInteractCollider();
        sCollisionMgr->addStaticBody(mCollisionBody, 0);
        mState = cInteractDoorState_Closed;
        return;
    case cInteractDoorState_EndEvent:
        mWaitEvent->requestEnd();
        nextState = 4;
        break;
    default:
        return;
    }
    mState = (InteractDoorState)nextState;
    return;
}

void InteractDoorBase::open()
{
    mState = cInteractDoorState_Opening;
    sCollisionMgr->removeBody(mCollisionBody);
    removeInteractCollider();
    playAnim(0);
    mIsEventWanted = true;
    s32 actorId = getActorId();
    if (actorId != cActorId_MojDoorHyruleSmall) {
        playSE(sead::SafeString("SE_DoorHouse_OPEN"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_DoorHyruleSmall_OPEN"), NULL);
}

InteractDoorBase::InteractDoorBase(ActorParam* param)
    : DoorBase(param), mMessageLabel((const char*)data_006C57E0)
{
    mMessageEvent = NULL;
    mWaitEvent = NULL;
    mState = cInteractDoorState_Closed;
    mIsLockedByFlag = false;
    mIsEventWanted = false;
    mIsMessageWanted = false;
    if ((u16)mArgs[0] != 0) mIsLockedByFlag = true;
    createInteractShape(0);
    registerInteractCollider();
    mWaitEvent = new WaitEvent(mId, 0);
    registerEventReceiver();
}

s32 InteractDoorBase::getAction(ActionInfo* info)
{
    s32 action;
    if (!mIsOpened) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x = mPosition.x - playerPosition->x;
        f32 x2 = mPosition.y - playerPosition->y;
        f32 x3 = mPosition.z - playerPosition->z;
        if (x * x + x2 * x2 + x3 * x3 < 0.8f) {
            action = 2;
            return action;
        }
    }
    action = 0;
    return action;
}
