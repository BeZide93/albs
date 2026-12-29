#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class KimoSelector;
struct S_00451050_0;
struct S_00451050_14;
struct S_0045109C;
struct S_0045109C_138;
struct S_0045109C_138_0;
struct S_0045109C_138_14;
struct S_0045109C_13C;
struct S_0045109C_13C_0;
struct S_0045111C;
struct S_0045111C_110;
struct S_004511A8;
struct S_004511A8_138;
struct S_004511A8_138_0;
struct S_004511A8_13C;
struct S_004511A8_13C_0;
struct S_004511E0_110;
class SelectButtonBase;

// 0x44 bytes, as far as is known
struct S_00451050_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x15 bytes, as far as is known
struct S_00451050_14
{
    u8 unk0[0x14];
    s8 unk14; // 14
};

// 0x12c bytes, as far as is known
struct S_0045109C
{
    u8 unk0[0x18];
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x100];
    LayoutAnim unk120; // 120
};

// 0x54 bytes, as far as is known
struct S_0045109C_138_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
};

// 0x50 bytes, as far as is known
struct S_0045109C_13C_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x18 bytes, as far as is known
struct S_0045109C_138
{
    S_0045109C_138_0* unk0; // 0
    u8 unk4[0x10];
    S_0045109C_138_14* unk14; // 14
};

// 0x15 bytes, as far as is known
struct S_0045109C_138_14
{
    u8 unk0[0x14];
    s8 unk14; // 14
};

// 0x114 bytes, as far as is known
struct S_0045111C
{
    u8 unk0[0x108];
    s32 unk108; // 108
    u8 unk10C[0x4];
    S_0045111C_110* unk110; // 110
};

// 0x4 bytes, as far as is known
struct S_0045111C_110
{
    KimoSelector* unk0; // 0
};

// 0x140 bytes, as far as is known
struct S_004511A8
{
    u8 unk0[0x18];
    s32 unk18; // 18
    u8 unk1C[0x11c];
    S_004511A8_138* unk138; // 138
    S_004511A8_13C* unk13C; // 13C
};

// 0x4c bytes, as far as is known
struct S_004511A8_138_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x50 bytes, as far as is known
struct S_004511A8_13C_0
{
    u8 unk0[0x4c];
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_004511E0_110
{
    KimoSelector* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0045109C_13C
{
    S_0045109C_13C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004511A8_138
{
    S_004511A8_138_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004511A8_13C
{
    S_004511A8_13C_0* unk0; // 0
};

// What a window needs of a button that can be chosen with the pad.
// 0x20 bytes, as far as is known
class SelectButtonBase : public LayoutWidget
{
public:
};

extern sead::SafeString sSellKimoName;
extern sead::SafeString sSellKimoTTextPaneNames[4];
