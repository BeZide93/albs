#pragma once

#include "Types.hpp"

class BossEvent;

// 0x10 bytes, as far as is known
class BossEventDelegate
{
public:
    BossEventDelegate() {}
    BossEventDelegate(BossEvent* owner, void (BossEvent::*function)()) : mOwner(owner) { (void (BossEvent::*&)())mFunction = function; }
    virtual void invoke(); // 0068AB70 v00

    BossEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
