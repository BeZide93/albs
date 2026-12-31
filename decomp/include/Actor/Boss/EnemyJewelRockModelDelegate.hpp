#pragma once

#include "Types.hpp"

class EnemyJewelRock;

// Changes joints of the model while they are being calculated.
// 0x10 bytes, as far as is known
class EnemyJewelRockModelDelegate
{
public:
    EnemyJewelRockModelDelegate() {}
    EnemyJewelRockModelDelegate(EnemyJewelRock* owner, void (EnemyJewelRock::*function)()) : mOwner(owner) { (void (EnemyJewelRock::*&)())mFunction = function; }
    virtual void invoke(); // 0068A940 v00

    EnemyJewelRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
