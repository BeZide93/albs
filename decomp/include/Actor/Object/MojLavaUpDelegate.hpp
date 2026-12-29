#pragma once

#include "Types.hpp"

class ContactInfo;
class MojLavaUp;

// 0x10 bytes, as far as is known
class MojLavaUpDelegate
{
public:
    MojLavaUpDelegate() {}
    MojLavaUpDelegate(MojLavaUp* owner, bool (MojLavaUp::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojLavaUp::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686AC4 v00

    MojLavaUp* mOwner; // 4
    s32 mFunction[2]; // 8
};
