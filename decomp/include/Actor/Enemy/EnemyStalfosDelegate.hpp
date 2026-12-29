#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyStalfos;

// 0x10 bytes, as far as is known
class EnemyStalfosDelegate
{
public:
    EnemyStalfosDelegate() {}
    EnemyStalfosDelegate(EnemyStalfos* owner, bool (EnemyStalfos::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyStalfos::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683704 v00

    EnemyStalfos* mOwner; // 4
    s32 mFunction[2]; // 8
};
