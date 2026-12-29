#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Types.hpp"

class GameTextBox;

// One area on a KMap.
// 0x18 bytes, as far as is known
class KMapArea
{
public:
    KMapArea(); // 00460FE8

    s32 mArea; // 0
    s32 mShownNum; // 4
    GameTextBox* mText; // 8
    LayoutAnim mFullAnim; // C
};
