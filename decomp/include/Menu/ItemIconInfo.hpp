#pragma once

#include "Types.hpp"

// The pictures of one kind of item: the first of them, and a bit for each level that has its own.
// 0x8 bytes, as far as is known
class ItemIconInfo
{
public:
    f32 mFirstPicture; // 0
    u32 mLevelMask; // 4
};
