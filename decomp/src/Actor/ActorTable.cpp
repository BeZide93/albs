#include "Actor/ActorTable.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Types.hpp"

void ActorTable::remove(ActorBase* actor)
{
    ActorBase** newEnd;
    s32 index = (u32)actor->mId >> 0x16;
    ActorBase** actors = mActors;
    if ((u32)mCapacity > (u32)index) actors = &actors[index];
    *actors = NULL;
    s32 freeIndex = mFreeIndex;
    ActorBase** actors2 = mActors;
    ActorBase** end = mEnd;
    if ((u32)freeIndex >= (u32)index) freeIndex = index;
    mFreeIndex = freeIndex;
    if (end == &actors2[index + 1] && end != actors2) {
        do {
            newEnd = mEnd;
            if (newEnd[-1]) break;
            mEnd = &newEnd[-1];
        } while (&newEnd[-1] != actors2);
    }
}
