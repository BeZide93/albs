#pragma once

#include "Types.hpp"

struct S_003E728C__D8;
struct S_003F7FB0;
struct S_003F7FB0_328;
struct S_003F7FB0_C;
struct S_003F7FB0_C_0;
struct S_003F7FB0_C_0_18;
struct S_003F80EC;
namespace nw { namespace eft { class Particle; } }

// 0x478 bytes, as far as is known
struct S_003F7FB0
{
    u8 unk0[0xc];
    S_003F7FB0_C* unkC; // C
    u8 unk10[0x318];
    S_003F7FB0_328* unk328; // 328
    u8 unk32C[0x148];
    s32 unk474; // 474
};

// 0x4 bytes, as far as is known
struct S_003F7FB0_C
{
    S_003F7FB0_C_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003F7FB0_C_0
{
    u8 unk0[0x18];
    S_003F7FB0_C_0_18* unk18; // 18
};

// 0x3c bytes, as far as is known
struct S_003F7FB0_C_0_18
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x2c];
};

// 0x4 bytes, as far as is known
struct S_003F7FB0_328
{
    u8 unk0[0x4];
};

// 0x5878 bytes, as far as is known
struct S_003F80EC
{
    nw::eft::Particle* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x40];
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    u8 unk58[0x57b4];
    s32 unk580C; // 580C
    s32 unk5810; // 5810
    S_003E728C__D8* unk5814; // 5814
    s32 unk5818; // 5818
    u8 unk581C[0x54];
    S_003F80EC* unk5870; // 5870
    S_003F80EC* unk5874; // 5874
};
