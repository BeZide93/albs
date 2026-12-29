#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyKodongo;

// 0x10 bytes, as far as is known
class EnemyKodongoDelegate
{
public:
    EnemyKodongoDelegate() {}
    EnemyKodongoDelegate(EnemyKodongo* owner, bool (EnemyKodongo::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyKodongo::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006834DC v00

    EnemyKodongo* mOwner; // 4
    s32 mFunction[2]; // 8
};
