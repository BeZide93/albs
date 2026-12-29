#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Types.hpp"

struct S_C_006F21E0_74;
struct S_C_006F21E0_A8;
struct S_C_006F21E0_AC;
struct S_C_006F21E0_B0;
class ShortCutItem;

// 0x4 bytes, as far as is known
struct S_C_006F21E0_74
{
    u8 unk0[0x4];
};

// 0x7c bytes, as far as is known
struct S_C_006F21E0_AC
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x50];
    LayoutAnim unk70; // 70
};

// Item -1 with mIsValid is the choice of no item; without it, it only fills the bar.
// 0x2 bytes, as far as is known
class ShortCutItem
{
public:
    s8 mItem; // 0
    bool mIsValid; // 1
};

// 0x7c bytes, as far as is known
struct S_C_006F21E0_A8
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x50];
    LayoutAnim unk70; // 70
};

// 0x7c bytes, as far as is known
struct S_C_006F21E0_B0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x50];
    LayoutAnim unk70; // 70
};
