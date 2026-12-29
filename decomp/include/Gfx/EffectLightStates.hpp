#pragma once

#include "System/StateMachineEnemyRupeeLike.hpp"
#include "Types.hpp"

class EffectLightInfo;
class Light;
struct S_0026F550;
struct S_0026F550_0;
struct S_0026F550_4;
struct S_0026F550_4_8;
struct S_0026F550_C;
struct S_0026F654;
struct S_0026F67C;
struct S_0026F67C_0;
struct S_0026F67C_4;
struct S_0026F67C_4_8;
struct S_0026F67C_C;
struct S_0026F748;
struct S_0026F748_;
struct S_002FF068;

// 0x74 bytes, as far as is known
struct S_0026F550
{
    S_0026F550_0* unk0; // 0
    S_0026F550_4* unk4; // 4
    s8 unk8; // 8
    u8 unk9[0x3];
    S_00660BA4_ unkC; // C
    u8 unk30[0x41];
    u8 unk71; // 71
    u8 unk72[0x2];
};

// 0x4 bytes, as far as is known
struct S_0026F550_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0026F550_4_8
{
    Light* unk0; // 0
};

// 0x74 bytes, as far as is known
struct S_0026F654
{
    u8 unk0[0xc];
    S_00660BA4_ unkC; // C
    u8 unk30[0x41];
    u8 unk71; // 71
    u8 unk72; // 72
    u8 unk73[0x1];
};

// 0x74 bytes, as far as is known
struct S_0026F67C
{
    S_0026F67C_0* unk0; // 0
    S_0026F67C_4* unk4; // 4
    s8 unk8; // 8
    u8 unk9[0x3];
    S_00660BA4_ unkC; // C
    u8 unk30[0x41];
    u8 unk71; // 71
    u8 unk72[0x2];
};

// 0x4 bytes, as far as is known
struct S_0026F67C_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0026F67C_4_8
{
    S_002FF068* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0026F748_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F550_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F550_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0026F550_4_8* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F67C_0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32* unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0026F67C_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0026F67C_4_8* unk8; // 8
};

// 0x74 bytes, as far as is known
struct S_0026F748
{
    u8 unk0[0x8];
    s8 unk8; // 8
    u8 unk9[0x37];
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x22];
    u8 unk72; // 72
    u8 unk73[0x1];
};

extern EffectLightInfo sEffectLightInfos[16];
