#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyShadowLink;

// 0x10 bytes, as far as is known
class EnemyShadowLinkDelegate
{
public:
    EnemyShadowLinkDelegate() {}
    EnemyShadowLinkDelegate(EnemyShadowLink* owner, bool (EnemyShadowLink::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyShadowLink::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684FD0 v00

    EnemyShadowLink* mOwner; // 4
    s32 mFunction[2]; // 8
};
