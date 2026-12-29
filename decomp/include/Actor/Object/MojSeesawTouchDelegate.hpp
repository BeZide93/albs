#pragma once

#include "Types.hpp"

class MojSeesaw;

// 0x10 bytes, as far as is known
class MojSeesawTouchDelegate
{
public:
    MojSeesawTouchDelegate() {}
    MojSeesawTouchDelegate(MojSeesaw* owner, void (MojSeesaw::*function)(s32*, bool)) : mOwner(owner) { (void (MojSeesaw::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C254 v00

    MojSeesaw* mOwner; // 4
    s32 mFunction[2]; // 8
};
