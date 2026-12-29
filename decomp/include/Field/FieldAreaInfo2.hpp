#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

// One screen of the overworld's grid of 8 by 8; a large one covers two by two.
// 0x18 bytes, as far as is known
class FieldAreaInfo
{
public:
    u8 unk0[0x4];
    sead::SafeString mName; // 4
    u8 mRow; // C
    u8 mColumn; // D
    bool mIsLarge; // E
    u8 unkF; // F
    sead::SafeString mLabel; // 10
};
