#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_C_00727714_0;
namespace sead { class Texture; }

// 0x24 bytes, as far as is known
struct S_C_00727714_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
class sead::Texture
{
public:
    SEAD_RTTI_BASE(sead::Texture);
};
