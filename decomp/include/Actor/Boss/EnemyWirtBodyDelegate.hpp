#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyWirtBody;

// 0x10 bytes, as far as is known
class EnemyWirtBodyDelegate
{
public:
    EnemyWirtBodyDelegate() {}
    EnemyWirtBodyDelegate(EnemyWirtBody* owner, bool (EnemyWirtBody::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyWirtBody::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006843F4 v00

    EnemyWirtBody* mOwner; // 4
    s32 mFunction[2]; // 8
};
