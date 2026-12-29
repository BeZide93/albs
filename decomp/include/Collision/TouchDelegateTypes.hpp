#pragma once

#include "Types.hpp"

// Tells the owner of a collision body who touches it.
// 0x10 bytes, as far as is known
class TouchDelegate
{
public:
    virtual void invoke(s32* actorId, bool isTouching); // 0068BD84 v00

    void* mOwner; // 4
    s32 mFunction[2]; // 8
};
