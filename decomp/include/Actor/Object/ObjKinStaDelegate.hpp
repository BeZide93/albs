#pragma once

#include "Types.hpp"

class ObjKinSta;

// 0x10 bytes, as far as is known
class ObjKinStaDelegate
{
public:
    ObjKinStaDelegate() {}
    ObjKinStaDelegate(ObjKinSta* owner, void (ObjKinSta::*function)()) : mOwner(owner) { (void (ObjKinSta::*&)())mFunction = function; }
    virtual void invoke(); // 0068AD50 v00

    ObjKinSta* mOwner; // 4
    s32 mFunction[2]; // 8
};
