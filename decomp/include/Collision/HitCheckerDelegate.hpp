#pragma once

#include "Types.hpp"

class ContactInfo;
class HitChecker;

// 0x10 bytes, as far as is known
class HitCheckerDelegate
{
public:
    HitCheckerDelegate() {}
    HitCheckerDelegate(HitChecker* owner, bool (HitChecker::*function)(ContactInfo*)) : mOwner(owner) { (bool (HitChecker::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00687198 v00

    HitChecker* mOwner; // 4
    s32 mFunction[2]; // 8
};
