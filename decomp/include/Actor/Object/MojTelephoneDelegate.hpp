#pragma once

#include "Types.hpp"

class ContactInfo;
class MojTelephone;

// 0x10 bytes, as far as is known
class MojTelephoneDelegate
{
public:
    MojTelephoneDelegate() {}
    MojTelephoneDelegate(MojTelephone* owner, bool (MojTelephone::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojTelephone::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683A40 v00

    MojTelephone* mOwner; // 4
    s32 mFunction[2]; // 8
};
