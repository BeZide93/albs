#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyHipLoop;

// 0x10 bytes, as far as is known
class EnemyHipLoopDelegate
{
public:
    EnemyHipLoopDelegate() {}
    EnemyHipLoopDelegate(EnemyHipLoop* owner, bool (EnemyHipLoop::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyHipLoop::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683480 v00

    EnemyHipLoop* mOwner; // 4
    s32 mFunction[2]; // 8
};
