#pragma once

#include "Event/Event.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActiveActorNode;
class ActorBase;
class ActorEvent;
struct S_C_006D3A94_3C;

// 0x4 bytes, as far as is known
struct S_C_006D3A94_3C
{
    u8 unk0[0x4];
};

// An event during which only its own actor and those on its list go on moving.
// 0x4c bytes, as far as is known
class ActorEvent : public Event
{
public:
    SEAD_RTTI_OVERRIDE(ActorEvent, Event);
    ActorEvent(sead::SafeString* name, s32 actorId, s8 priority, bool endsOnClear); // 00230740
    ~ActorEvent(); // 005027C0
    virtual void start(); // 002306DC v10
    virtual void end(); // 00230674 v20
    virtual void cancel(); // 002306F8 v24
    virtual bool isActorActive(ActorBase* actor); // 00532984 v2C
    bool addActiveActor(s32 id); // 00230610

    s32 mActorId; // 30
    sead::ListImpl mActiveActors; // 34
    ActiveActorNode* mFreeNode; // 40
    ActiveActorNode* mNodeBuffer; // 44
    s32 mNodeNumMax; // 48
};

inline ActorEvent::~ActorEvent()
{

}
