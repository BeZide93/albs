#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyBigIceGimos;

// 0x10 bytes, as far as is known
class EnemyBigIceGimosDelegate
{
public:
    EnemyBigIceGimosDelegate() {}
    EnemyBigIceGimosDelegate(EnemyBigIceGimos* owner, bool (EnemyBigIceGimos::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyBigIceGimos::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685368 v00

    EnemyBigIceGimos* mOwner; // 4
    s32 mFunction[2]; // 8
};
