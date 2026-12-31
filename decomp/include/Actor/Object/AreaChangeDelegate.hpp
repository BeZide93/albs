#pragma once

#include "Types.hpp"

class Actor;

// Asked by an area before it takes the player elsewhere; true keeps the player here.
// 0x10 bytes, as far as is known
class AreaChangeDelegate
{
public:
    virtual bool invoke(Actor* area); // 00682F78 v00

    void* mOwner; // 4
    s32 mFunction[2]; // 8
};
