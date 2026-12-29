#pragma once

#include "Types.hpp"

class MojHeart;

// 0x10 bytes, as far as is known
class MojHeartDelegate
{
public:
    MojHeartDelegate() {}
    MojHeartDelegate(MojHeart* owner, void (MojHeart::*function)()) : mOwner(owner) { (void (MojHeart::*&)())mFunction = function; }
    virtual void invoke(); // 0068AB20 v00

    MojHeart* mOwner; // 4
    s32 mFunction[2]; // 8
};
