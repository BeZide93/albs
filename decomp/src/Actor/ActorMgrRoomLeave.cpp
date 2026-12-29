#include "Actor/ActorMgrRoomLeave.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorHeap.hpp"
#include "Heap/Heap.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ActorMgr::destroyActorHeap(ActorHeap* heap)
{
    sead::Heap* heap2 = heap->mHeap;
    if (heap2) {
        heap2->destroy();
        heap->mHeap = NULL;
    }
}

void removeRoomActor(ActorBase* actor, s32 roomParity)
{
    actor->onRoomLeave(1, roomParity);
}
