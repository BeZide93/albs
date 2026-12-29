#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyIceBubble;

// 0x10 bytes, as far as is known
class EnemyIceBubbleDelegate
{
public:
    EnemyIceBubbleDelegate() {}
    EnemyIceBubbleDelegate(EnemyIceBubble* owner, bool (EnemyIceBubble::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyIceBubble::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684A10 v00

    EnemyIceBubble* mOwner; // 4
    s32 mFunction[2]; // 8
};
