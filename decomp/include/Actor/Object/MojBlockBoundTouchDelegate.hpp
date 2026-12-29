#pragma once

#include "Types.hpp"

class MojBlockBound;

// 0x10 bytes, as far as is known
class MojBlockBoundTouchDelegate
{
public:
    MojBlockBoundTouchDelegate() {}
    MojBlockBoundTouchDelegate(MojBlockBound* owner, void (MojBlockBound::*function)(s32*, bool)) : mOwner(owner) { (void (MojBlockBound::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BEE4 v00

    MojBlockBound* mOwner; // 4
    s32 mFunction[2]; // 8
};
