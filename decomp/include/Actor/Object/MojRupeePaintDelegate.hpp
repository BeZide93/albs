#pragma once

#include "Types.hpp"

class ContactInfo;
class MojRupeePaint;

// 0x10 bytes, as far as is known
class MojRupeePaintDelegate
{
public:
    MojRupeePaintDelegate() {}
    MojRupeePaintDelegate(MojRupeePaint* owner, bool (MojRupeePaint::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojRupeePaint::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006846D4 v00

    MojRupeePaint* mOwner; // 4
    s32 mFunction[2]; // 8
};
