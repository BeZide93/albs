#pragma once

#include "Types.hpp"

class EnemyDeguRock;

// 0x10 bytes, as far as is known
class EnemyDeguRockModelDelegate
{
public:
    EnemyDeguRockModelDelegate() {}
    EnemyDeguRockModelDelegate(EnemyDeguRock* owner, void (EnemyDeguRock::*function)()) : mOwner(owner) { (void (EnemyDeguRock::*&)())mFunction = function; }
    virtual void invoke(); // 0068A800 v00

    EnemyDeguRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
