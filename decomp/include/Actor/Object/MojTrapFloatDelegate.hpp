#pragma once

#include "Types.hpp"

class ContactInfo;
class MojTrapFloat;

// 0x10 bytes, as far as is known
class MojTrapFloatDelegate
{
public:
    MojTrapFloatDelegate() {}
    MojTrapFloatDelegate(MojTrapFloat* owner, bool (MojTrapFloat::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojTrapFloat::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683A9C v00

    MojTrapFloat* mOwner; // 4
    s32 mFunction[2]; // 8
};
