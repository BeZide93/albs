#pragma once

#include "Types.hpp"

class ContactInfo;
class DemoPainting;

// 0x10 bytes, as far as is known
class DemoPaintingDelegate
{
public:
    DemoPaintingDelegate() {}
    DemoPaintingDelegate(DemoPainting* owner, bool (DemoPainting::*function)(ContactInfo*)) : mOwner(owner) { (bool (DemoPainting::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683F48 v00

    DemoPainting* mOwner; // 4
    s32 mFunction[2]; // 8
};
