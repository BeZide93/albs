#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_003A0A94_20;
struct S_003A0A94_20_0;
struct S_003A0A94_394;
struct S_004A3CC8_38;
struct S_004A3CC8_3C;
struct S_004A3CC8_40;
struct S_004A42B8_0;
struct S_004A42B8_1C;
struct S_004A42B8_1C_C;
struct S_004A42B8_1C_C_10;
struct S_004A42B8_80;
struct S_004A42B8_80_0;
struct S_004A45C8;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_003A0A94_394
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_003A0A94_20
{
    S_003A0A94_20_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_003A0A94_20_0
{
    u8 unk0[0x10];
    nw::lyt::Pane* unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_004A3CC8_38
{
    s32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x10];
};

// 0xc bytes, as far as is known
struct S_004A42B8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x14 bytes, as far as is known
struct S_004A42B8_1C_C_10
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_004A45C8
{
    u8 unk0[0x4];
};

// 0x64 bytes, as far as is known
struct S_004A42B8_80_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x18 bytes, as far as is known
struct S_004A3CC8_3C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_004A3CC8_40
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x10 bytes, as far as is known
struct S_004A42B8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_004A42B8_1C_C* unkC; // C
};

// 0x38 bytes, as far as is known
struct S_004A42B8_1C_C
{
    u8 unk0[0x10];
    S_004A42B8_1C_C_10* unk10; // 10
    f32 unk14; // 14
    u8 unk18[0x20];
};

// 0x4 bytes, as far as is known
struct S_004A42B8_80
{
    S_004A42B8_80_0* unk0; // 0
};

extern sead::SafeString sSRCRecordTextPaneName;
extern sead::SafeString sGetMedalAnimNames[5];
