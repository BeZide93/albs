#pragma once

#include "Types.hpp"

class MassGrassUnit;

// 0x10 bytes, as far as is known
class MassGrassTouchDelegate
{
public:
    MassGrassTouchDelegate() {}
    MassGrassTouchDelegate(MassGrassUnit* owner, void (MassGrassUnit::*function)(s32*, bool)) : mOwner(owner) { (void (MassGrassUnit::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C35C v00

    MassGrassUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
