#pragma once

#include "Event/Event.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class NpcGameTreasureEmptyEvent;
struct S_C_006EF7EC_30;

// 0x4 bytes, as far as is known
struct S_C_006EF7EC_30
{
    u8 unk0[0x4];
};

// Keeps the game going for one more second after the last chest was opened, so that the prize can be seen; only the owner of the game moves meanwhile.
// 0x34 bytes, as far as is known
class NpcGameTreasureEmptyEvent : public Event
{
public:
    NpcGameTreasureEmptyEvent(sead::SafeString* name, s8 priority, bool endsOnClear) : Event(name, priority, endsOnClear) {}
    ~NpcGameTreasureEmptyEvent(); // 00372FD4
    virtual void start(); // 00372F88 v10
    virtual bool calc(); // 00372FB4 v1C
    virtual bool isActorActive(ActorBase* actor); // 00558B84 v2C

    s32 mTimer; // 30
};
