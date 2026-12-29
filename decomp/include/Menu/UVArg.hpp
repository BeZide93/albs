#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003B5FF8_0;
struct S_003B5FF8_14;
struct S_003B62F0_1C;
struct S_003B62F0_1C_0;
struct S_003B62F0_1C_0_10;
struct S_0055F908_14;
namespace sead { class UVArg; }

// 0x18 bytes, as far as is known
struct S_003B5FF8_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x54 bytes, as far as is known
struct S_003B5FF8_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
};

// 0x14 bytes, as far as is known
struct S_003B62F0_1C_0
{
    u8 unk0[0x10];
    S_003B62F0_1C_0_10* unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_0055F908_14
{
    u8 unk0[0x16];
    u16 unk16; // 16
};

// 0x74 bytes, as far as is known
struct S_003B62F0_1C
{
    S_003B62F0_1C_0* unk0; // 0
    u8 unk4[0x6c];
    u8 unk70; // 70
    u8 unk71[0x3];
};

// 0x45 bytes, as far as is known
struct S_003B62F0_1C_0_10
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// The part of a texture that is drawn, in shares of its size.
// 0x10 bytes
class sead::UVArg
{
public:
    sead::Vector2f mMin; // 0
    sead::Vector2f mSize; // 8
};
