#pragma once

#include "Types.hpp"

class MojLiftIce;

// 0x10 bytes, as far as is known
class MojLiftIceTouchDelegate
{
public:
    MojLiftIceTouchDelegate() {}
    MojLiftIceTouchDelegate(MojLiftIce* owner, void (MojLiftIce::*function)(s32*, bool)) : mOwner(owner) { (void (MojLiftIce::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BC7C v00

    MojLiftIce* mOwner; // 4
    s32 mFunction[2]; // 8
};
