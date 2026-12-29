#pragma once

#include "Types.hpp"

class ContactInfo;
class ShadowLinkInsectNet;

// 0x10 bytes, as far as is known
class ShadowLinkInsectNetDelegate
{
public:
    ShadowLinkInsectNetDelegate() {}
    ShadowLinkInsectNetDelegate(ShadowLinkInsectNet* owner, bool (ShadowLinkInsectNet::*function)(ContactInfo*)) : mOwner(owner) { (bool (ShadowLinkInsectNet::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006862DC v00

    ShadowLinkInsectNet* mOwner; // 4
    s32 mFunction[2]; // 8
};
