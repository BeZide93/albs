#pragma once

#include "Resource/ArchiveFileDevice.hpp"
#include "Types.hpp"

struct S_0058E5A8;

// 0x128 bytes, as far as is known
struct S_0058E5A8
{
    s32 unk0; // 0
    u8 unk4[0xcd];
    s8 unkD1; // D1
    u8 unkD2[0x2];
    sead::ArchiveFileDevice unkD4; // D4
};

void func_0058E5A8(S_0058E5A8* a0); // 0058E5A8
