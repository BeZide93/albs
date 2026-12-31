#include "Actor/ActorBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Heap/Heap.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Kind 0 removes every actor, kind 1 those of the room that was left, except the ones that a flag of their parameters keeps.
void ActorBase::onRoomLeave(s32 kind, s32 roomParity)
{
    if (kind != 1) {
        if (((s32)data_00725B44 & 1) != 0) goto L18;
    } else {
        if (mRoomParity != roomParity || (unk2C4 & 1) != 0) return;
        if (((s32)data_00725B44 & 1) != 0) goto L18;
    }
    if (__cxa_guard_acquire((s32*)&data_00725B44) != 0) data_00725B48 = (s32)data_006F64F4;
L18:;
    ActorBase* actorBase = (ActorBase*)checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B48);
    if (actorBase) actorBase = this;
    if (actorBase) vcall<void>(((u8*)actorBase + 0x320), 0x58, 0);
    mIsDead = true;
}

// Called when the actor is created, with its own heap as the current one.
void ActorBase::init()
{

}

// Whether the actor is updated in this frame; an event stops all actors that don't take part in it.
bool ActorBase::preCalc()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->mCurrent) return true;
    return sEventMgr2->isActorActive(this);
}

// Called in every frame: result is 0 if the actor wasn't updated, 1 if it died and 2 otherwise.
void ActorBase::postCalc(s32 result)
{

}

// Another actor tells this one something; what the number means is up to the actor.
s32 ActorBase::onSignal(s32 signal)
{
    return 0;
}

// Called right after init.
void ActorBase::onReady()
{
    mIsReady = true;
}

void updateModelAlpha(Actor* actor, ActorModel* model)
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (!sPlayerMgr2 || *sPlayerMgr2->mCarriedId != actor->mId) {
        MapMgr* sMapMgr2 = sMapMgr;
        if (sMapMgr2) {
            s16 room = actor->mRoom;
            if (room >= 0) sMapMgr2->updateModelAlpha(room, model);
        }
    }
}

// From now on onEventCalc is called in every frame.
void ActorBase::registerEventReceiver()
{
    sEventMgr->addReceiver(&mEventReceiver);
}

// Called in every frame with the event that is running, or NULL.
void ActorBase::onEventCalc(Event* event)
{

}

// Called in every frame in which preCalc says yes.
void ActorBase::calc()
{

}

ActorBase::ActorBase(ActorParam* param)
    : mParamProfile(((ActorParam&)mParamProfile = *param).mProfile),         // all that it is given stands first in an actor
      mHeap(sead::Heap::getCurrent()),
      mId(sActorMgr->mNewId),
      mProfile(param->mProfile),
      mRoomParity(sStageMgr->mStageHeapIndex),
      unk2D5(sActorMgr->unk3DBD8[0]),
      mIsReady(false),
      mIsDead(false),
      mFlags(0)
{
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mIsRegistered = false;
    mEventReceiver.mDefaultDelegate.mObject = this;
    (void (ActorBase::*&)(Event*))mEventReceiver.mDefaultDelegate.mFunction = &ActorBase::onEventCalc;
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
}

ActorBase::~ActorBase()
{
    if (mEventReceiver.mIsRegistered) {
        sead::ListImpl* list = mEventReceiver.mList;
        if (list) {
            mEventReceiver.mList = NULL;
            mEventReceiver.mListNode.erase();
            list->mCount--;
        }
        mEventReceiver.mIsRegistered = false;
    }
}

void MapMgr::updateModelAlpha(s32 room, ActorModel* model)
{
    f32 alpha = model->mAlpha;
    s32 priorityOffset = 0;
    if (mRooms != NULL && room < mRooms->mRoomNum) {
        const MapRoom& mapRoom = mRooms->mRooms[room];
        alpha = mapRoom.mFade * alpha;
        priorityOffset = mapRoom.mFadePriority;
    }
    model->setDrawAlpha(alpha < 1.0f ? priorityOffset : 0, alpha);
}

bool ActorBase::isFlagOn(s32 index)
{
    return sMapMgr->isFlagOn(mFlagNums[index], mFlagKinds[index]);
}

void ActorBase::setFlag(s32 index, bool isOn)
{
    sMapMgr->setFlag(mFlagNums[index], mFlagKinds[index], isOn);
}

bool isPreloading()
{
    s32 preloadNum = sStageMgr->mPreloadNum;
    if (preloadNum != 0) preloadNum = 1;
    return preloadNum;
}

s32 ActorBase::getLightSlotIndex(ActorModel* model)
{
    ActorProfile* profile = mProfile;
    LightMgr* sLightMgr2 = sLightMgr;
    if (!profile) return sLightMgr2->getMainSlotIndex();
    s16 placedRoom = mPlacedRoom;
    if (placedRoom < 0) placedRoom = mRoom;
    if (profile->mShapeTable.mLightType == 1) return sLightMgr2->getSlot3Index(placedRoom);
    return sLightMgr2->getMainSlotIndex(placedRoom);
}
