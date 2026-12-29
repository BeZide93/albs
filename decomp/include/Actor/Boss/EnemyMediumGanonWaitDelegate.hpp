#pragma once

#include "Types.hpp"

class EnemyMediumGanonWait;

// 0x10 bytes, as far as is known
class EnemyMediumGanonWaitDelegate
{
public:
    EnemyMediumGanonWaitDelegate() {}
    EnemyMediumGanonWaitDelegate(EnemyMediumGanonWait* owner, void (EnemyMediumGanonWait::*function)()) : mOwner(owner) { (void (EnemyMediumGanonWait::*&)())mFunction = function; }
    virtual void invoke(); // 0068ABC0 v00

    EnemyMediumGanonWait* mOwner; // 4
    s32 mFunction[2]; // 8
};
