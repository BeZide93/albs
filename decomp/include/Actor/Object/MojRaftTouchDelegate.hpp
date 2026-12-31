#pragma once

#include "Types.hpp"

class MojRaft;

// 0x10 bytes, as far as is known
class MojRaftTouchDelegate
{
public:
    MojRaftTouchDelegate() {}
    MojRaftTouchDelegate(MojRaft* owner, void (MojRaft::*function)(s32*, bool)) : mOwner(owner) { (void (MojRaft::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C1A4 v00

    MojRaft* mOwner; // 4
    s32 mFunction[2]; // 8
};
