#pragma once

#include "Types.hpp"

class ObjTurtleTurn;

// 0x10 bytes, as far as is known
class ObjTurtleTurnStartDelegate
{
public:
    ObjTurtleTurnStartDelegate() {}
    ObjTurtleTurnStartDelegate(ObjTurtleTurn* owner, void (ObjTurtleTurn::*function)()) : mOwner(owner) { (void (ObjTurtleTurn::*&)())mFunction = function; }
    virtual void invoke(); // 0068A850 v00

    ObjTurtleTurn* mOwner; // 4
    s32 mFunction[2]; // 8
};
