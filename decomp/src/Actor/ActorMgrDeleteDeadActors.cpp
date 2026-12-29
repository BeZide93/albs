#include "Actor/ActorBase.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void ActorMgr::deleteDeadActors()
{
    s32 deadActorsOffset = mDeadActorsOffset;
    s32 listEnd = (s32)((u8*)this + -mDeadActorsOffset + 0x3DB9C);
    ActorBase* actorBase = (ActorBase*)((u8*)mDeadActors.mStartEnd.mNext + -deadActorsOffset);
    s32 next = field<s32>(actorBase, deadActorsOffset + 0x4);
    while ((u32)(s32)actorBase != (u32)listEnd) {
        ((sead::ListNode*)((u8*)actorBase + mDeadActorsOffset))->erase();
        mDeadActors.mCount--;
        mTable.remove(actorBase);
        sead::Heap* heap = actorBase->mHeap;
        actorBase->~ActorBase();
        heap->destroy();
        actorBase = (ActorBase*)(next - deadActorsOffset);
        next = field<s32>(next, 0x4);
    }
}
