#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyHockBockBullet;

// 0x10 bytes, as far as is known
class EnemyHockBockBulletDelegate
{
public:
    EnemyHockBockBulletDelegate() {}
    EnemyHockBockBulletDelegate(EnemyHockBockBullet* owner, bool (EnemyHockBockBullet::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyHockBockBullet::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685EE8 v00

    EnemyHockBockBullet* mOwner; // 4
    s32 mFunction[2]; // 8
};
