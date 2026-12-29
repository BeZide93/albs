#pragma once

#include "Actor/Object/ObjPotMagic.hpp"
#include "Types.hpp"

// Which bone or material each curve of a track moves.
// 0x14 bytes, as far as is known
class AnimBindingSlot
{
public:
    AnimBindingSlot(); // 00169A28

    AnimBinding mBinding; // 0
    AnimKeyCaches mKeyCaches; // 8
    bool mIsUsed; // 10
    bool mIsMaterial; // 11
    u8 unk12[0x2];
};
