#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemySalamander;

// 0x10 bytes, as far as is known
class EnemySalamanderDelegate
{
public:
    EnemySalamanderDelegate() {}
    EnemySalamanderDelegate(EnemySalamander* owner, bool (EnemySalamander::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemySalamander::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684F74 v00

    EnemySalamander* mOwner; // 4
    s32 mFunction[2]; // 8
};
