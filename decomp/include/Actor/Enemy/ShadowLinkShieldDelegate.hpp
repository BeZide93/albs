#pragma once

#include "Types.hpp"

class ContactInfo;
class ShadowLinkShield;

// 0x10 bytes, as far as is known
class ShadowLinkShieldDelegate
{
public:
    ShadowLinkShieldDelegate() {}
    ShadowLinkShieldDelegate(ShadowLinkShield* owner, bool (ShadowLinkShield::*function)(ContactInfo*)) : mOwner(owner) { (bool (ShadowLinkShield::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686338 v00

    ShadowLinkShield* mOwner; // 4
    s32 mFunction[2]; // 8
};
