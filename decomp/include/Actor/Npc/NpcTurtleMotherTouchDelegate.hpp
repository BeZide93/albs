#pragma once

#include "Types.hpp"

class NpcTurtleMother;

// 0x10 bytes, as far as is known
class NpcTurtleMotherTouchDelegate
{
public:
    NpcTurtleMotherTouchDelegate() {}
    NpcTurtleMotherTouchDelegate(NpcTurtleMother* owner, void (NpcTurtleMother::*function)(s32*, bool)) : mOwner(owner) { (void (NpcTurtleMother::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C044 v00

    NpcTurtleMother* mOwner; // 4
    s32 mFunction[2]; // 8
};
