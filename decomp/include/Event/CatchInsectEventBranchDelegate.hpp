#pragma once

#include "Types.hpp"

class CatchInsectEvent;

// 0x10 bytes, as far as is known
class CatchInsectEventBranchDelegate
{
public:
    CatchInsectEventBranchDelegate() {}
    CatchInsectEventBranchDelegate(CatchInsectEvent* owner, s32 (CatchInsectEvent::*function)(s32, s32)) : mOwner(owner) { (s32 (CatchInsectEvent::*&)(s32, s32))mFunction = function; }
    virtual s32 invoke(s32 branchNum, s32 branch); // 00687308 v00

    CatchInsectEvent* mOwner; // 4
    s32 mFunction[2]; // 8
};
