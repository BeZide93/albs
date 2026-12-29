#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjMediumGanonBall;

// 0x10 bytes, as far as is known
class ObjMediumGanonBallDelegate
{
public:
    ObjMediumGanonBallDelegate() {}
    ObjMediumGanonBallDelegate(ObjMediumGanonBall* owner, bool (ObjMediumGanonBall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjMediumGanonBall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685DD4 v00

    ObjMediumGanonBall* mOwner; // 4
    s32 mFunction[2]; // 8
};
