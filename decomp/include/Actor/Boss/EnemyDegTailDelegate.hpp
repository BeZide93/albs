#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyDegTail;

// 0x10 bytes, as far as is known
class EnemyDegTailDelegate
{
public:
    EnemyDegTailDelegate() {}
    EnemyDegTailDelegate(EnemyDegTail* owner, bool (EnemyDegTail::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyDegTail::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068336C v00

    EnemyDegTail* mOwner; // 4
    s32 mFunction[2]; // 8
};
