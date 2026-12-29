#pragma once

#include "Types.hpp"

struct S_0041343C_4;
struct S_0041343C_8;
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x3c bytes, as far as is known
struct S_0041343C_4
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
struct S_0041343C_8
{
    nw::ut::BinaryFileHeader* unk0; // 0
};
