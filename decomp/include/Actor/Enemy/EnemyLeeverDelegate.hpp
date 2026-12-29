#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyLeever;

// 0x10 bytes, as far as is known
class EnemyLeeverDelegate
{
public:
    EnemyLeeverDelegate() {}
    EnemyLeeverDelegate(EnemyLeever* owner, bool (EnemyLeever::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyLeever::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682DAC v00

    EnemyLeever* mOwner; // 4
    s32 mFunction[2]; // 8
};
