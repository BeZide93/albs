#pragma once

#include "Types.hpp"

class ObjTurtleTurn;

// 0x10 bytes, as far as is known
class ObjTurtleTurnFlowDelegate
{
public:
    ObjTurtleTurnFlowDelegate() {}
    ObjTurtleTurnFlowDelegate(ObjTurtleTurn* owner, bool (ObjTurtleTurn::*function)(s32)) : mOwner(owner) { (bool (ObjTurtleTurn::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 kind); // 006848A0 v00

    ObjTurtleTurn* mOwner; // 4
    s32 mFunction[2]; // 8
};
