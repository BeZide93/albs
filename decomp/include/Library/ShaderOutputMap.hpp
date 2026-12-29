#pragma once

#include "Types.hpp"

struct S_003CC61C;
struct S_003CC61C_;

// 0x40 bytes, as far as is known
struct S_003CC61C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x8 bytes, as far as is known
struct S_003CC61C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

namespace nn { namespace gr { u32* makeDefaultShaderPrologueCommand(u32* command); } } // 003CCFF4
