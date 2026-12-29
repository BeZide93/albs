#pragma once

#include "Types.hpp"

class EnemyTogegoma;

// 0x10 bytes, as far as is known
class EnemyTogegomaTouchDelegate
{
public:
    EnemyTogegomaTouchDelegate() {}
    EnemyTogegomaTouchDelegate(EnemyTogegoma* owner, void (EnemyTogegoma::*function)(s32*, bool)) : mOwner(owner) { (void (EnemyTogegoma::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BE8C v00

    EnemyTogegoma* mOwner; // 4
    s32 mFunction[2]; // 8
};
