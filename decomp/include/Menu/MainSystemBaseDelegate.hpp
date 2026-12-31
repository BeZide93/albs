#pragma once

#include "Types.hpp"

class MainSystemBase;

// 0x10 bytes, as far as is known
class MainSystemBaseDelegate
{
public:
    MainSystemBaseDelegate() {}
    MainSystemBaseDelegate(MainSystemBase* owner, void (MainSystemBase::*function)()) : mOwner(owner) { (void (MainSystemBase::*&)())mFunction = function; }
    virtual void invoke(); // 0068ADA0 v00

    MainSystemBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
