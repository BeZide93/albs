#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjBlackShueyesBall;

// 0x10 bytes, as far as is known
class ObjBlackShueyesBallDelegate
{
public:
    ObjBlackShueyesBallDelegate() {}
    ObjBlackShueyesBallDelegate(ObjBlackShueyesBall* owner, bool (ObjBlackShueyesBall::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjBlackShueyesBall::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685F44 v00

    ObjBlackShueyesBall* mOwner; // 4
    s32 mFunction[2]; // 8
};
