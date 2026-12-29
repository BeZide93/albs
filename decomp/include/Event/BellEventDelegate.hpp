#pragma once

#include "Types.hpp"

class BellEvent;

// 0x10 bytes, as far as is known
class BellEventDelegate
{
public:
    BellEventDelegate() {}
    BellEventDelegate(BellEvent* owner, bool (BellEvent::*function)(s32)) : mOwner(owner) { (bool (BellEvent::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 kind); // 00684450 v00

    BellEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
