#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBubble;

// 0x10 bytes, as far as is known
class EnemyBubbleDelegate
{
public:
    EnemyBubbleDelegate() {}
    EnemyBubbleDelegate(EnemyBubble* owner, bool (EnemyBubble::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBubble::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682CF4 v00

    EnemyBubble* mOwner; // 4
    s32 mFunction[2]; // 8
};
