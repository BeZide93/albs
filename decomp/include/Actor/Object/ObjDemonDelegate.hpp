#pragma once

#include "Types.hpp"

class ObjDemonBase;

// 0x10 bytes, as far as is known
class ObjDemonDelegate
{
public:
    ObjDemonDelegate() {}
    ObjDemonDelegate(ObjDemonBase* owner, void (ObjDemonBase::*function)()) : mOwner(owner) { (void (ObjDemonBase::*&)())mFunction = function; }
    virtual void invoke(); // 0068A710 v00

    ObjDemonBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
