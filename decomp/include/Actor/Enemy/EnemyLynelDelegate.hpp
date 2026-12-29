#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyLynel;

// 0x10 bytes, as far as is known
class EnemyLynelDelegate
{
public:
    EnemyLynelDelegate() {}
    EnemyLynelDelegate(EnemyLynel* owner, bool (EnemyLynel::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyLynel::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682848 v00

    EnemyLynel* mOwner; // 4
    s32 mFunction[2]; // 8
};
