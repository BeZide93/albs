#pragma once

#include "Types.hpp"

class EnemyDeguRock;

// Its function does nothing, and nobody calls it.
// 0x10 bytes, as far as is known
class EnemyDeguRockEmptyDelegate
{
public:
    EnemyDeguRockEmptyDelegate() {}
    EnemyDeguRockEmptyDelegate(EnemyDeguRock* owner, void (EnemyDeguRock::*function)(s32)) : mOwner(owner) { (void (EnemyDeguRock::*&)(s32))mFunction = function; }
    virtual void invoke(s32 a1); // 0068B504 v00

    EnemyDeguRock* mOwner; // 4
    s32 mFunction[2]; // 8
};
