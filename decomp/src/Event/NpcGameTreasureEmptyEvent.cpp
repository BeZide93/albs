#include "Event/NpcGameTreasureEmptyEvent.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Event/EventCallback.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void NpcGameTreasureEmptyEvent::start()
{
    EventCallback* startCallback = mStartCallback;
    if (startCallback) startCallback->invoke();
    mTimer = 0;
}

bool NpcGameTreasureEmptyEvent::calc()
{
    s32 timer = mTimer + 1;
    mTimer = timer;
    return (u32)timer >= 0x3C ? 1 : 0;
}

NpcGameTreasureEmptyEvent::~NpcGameTreasureEmptyEvent()
{

}

bool NpcGameTreasureEmptyEvent::isActorActive(ActorBase* actor)
{
    s32 actorCallback;
    s32 actorId = ((Actor*)actor)->getActorId();
    if (actorId != cActorId_NpcGameTreasure) {
        s32 actorId2 = ((Actor*)actor)->getActorId();
        if (actorId2 != cActorId_NpcGameTreasureUra) {
            actorCallback = (s32)mActorCallback;
            if (actorCallback == 0) return actorCallback;
            return vcall<bool>(actorCallback, 0x0, (s32)actor);
        }
    }
    actorCallback = 1;
    return actorCallback;
}
