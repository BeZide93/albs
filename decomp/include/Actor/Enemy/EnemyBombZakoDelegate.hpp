#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBombZako;

// 0x10 bytes, as far as is known
class EnemyBombZakoDelegate
{
public:
    EnemyBombZakoDelegate() {}
    EnemyBombZakoDelegate(EnemyBombZako* owner, bool (EnemyBombZako::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBombZako::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684000 v00

    EnemyBombZako* mOwner; // 4
    s32 mFunction[2]; // 8
};
