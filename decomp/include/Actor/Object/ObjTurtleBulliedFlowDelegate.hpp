#pragma once

#include "Types.hpp"

class ObjTurtleBullied;

// 0x10 bytes, as far as is known
class ObjTurtleBulliedFlowDelegate
{
public:
    ObjTurtleBulliedFlowDelegate() {}
    ObjTurtleBulliedFlowDelegate(ObjTurtleBullied* owner, bool (ObjTurtleBullied::*function)(s32)) : mOwner(owner) { (bool (ObjTurtleBullied::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 kind); // 0068575C v00

    ObjTurtleBullied* mOwner; // 4
    s32 mFunction[2]; // 8
};
