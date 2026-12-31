#pragma once

#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Types.hpp"

class DungeonMapIcon;
class DungeonMapTexture;
class MapIcon;
struct S_C_006F2618_104;
struct S_C_006F2618_104_0;
struct S_C_006F2618_108;
struct S_C_006F2618_114;
struct S_C_006F2618_118;
struct S_C_006F2618_118_0;
struct S_C_006F2618_118_1C;
struct S_C_006F2618_118_1C_0;
struct S_C_006F2618_118_1C_0_10;
struct S_C_006F2618_150;
struct S_C_006F2618_1E0;
struct S_C_006F2618_204;
struct S_C_006F2618_214;
struct S_C_006F2618_214_0;
struct S_C_006F2618_218;
struct S_C_006F2618_218_0;
struct S_C_006F2618_E0;

// 0x4 bytes, as far as is known
struct S_C_006F2618_150
{
    DungeonMapIcon* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F2618_E0
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_C_006F2618_118_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x78 bytes, as far as is known
struct S_C_006F2618_204
{
    u8 unk0[0x20];
    f32 unk20; // 20
    u8 unk24[0x18];
    f32 unk3C; // 3C
    f32 unk40; // 40
    u8 unk44[0x4];
    sead::Matrix34f unk48; // 48
};

// 0x2c bytes, as far as is known
struct S_C_006F2618_214_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x2c bytes, as far as is known
struct S_C_006F2618_218_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0xa4 bytes, as far as is known
struct S_C_006F2618_118
{
    S_C_006F2618_118_0* unk0; // 0
    u8 unk4[0x9];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0xd];
    S_C_006F2618_118_1C* unk1C; // 1C
    LayoutAnim unk20; // 20
    u8 unk2C[0x78];
};

// 0x4 bytes, as far as is known
struct S_C_006F2618_118_1C
{
    S_C_006F2618_118_1C_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_C_006F2618_118_1C_0
{
    u8 unk0[0x10];
    S_C_006F2618_118_1C_0_10* unk10; // 10
};

// 0x64 bytes, as far as is known
struct S_C_006F2618_104_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x1c bytes, as far as is known
struct S_C_006F2618_114
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_C_006F2618_108
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_C_006F2618_1E0
{
    MapIcon* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F2618_214
{
    S_C_006F2618_214_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006F2618_218
{
    S_C_006F2618_218_0* unk0; // 0
};

// 0x48 bytes, as far as is known
struct S_C_006F2618_118_1C_0_10
{
    u8 unk0[0x1c];
    sead::Vector3f unk1C; // 1C
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// 0x4 bytes, as far as is known
struct S_C_006F2618_104
{
    S_C_006F2618_104_0* unk0; // 0
};

// The picture of a floor, or the mask that covers one part of it until Link has been there.
// 0x18 bytes, as far as is known
class DungeonMapTexture
{
public:
    u16 mWidth; // 0
    u16 mHeight; // 2
    u32 mPhysicalAddress; // 4
    void* mImage; // 8
    s8 mFloor; // C
    s8 mClip; // D
    u8 unkE[0x1];
    bool mIsClip; // F
    u8 unk10[0x8];
};
