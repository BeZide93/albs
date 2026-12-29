#pragma once

#include "Types.hpp"

class ContactInfo;
class Kokko;

// 0x10 bytes, as far as is known
class KokkoContactDelegate
{
public:
    KokkoContactDelegate() {}
    KokkoContactDelegate(Kokko* owner, bool (Kokko::*function)(ContactInfo*)) : mOwner(owner) { (bool (Kokko::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683C0C v00

    Kokko* mOwner; // 4
    s32 mFunction[2]; // 8
};
