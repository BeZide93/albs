#pragma once

#include "Types.hpp"

class ContactInfo;
class ShadowLinkAI;

// 0x10 bytes, as far as is known
class ShadowLinkAIDelegate
{
public:
    ShadowLinkAIDelegate() {}
    ShadowLinkAIDelegate(ShadowLinkAI* owner, bool (ShadowLinkAI::*function)(ContactInfo*)) : mOwner(owner) { (bool (ShadowLinkAI::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686280 v00

    ShadowLinkAI* mOwner; // 4
    s32 mFunction[2]; // 8
};
