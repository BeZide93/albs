#pragma once

#include "Types.hpp"

class EnemyEyegore;

// 0x10 bytes, as far as is known
class EnemyEyegoreTouchDelegate
{
public:
    EnemyEyegoreTouchDelegate() {}
    EnemyEyegoreTouchDelegate(EnemyEyegore* owner, void (EnemyEyegore::*function)(s32*, bool)) : mOwner(owner) { (void (EnemyEyegore::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BD2C v00

    EnemyEyegore* mOwner; // 4
    s32 mFunction[2]; // 8
};
