#pragma once

#include "Types.hpp"

class Actor;

// Picks the actors of one kind.
// 0x8 bytes, as far as is known
class ActorIdFilter
{
public:
    virtual bool matches(Actor* actor); // 0037C550 v00

    s32 mActorId; // 4
};
