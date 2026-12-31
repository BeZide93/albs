#pragma once

#include "Types.hpp"

// Ids of actors to look at later, oldest first.
// 0x10 bytes, as far as is known
class ActorIdRingBuffer
{
public:
    s32* mIds; // 0
    s32 mCapacity; // 4
    s32 mFirst; // 8
    s32 mNum; // C
};
