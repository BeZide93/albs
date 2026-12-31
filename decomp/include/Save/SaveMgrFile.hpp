#pragma once

#include "Net/ShadowLinkListSaveData.hpp"
#include "Types.hpp"

// 0x1400 bytes, as far as is known
struct S_004C3BB8_14
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0xb5];
    u8 unkC1; // C1
    u8 unkC2[0xd3e];
    ShadowLinkListSaveData unkE00; // E00
};
