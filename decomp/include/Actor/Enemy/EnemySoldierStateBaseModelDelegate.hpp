#pragma once

#include "Types.hpp"

class EnemySoldierStateBase;

// 0x10 bytes, as far as is known
class EnemySoldierStateBaseModelDelegate
{
public:
    EnemySoldierStateBaseModelDelegate() {}
    EnemySoldierStateBaseModelDelegate(EnemySoldierStateBase* owner, void (EnemySoldierStateBase::*function)()) : mOwner(owner) { (void (EnemySoldierStateBase::*&)())mFunction = function; }
    virtual void invoke(); // 0068ACB0 v00

    EnemySoldierStateBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
