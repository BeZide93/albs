#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBlackShueyes;

// 0x10 bytes, as far as is known
class EnemyBlackShueyesDelegate
{
public:
    EnemyBlackShueyesDelegate() {}
    EnemyBlackShueyesDelegate(EnemyBlackShueyes* owner, bool (EnemyBlackShueyes::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBlackShueyes::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685870 v00

    EnemyBlackShueyes* mOwner; // 4
    s32 mFunction[2]; // 8
};
