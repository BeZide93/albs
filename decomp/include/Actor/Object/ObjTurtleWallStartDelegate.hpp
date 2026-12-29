#pragma once

#include "Types.hpp"

class ObjTurtleWall;

// 0x10 bytes, as far as is known
class ObjTurtleWallStartDelegate
{
public:
    ObjTurtleWallStartDelegate() {}
    ObjTurtleWallStartDelegate(ObjTurtleWall* owner, void (ObjTurtleWall::*function)()) : mOwner(owner) { (void (ObjTurtleWall::*&)())mFunction = function; }
    virtual void invoke(); // 0068A8A0 v00

    ObjTurtleWall* mOwner; // 4
    s32 mFunction[2]; // 8
};
