#pragma once

#include "Types.hpp"

class ContactInfo;
class MojLiftIce;

// 0x10 bytes, as far as is known
class MojLiftIceDelegate
{
public:
    MojLiftIceDelegate() {}
    MojLiftIceDelegate(MojLiftIce* owner, bool (MojLiftIce::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojLiftIce::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682A14 v00

    MojLiftIce* mOwner; // 4
    s32 mFunction[2]; // 8
};
