#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyFunguin;

// 0x10 bytes, as far as is known
class EnemyFunguinDelegate
{
public:
    EnemyFunguinDelegate() {}
    EnemyFunguinDelegate(EnemyFunguin* owner, bool (EnemyFunguin::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyFunguin::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683424 v00

    EnemyFunguin* mOwner; // 4
    s32 mFunction[2]; // 8
};
