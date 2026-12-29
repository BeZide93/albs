#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0066D544_18;
struct S_0066D544_20;
struct S_0066D614;

// 0x20 bytes, as far as is known
struct S_0066D614
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x8 bytes, as far as is known
struct S_0066D544_20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0066D544_18
{
    s32 unk0; // 0
    s32 unk4; // 4
};

extern void* sWindowFocusMgr;
extern sead::SafeString sHeadLineWaitLabel;
extern sead::SafeString sFileFullPaneName;
extern sead::SafeString sDeletePaneName;
