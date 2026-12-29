#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001A71A8;
struct S_001A71A8_34;

// 0x38 bytes, as far as is known
struct S_001A71A8
{
    u8 unk0[0x10];
    sead::Vector3f unk10; // 10
    u8 unk1C[0x18];
    S_001A71A8_34* unk34; // 34
};

// 0xc bytes, as far as is known
struct S_001A71A8_34
{
    u8 unk0[0xa];
    u16 unkA; // A
};
