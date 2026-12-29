#pragma once

#include "Types.hpp"

class ContactInfo;
class MojWindBase;

// 0x10 bytes, as far as is known
class MojWindDelegate
{
public:
    MojWindDelegate() {}
    MojWindDelegate(MojWindBase* owner, bool (MojWindBase::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojWindBase::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682EC0 v00

    MojWindBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
