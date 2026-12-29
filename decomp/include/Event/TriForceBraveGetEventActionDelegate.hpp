#pragma once

#include "Types.hpp"

class TriForceBraveGetEvent;

// 0x10 bytes, as far as is known
class TriForceBraveGetEventActionDelegate
{
public:
    TriForceBraveGetEventActionDelegate() {}
    TriForceBraveGetEventActionDelegate(TriForceBraveGetEvent* owner, bool (TriForceBraveGetEvent::*function)(s32)) : mOwner(owner) { (bool (TriForceBraveGetEvent::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 kind); // 00685534 v00

    TriForceBraveGetEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
