#pragma once

#include "System/Container.hpp"

class Drawable;

// 0x10 bytes, as far as is known
class DrawableListNode
{
public:
    DrawableListNode(); // 00273AA4

    sead::ListNode mNode; // 0
    Drawable* mDrawable; // 8
    void* mList; // C
};
