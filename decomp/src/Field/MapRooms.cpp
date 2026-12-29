#include "Field/MapRoomsParts.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_0016F13C();

void MapRoom::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

bool MapRooms::onGroundContact(ContactInfo* contact)
{
    if (mHighestGround.y < contact->mPosition.y) mHighestGround = contact->mPosition;
    return true;
}

void MapRooms::update()
{
    for (s32 i = 0; mRoomNum > i; i++) {
        mRooms[i].calc();
    }
}

template <class Array>
static Array makePtrArray(void** buffer, s32 max)
{
    Array array;
    array.mPtrNum = 0;
    array.mPtrNumMax = 0;
    array.mPtrs = NULL;
    array.setBuffer(max, buffer);
    return array;
}

MapRooms::MapRooms()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      mActorParams(makePtrArray<sead::PtrArrayImpl>(mActorParamBuffer, 384)),
      mExtraParamNum(0),
      mExtraParamMax(0),
      mExtraParams(NULL),
      mFreeExtraParams(NULL),
      mExtraParamBuffer(NULL),
      mMassBlocks(makePtrArray<sead::PtrArray<MassBlock> >(mMassBlockBuffer, 512)),
      mRoomNum(0),
      mCurrentRoom(-1),
      mPrevRoom(-1),
      mLastSerial(0),
      mLastPlacementId(0),
      mGroundDelegate(this, &MapRooms::onGroundContact)
{
    mRails.mPtrNum = 0;
    mRails.mPtrNumMax = 0;
    mRails.mPtrs = NULL;
}

MapRooms::~MapRooms()
{
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) sMapMgr2->unk3C = 0;
    __aeabi_vec_dtor((void*)mRooms, (void*)&func_0016F13C, 0x50C, 64);
}
