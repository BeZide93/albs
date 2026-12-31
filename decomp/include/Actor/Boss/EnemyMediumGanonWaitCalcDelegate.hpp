#pragma once

#include "Types.hpp"

class EnemyMediumGanonWait;
class Event;

// 0x10 bytes, as far as is known
class EnemyMediumGanonWaitCalcDelegate
{
public:
    EnemyMediumGanonWaitCalcDelegate() {}
    EnemyMediumGanonWaitCalcDelegate(EnemyMediumGanonWait* owner, void (EnemyMediumGanonWait::*function)(Event*)) : mOwner(owner) { (void (EnemyMediumGanonWait::*&)(Event*))mFunction = function; }
    virtual void invoke(Event* event); // 0068B81C v00

    EnemyMediumGanonWait* mOwner; // 4
    s32 mFunction[2]; // 8
};
