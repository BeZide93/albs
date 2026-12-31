#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003545C4_40C;
struct S_003545FC_40C;
struct S_00354F64_40C;
struct S_00354FD4_40C;
struct S_0035522C_5A8;
struct S_00355334_40C;
struct S_00355898_40C;
struct S_00355898_AE8;
struct S_00355898_AEC;
struct S_0035591C_AE0;
struct S_0035591C_AE8;
struct S_0035591C_AEC;

// 0x15c bytes, as far as is known
struct S_003545FC_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_00354FD4_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_00355334_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x4 bytes, as far as is known
struct S_00355898_AE8
{
    S_00355898_AEC* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0035591C_AE0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0035591C_AE8
{
    S_0035591C_AEC* unk0; // 0
};

// 0x15c bytes, as far as is known
struct S_003545C4_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x15c bytes, as far as is known
struct S_00354F64_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x168 bytes, as far as is known
struct S_0035522C_5A8
{
    u8 unk0[0x164];
    s32 unk164; // 164
};

// 0x15c bytes, as far as is known
struct S_00355898_40C
{
    u8 unk0[0x158];
    f32 unk158; // 158
};

// 0x4 bytes, as far as is known
struct S_00355898_AEC
{
    S_00355898_AEC* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0035591C_AEC
{
    S_0035591C_AEC* unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

extern sead::Vector3f sEnemyKnuckleMasterAreaOffset;
