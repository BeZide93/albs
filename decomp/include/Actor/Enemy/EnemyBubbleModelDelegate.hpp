#pragma once

#include "Types.hpp"

class EnemyBubble;

// 0x10 bytes, as far as is known
class EnemyBubbleModelDelegate
{
public:
    EnemyBubbleModelDelegate() {}
    EnemyBubbleModelDelegate(EnemyBubble* owner, void (EnemyBubble::*function)()) : mOwner(owner) { (void (EnemyBubble::*&)())mFunction = function; }
    virtual void invoke(); // 0068A5F4 v00

    EnemyBubble* mOwner; // 4
    s32 mFunction[2]; // 8
};
