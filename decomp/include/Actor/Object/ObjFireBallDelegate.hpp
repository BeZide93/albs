#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjFireBall;

// 0x10 bytes, as far as is known
class ObjFireBallDelegate
{
public:
    ObjFireBallDelegate() {}
    ObjFireBallDelegate(ObjFireBall* owner, bool (ObjFireBall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjFireBall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068308C v00

    ObjFireBall* mOwner; // 4
    s32 mFunction[2]; // 8
};
