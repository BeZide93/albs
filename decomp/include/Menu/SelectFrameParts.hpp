#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00450178;
struct S_00450180_1C;
struct S_00450180_1C_0;
struct S_00450180_1C_0_10;

// 0x4 bytes, as far as is known
struct S_00450180_1C
{
    S_00450180_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00450180_1C_0
{
    u8 unk0[0x10];
    S_00450180_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_00450180_1C_0_10
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
    sead::Vector3f* unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// 0x78 bytes, as far as is known
struct S_00450178
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0x4];
    sead::Matrix34f unk48; // 48
};

extern sead::SafeString sSelectFrameName;
extern sead::SafeString sSelectCursorPaneName;
