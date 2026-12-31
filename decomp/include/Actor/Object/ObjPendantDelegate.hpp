#pragma once

#include "Types.hpp"

class ObjPendant;

// 0x10 bytes, as far as is known
class ObjPendantDelegate
{
public:
    ObjPendantDelegate() {}
    ObjPendantDelegate(ObjPendant* owner, void (ObjPendant::*function)()) : mOwner(owner) { (void (ObjPendant::*&)())mFunction = function; }
    virtual void invoke(); // 0068A5A4 v00

    ObjPendant* mOwner; // 4
    s32 mFunction[2]; // 8
};
