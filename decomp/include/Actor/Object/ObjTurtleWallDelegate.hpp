#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjTurtleWall;

// 0x10 bytes, as far as is known
class ObjTurtleWallDelegate
{
public:
    ObjTurtleWallDelegate() {}
    ObjTurtleWallDelegate(ObjTurtleWall* owner, bool (ObjTurtleWall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjTurtleWall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006848FC v00

    ObjTurtleWall* mOwner; // 4
    s32 mFunction[2]; // 8
};
