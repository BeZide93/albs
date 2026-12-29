#pragma once

#include "Types.hpp"

class BossEvent;
class Event;

// 0x10 bytes, as far as is known
class BossEventCalcDelegate
{
public:
    BossEventCalcDelegate() {}
    BossEventCalcDelegate(BossEvent* owner, void (BossEvent::*function)(Event*)) : mOwner(owner) { (void (BossEvent::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B7C4 v00

    BossEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
