#pragma once

#include "Types.hpp"

class ContactInfo;
class ShadowLinkSword;

// 0x10 bytes, as far as is known
class ShadowLinkSwordDelegate
{
public:
    ShadowLinkSwordDelegate() {}
    ShadowLinkSwordDelegate(ShadowLinkSword* owner, bool (ShadowLinkSword::*function)(ContactInfo*)) : mOwner(owner) { (bool (ShadowLinkSword::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006860B4 v00

    ShadowLinkSword* mOwner; // 4
    s32 mFunction[2]; // 8
};
