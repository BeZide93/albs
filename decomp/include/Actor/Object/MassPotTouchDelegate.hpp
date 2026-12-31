#pragma once

#include "Types.hpp"

class MassPotUnit;

// 0x10 bytes, as far as is known
class MassPotTouchDelegate
{
public:
    MassPotTouchDelegate() {}
    MassPotTouchDelegate(MassPotUnit* owner, void (MassPotUnit::*function)(s32*, bool)) : mOwner(owner) { (void (MassPotUnit::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C3B4 v00

    MassPotUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
