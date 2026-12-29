#pragma once

#include "Types.hpp"

class EnemyShooterStateBase;

// 0x10 bytes, as far as is known
class EnemyShooterStateBaseModelDelegate
{
public:
    EnemyShooterStateBaseModelDelegate() {}
    EnemyShooterStateBaseModelDelegate(EnemyShooterStateBase* owner, void (EnemyShooterStateBase::*function)()) : mOwner(owner) { (void (EnemyShooterStateBase::*&)())mFunction = function; }
    virtual void invoke(); // 0068AC60 v00

    EnemyShooterStateBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
