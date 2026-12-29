#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class ActorModel;
class ActorModelNode;
class Drawable;
struct S_C_006C63F4_1870;
struct S_C_006C63F4_1878;
struct S_C_006C63F4_1C;
struct S_C_006C63F4_1C_0;
struct S_C_006C63F4_207C;
struct S_C_006C63F4_2084;
struct S_C_006C63F4_2890;
struct S_C_006C63F4_28AC;
struct S_C_006C63F4_28B8;
struct S_C_006C63F4_28C4;
struct S_C_006C63F4_28CC;
struct S_C_006C63F4_28D4;
struct S_C_006C63F4_28D4_0;
struct S_C_006C63F4_28D8;
struct S_C_006C63F4_28D8_0;
struct S_C_006C63F4_28DC;
struct S_C_006C63F4_28E4;
struct S_C_006C63F4_28E4_0;
struct S_C_006C63F4_28EC;
struct S_C_006C63F4_28EC_0;
struct S_C_006C63F4_29F8;
struct S_C_006C63F4_2BE4;
struct S_C_006C63F4_2BE4_64;
struct S_C_006C63F4_2C28;
struct S_C_006C63F4_2C28_0;
struct S_C_006C63F4_2C2C;
struct S_C_006C63F4_2C2C_0;
struct S_C_006C63F4_2C30;
struct S_C_006C63F4_2C30_0;
struct S_C_006C63F4_58;
struct S_C_006C63F4_5C;
struct S_C_006C63F4_64;
class VisibleModel;

// 0x14 bytes, as far as is known
struct S_C_006C63F4_2C28_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_1878
{
    Drawable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_1870
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_2084
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_207C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_28AC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_64
{
    VisibleModel* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_5C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_C_006C63F4_1C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_28C4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_28B8
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_C_006C63F4_28D4_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_C_006C63F4_28D8_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x90 bytes, as far as is known
struct S_C_006C63F4_28EC
{
    S_C_006C63F4_28EC_0* unk0; // 0
    u8 unk4[0x88];
    u8 unk8C; // 8C
    u8 unk8D[0x3];
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_28CC
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_C_006C63F4_29F8
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_C_006C63F4_2C2C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_C_006C63F4_2C30_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x1c bytes, as far as is known
struct S_C_006C63F4_28E4_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_58
{
    u8 unk0[0x4];
};

// 0x24 bytes, as far as is known
struct S_C_006C63F4_28EC_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_2BE4_64
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006C63F4_2C28
{
    S_C_006C63F4_2C28_0* unk0; // 0
};

// 0xc bytes, as far as is known
class ActorModelNode
{
public:
    u8 unk0[0x4];
    ActorModelNode* mNext; // 4
    ActorModel* mModel; // 8
};

// 0x88 bytes, as far as is known
struct S_C_006C63F4_1C
{
    S_C_006C63F4_1C_0* unk0; // 0
    u8 unk4[0x83];
    u8 unk87; // 87
};

// 0x44 bytes, as far as is known
struct S_C_006C63F4_28D4
{
    S_C_006C63F4_28D4_0* unk0; // 0
    u8 unk4[0x10];
    sead::Matrix34f unk14; // 14
};

// 0x44 bytes, as far as is known
struct S_C_006C63F4_28D8
{
    S_C_006C63F4_28D8_0* unk0; // 0
    u8 unk4[0x10];
    sead::Matrix34f unk14; // 14
};

// 0xc bytes, as far as is known
struct S_C_006C63F4_2890
{
    u8 unk0[0x4];
    S_C_006C63F4_2890* unk4; // 4
    Drawable* unk8; // 8
};

// 0x2cc bytes, as far as is known
struct S_C_006C63F4_28DC
{
    u8 unk0[0x2c8];
    s32 unk2C8; // 2C8
};

// 0x168 bytes, as far as is known
struct S_C_006C63F4_2BE4
{
    u8 unk0[0x5c];
    s32 unk5C; // 5C
    u8 unk60[0x4];
    S_C_006C63F4_2BE4_64* unk64; // 64
    u8 unk68[0xfc];
    s32 unk164; // 164
};

// 0x168 bytes, as far as is known
struct S_C_006C63F4_2C2C
{
    S_C_006C63F4_2C2C_0* unk0; // 0
    u8 unk4[0x160];
    s32 unk164; // 164
};

// 0x168 bytes, as far as is known
struct S_C_006C63F4_2C30
{
    S_C_006C63F4_2C30_0* unk0; // 0
    u8 unk4[0x160];
    s32 unk164; // 164
};

// 0x44 bytes, as far as is known
struct S_C_006C63F4_28E4
{
    S_C_006C63F4_28E4_0* unk0; // 0
    u8 unk4[0x10];
    sead::Matrix34f unk14; // 14
};
