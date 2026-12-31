#pragma once

#include "Types.hpp"

class RupeeBase;

// 0x10 bytes, as far as is known
class RupeeDelegate
{
public:
    RupeeDelegate() {}
    RupeeDelegate(RupeeBase* owner, void (RupeeBase::*function)()) : mOwner(owner) { (void (RupeeBase::*&)())mFunction = function; }
    virtual void invoke(); // 0068A760 v00

    RupeeBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
