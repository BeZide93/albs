#pragma once

#include "Types.hpp"

class ObjMagicBottle;

// 0x10 bytes, as far as is known
class ObjMagicBottleDelegate
{
public:
    ObjMagicBottleDelegate(ObjMagicBottle* owner, void (ObjMagicBottle::*function)()) : mOwner(owner) { (void (ObjMagicBottle::*&)())mFunction = function; }
    ObjMagicBottleDelegate() {}
    virtual void invoke(); // 0068A990 v00

    ObjMagicBottle* mOwner; // 4
    s32 mFunction[2]; // 8
};
