#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyStal;

// 0x10 bytes, as far as is known
class EnemyStalDelegate
{
public:
    EnemyStalDelegate() {}
    EnemyStalDelegate(EnemyStal* owner, bool (EnemyStal::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyStal::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686954 v00

    EnemyStal* mOwner; // 4
    s32 mFunction[2]; // 8
};
