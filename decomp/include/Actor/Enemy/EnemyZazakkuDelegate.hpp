#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyZazakku;

// 0x10 bytes, as far as is known
class EnemyZazakkuDelegate
{
public:
    EnemyZazakkuDelegate() {}
    EnemyZazakkuDelegate(EnemyZazakku* owner, bool (EnemyZazakku::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyZazakku::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683760 v00

    EnemyZazakku* mOwner; // 4
    s32 mFunction[2]; // 8
};
