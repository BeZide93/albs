#pragma once

#include "Types.hpp"

class ContactInfo;
class LineHitFinder;

// 0x10 bytes, as far as is known
class LineHitDelegate
{
public:
    LineHitDelegate() {}
    LineHitDelegate(LineHitFinder* owner, bool (LineHitFinder::*function)(ContactInfo*)) : mOwner(owner) { (bool (LineHitFinder::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006853C4 v00

    LineHitFinder* mOwner; // 4
    s32 mFunction[2]; // 8
};
