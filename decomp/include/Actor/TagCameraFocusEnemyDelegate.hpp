#pragma once

#include "Types.hpp"

class TagCameraFocusEnemy;

// 0x10 bytes, as far as is known
class TagCameraFocusEnemyDelegate
{
public:
    TagCameraFocusEnemyDelegate() {}
    TagCameraFocusEnemyDelegate(TagCameraFocusEnemy* owner, void (TagCameraFocusEnemy::*function)()) : mOwner(owner) { (void (TagCameraFocusEnemy::*&)())mFunction = function; }
    virtual void invoke(); // 0068AC10 v00

    TagCameraFocusEnemy* mOwner; // 4
    s32 mFunction[2]; // 8
};
