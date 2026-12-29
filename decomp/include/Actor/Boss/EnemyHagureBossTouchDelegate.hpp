#pragma once

#include "Types.hpp"

class EnemyHagureBoss;

// 0x10 bytes, as far as is known
class EnemyHagureBossTouchDelegate
{
public:
    EnemyHagureBossTouchDelegate() {}
    EnemyHagureBossTouchDelegate(EnemyHagureBoss* owner, void (EnemyHagureBoss::*function)(s32*, bool)) : mOwner(owner) { (void (EnemyHagureBoss::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BF94 v00

    EnemyHagureBoss* mOwner; // 4
    s32 mFunction[2]; // 8
};
