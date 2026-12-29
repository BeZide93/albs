#pragma once

#include "Types.hpp"

class ObjTurtleBullied;

// 0x10 bytes, as far as is known
class ObjTurtleBulliedStartDelegate
{
public:
    ObjTurtleBulliedStartDelegate() {}
    ObjTurtleBulliedStartDelegate(ObjTurtleBullied* owner, void (ObjTurtleBullied::*function)()) : mOwner(owner) { (void (ObjTurtleBullied::*&)())mFunction = function; }
    virtual void invoke(); // 0068AA80 v00

    ObjTurtleBullied* mOwner; // 4
    s32 mFunction[2]; // 8
};
