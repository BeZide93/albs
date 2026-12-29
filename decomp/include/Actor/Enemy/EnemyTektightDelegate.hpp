#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyTektight;

// 0x10 bytes, as far as is known
class EnemyTektightDelegate
{
public:
    EnemyTektightDelegate() {}
    EnemyTektightDelegate(EnemyTektight* owner, bool (EnemyTektight::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyTektight::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068433C v00

    EnemyTektight* mOwner; // 4
    s32 mFunction[2]; // 8
};
