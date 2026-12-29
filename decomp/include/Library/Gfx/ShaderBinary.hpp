#pragma once

#include "Types.hpp"

struct S_00715498_1008_10;
namespace nngx { class ShaderBinary; }

// 0x24 bytes, as far as is known
class nngx::ShaderBinary
{
public:
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    u8 unkC[0x4];
    S_00715498_1008_10* unk10; // 10
    s32 mShaderNum; // 14
    u8 unk18[0x8];
    nngx::ShaderBinary* mNext; // 20
};
