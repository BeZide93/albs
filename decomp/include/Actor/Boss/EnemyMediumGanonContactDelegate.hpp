#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyMediumGanon;

// 0x10 bytes, as far as is known
class EnemyMediumGanonContactDelegate
{
public:
    EnemyMediumGanonContactDelegate() {}
    EnemyMediumGanonContactDelegate(EnemyMediumGanon* owner, bool (EnemyMediumGanon::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyMediumGanon::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685420 v00

    EnemyMediumGanon* mOwner; // 4
    s32 mFunction[2]; // 8
};
