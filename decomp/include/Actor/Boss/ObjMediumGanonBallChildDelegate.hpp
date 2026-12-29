#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjMediumGanonBallChild;

// 0x10 bytes, as far as is known
class ObjMediumGanonBallChildDelegate
{
public:
    ObjMediumGanonBallChildDelegate() {}
    ObjMediumGanonBallChildDelegate(ObjMediumGanonBallChild* owner, bool (ObjMediumGanonBallChild::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjMediumGanonBallChild::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068644C v00

    ObjMediumGanonBallChild* mOwner; // 4
    s32 mFunction[2]; // 8
};
