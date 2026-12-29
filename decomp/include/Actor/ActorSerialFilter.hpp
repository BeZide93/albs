#pragma once

#include "Types.hpp"

class ActorBase;

// Picks the actor that has a serial number already, so that a new actor doesn't get the same.
// 0x8 bytes, as far as is known
class ActorSerialFilter
{
public:
    virtual bool matches(ActorBase* actor); // 003AF224 v00

    s32 mSerial; // 4
};
