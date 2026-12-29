#pragma once

#include "Types.hpp"

class EnemyIceBubble;

// 0x10 bytes, as far as is known
class EnemyIceBubbleModelDelegate
{
public:
    EnemyIceBubbleModelDelegate() {}
    EnemyIceBubbleModelDelegate(EnemyIceBubble* owner, void (EnemyIceBubble::*function)()) : mOwner(owner) { (void (EnemyIceBubble::*&)())mFunction = function; }
    virtual void invoke(); // 0068A8F0 v00

    EnemyIceBubble* mOwner; // 4
    s32 mFunction[2]; // 8
};
