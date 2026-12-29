#pragma once

#include "Types.hpp"

class CatchInsectEvent;

// 0x10 bytes, as far as is known
class CatchInsectEventActionDelegate
{
public:
    CatchInsectEventActionDelegate() {}
    CatchInsectEventActionDelegate(CatchInsectEvent* owner, bool (CatchInsectEvent::*function)(s32)) : mOwner(owner) { (bool (CatchInsectEvent::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 kind); // 006854D8 v00

    CatchInsectEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
