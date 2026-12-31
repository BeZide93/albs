#pragma once

#include "Types.hpp"

class ObjKeySmall;

// 0x10 bytes, as far as is known
class ObjKeySmallGetDelegate
{
public:
    ObjKeySmallGetDelegate() {}
    ObjKeySmallGetDelegate(ObjKeySmall* owner, void (ObjKeySmall::*function)()) : mOwner(owner) { (void (ObjKeySmall::*&)())mFunction = function; }
    virtual void invoke(); // 0068A6C0 v00

    ObjKeySmall* mOwner; // 4
    s32 mFunction[2]; // 8
};
