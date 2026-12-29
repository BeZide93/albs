#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// How the model of an item lies when it is dropped.
// 0x20 bytes, as far as is known
class DropRentalItemParam
{
public:
    s32 mItem; // 0
    u8 mModelIndex; // 4
    u8 unk5[0x3];
    s32 mAngleX; // 8
    s32 mAngleY; // C
    s32 mAngleZ; // 10
    sead::Vector3f mOffset; // 14
};
