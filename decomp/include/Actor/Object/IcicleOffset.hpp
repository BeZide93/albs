#pragma once

#include "Types.hpp"

// Where one of the four icicles of the ice rod Lv. 2 is.
// 0xc bytes, as far as is known
class IcicleOffset
{
public:
    f32 mSide; // 0
    f32 mFront; // 4
    bool mCanDropFirst; // 8
    u8 unk9[0x3];
};
