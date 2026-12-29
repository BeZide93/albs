#pragma once

#include "Types.hpp"

class MassRockUnit;

// 0x10 bytes, as far as is known
class MassRockTouchDelegate
{
public:
    MassRockTouchDelegate() {}
    MassRockTouchDelegate(MassRockUnit* owner, void (MassRockUnit::*function)(s32*, bool)) : mOwner(owner) { (void (MassRockUnit::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C40C v00

    MassRockUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
