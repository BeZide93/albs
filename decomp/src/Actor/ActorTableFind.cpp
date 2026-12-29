#include "Actor/ActorTableFind.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

Actor* ActorTable::findById(s32 id)
{
    ActorBase* actors;
    if (id != 0) {
        actors = mActors[((u32)id >> 0x16)];
        if (actors && !actors->mIsDead && actors->mId == id) return (Actor*)actors;
    }
    actors = NULL;
    return (Actor*)actors;
}

ActorBase* ActorTable::findByPlacementId(s32 placementId, s32 skipCount)
{
    ActorBase* actors2;
    if (placementId > 0) {
        ActorBase** actors = mActors;
        ActorBase** end = mEnd;
        while (end != actors) {
            actors2 = *actors;
            if (actors2 && !actors2->mIsDead && actors2->mPlacementId == placementId) {
                skipCount--;
                if (skipCount < 0) return actors2;
            }
            actors = &actors[1];
        }
    }
    actors2 = NULL;
    return actors2;
}

ActorBase* ActorTable::findByPlacementId(s32 placementId, s32 roomParity, s32 skipCount)
{
    ActorBase* actors2;
    if (placementId > 0) {
        ActorBase** actors = mActors;
        ActorBase** end = mEnd;
        while (end != actors) {
            actors2 = *actors;
            if (actors2 && !actors2->mIsDead && actors2->mPlacementId == placementId && actors2->mRoomParity == roomParity) {
                skipCount--;
                if (skipCount < 0) return actors2;
            }
            actors = &actors[1];
        }
    }
    actors2 = NULL;
    return actors2;
}

ActorBase** ActorTable::findNextIf(void* filter, ActorBase** start)
{
    ActorBase** end = mEnd;
    if (start >= mActors) {
        ActorBase** last = end;
        if (last >= start) {
            ActorBase** current = start;
            if (last != start) {
                do {
                    ActorBase* actor = *current;
                    if (actor && !actor->mIsDead && vcall<s32>(filter, 0x0, (s32)actor) != 0) break;
                    current = &current[1];
                } while (mEnd != current);
            }
            end = current;
        }
    }
    return end;
}

s32 ActorTable::countIf(void* filter)
{
    ActorBase** actors = mActors;
    s32 i = 0;
    while (mEnd != actors) {
        ActorBase* actors2 = *actors;
        if (actors2 && !actors2->mIsDead && vcall<s32>(filter, 0x0, (s32)actors2) != 0) i++;
        actors = &actors[1];
    }
    return i;
}

void ActorTable::forEach(void* func, void* arg)
{
    ActorBase** actors = mActors;
    while (mEnd != actors) {
        ActorBase* actors2 = *actors;
        if (actors2 && !actors2->mIsDead) ((void (*)(s32, s32))func)((s32)actors2, (s32)arg);
        actors = &actors[1];
    }
}
