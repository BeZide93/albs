#pragma once

#include "Types.hpp"

class MojBeltConveyor;

// 0x10 bytes, as far as is known
class MojBeltConveyorTouchDelegate
{
public:
    MojBeltConveyorTouchDelegate() {}
    MojBeltConveyorTouchDelegate(MojBeltConveyor* owner, void (MojBeltConveyor::*function)(s32*, bool)) : mOwner(owner) { (void (MojBeltConveyor::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BFEC v00

    MojBeltConveyor* mOwner; // 4
    s32 mFunction[2]; // 8
};
