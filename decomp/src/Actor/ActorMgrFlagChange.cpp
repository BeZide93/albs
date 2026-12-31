#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Heap/FrameHeap.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// Tells all actors that are bound to a flag of the map that it was set or cleared.
void ActorMgr::onFlagChange(s32 num, s32 kind, bool isOn)
{
    ActorBase** end = mTable.mEnd;
    ActorBase** actors = mTable.mActors;
    while (actors != end) {
        ActorBase* actors2 = *actors;
        if (actors2 && !actors2->mIsDead) {
            actors2 = sead::DynamicCast<MassBase>(actors2);
            ActorBase* actorBase = actors2;
            if (!actorBase) {
                ActorBase* actors3 = *actors;
                s32 i = 0;
                while (actors3->mFlagNums[i] != num || actors3->mFlagKinds[i] != kind) {
                    i++;
                    if (i >= 2) goto L74;
                }
                Actor* actor = sead::DynamicCast<Actor>(actors3);
                Actor* actor2 = actor ? actor : actor;
                if (actor2) {
                    if (!isOn) {
                        s32 v2 = field<s32>(actor2, 0x320);
                        if (i == 0) {
                            ((void (*)(s32))field<s32>(v2, 0x50))((s32)&((EventPlayerHost&)*actor2));
                        } else {
                            ((void (*)(s32))field<s32>(v2, 0x54))((s32)&((EventPlayerHost&)*actor2));
                        }
                    } else {
                        s32 v7 = field<s32>(actor2, 0x320);
                        if (i == 0) {
                            ((void (*)(s32))field<s32>(v7, 0x48))((s32)&((EventPlayerHost&)*actor2));
                        } else {
                            ((void (*)(s32))field<s32>(v7, 0x4C))((s32)&((EventPlayerHost&)*actor2));
                        }
                    }
                }
            } else {
                ((MassBase*)actorBase)->onFlagChange(num, kind, isOn);
            }
        }
    L74:;
        actors = &actors[1];
    }
}

void ActorMgr::createActorHeap(ActorHeap* heap, bool isMass)
{
    if (!heap->mHeap) {
        if (!isMass) {
            heap->mHeap = sead::FrameHeap::tryCreate(0, "ActorAdditionalHeap", mActorHeap, 1, false);
            return;
        }
        heap->mHeap = sead::FrameHeap::tryCreate(0, "ActorAdditionalHeap", mMassUnitHeap, 1, false);
    }
}
