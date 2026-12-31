#pragma once

#include "Types.hpp"

class C_006F762C;
struct S_C_006F762C_14;
struct S_C_006F762C_14_0;
struct S_C_006F762C_18;
struct S_C_006F762C_18_0;
struct S_C_006F762C_1C;
struct S_C_006F762C_1C_0;
struct S_C_006F762C_20;
struct S_C_006F762C_20_0;

// 0x18 bytes, as far as is known
struct S_C_006F762C_1C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x1c bytes, as far as is known
struct S_C_006F762C_20_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x18 bytes, as far as is known
struct S_C_006F762C_14_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_C_006F762C_18_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006F762C_1C
{
    S_C_006F762C_1C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F762C_20
{
    S_C_006F762C_20_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F762C_14
{
    S_C_006F762C_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F762C_18
{
    S_C_006F762C_18_0* unk0; // 0
};

// 0x4 bytes, as far as is known
class C_006F762C
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual ~C_006F762C(); // 0049EC8C v04

};
