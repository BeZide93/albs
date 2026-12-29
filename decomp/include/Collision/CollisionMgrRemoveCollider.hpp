#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KclData;
struct S_004A9178_0;
struct S_004A9178_10;

// 0xc bytes, as far as is known
struct S_004A9178_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x74 bytes, as far as is known
struct S_004A9178_10
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    u8 unk10[0x4c];
    KclData* unk5C; // 5C
    u8 unk60[0x10];
    s32 unk70; // 70
};
