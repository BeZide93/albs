#pragma once

#include "Types.hpp"

class ObjTurtleWall;

// 0x10 bytes, as far as is known
class ObjTurtleWallFlowDelegate
{
public:
    ObjTurtleWallFlowDelegate() {}
    ObjTurtleWallFlowDelegate(ObjTurtleWall* owner, bool (ObjTurtleWall::*function)(s32)) : mOwner(owner) { (bool (ObjTurtleWall::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 kind); // 00684958 v00

    ObjTurtleWall* mOwner; // 4
    s32 mFunction[2]; // 8
};
