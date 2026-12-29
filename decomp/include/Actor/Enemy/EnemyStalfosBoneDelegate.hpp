#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyStalfosBone;

// 0x10 bytes, as far as is known
class EnemyStalfosBoneDelegate
{
public:
    EnemyStalfosBoneDelegate() {}
    EnemyStalfosBoneDelegate(EnemyStalfosBone* owner, bool (EnemyStalfosBone::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyStalfosBone::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068547C v00

    EnemyStalfosBone* mOwner; // 4
    s32 mFunction[2]; // 8
};
