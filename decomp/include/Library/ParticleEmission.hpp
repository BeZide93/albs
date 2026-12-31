#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003E728C_138;
struct S_003E728C__C;
struct S_003E728C__D4;
struct S_003E728C__D4_0;
struct S_003E728C__D8;
struct S_003E728C__FC;
namespace nw { namespace eft { class EmitterController; } }
namespace nw { namespace eft { class EmitterInstance; } }

// 0x14 bytes, as far as is known
class nw::eft::EmitterController
{
public:
    void setFollowType(s32 followType); // 001132C0

    f32 mEmissionRatio; // 0
    f32 mIntervalRatio; // 4
    f32 mLifeRatio; // 8
    s32 mVisibilityFlags; // C
    nw::eft::EmitterInstance* mEmitter; // 10
};

// 0x538 bytes, as far as is known
struct S_003E728C__D8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x17c];
    u8 unk184; // 184
    u8 unk185; // 185
    u8 unk186; // 186
    u8 unk187[0x159];
    f32 unk2E0; // 2E0
    f32 unk2E4; // 2E4
    f32 unk2E8; // 2E8
    f32 unk2EC; // 2EC
    f32 unk2F0; // 2F0
    f32 unk2F4; // 2F4
    f32 unk2F8; // 2F8
    f32 unk2FC; // 2FC
    u8 unk300[0x14];
    f32 unk314; // 314
    f32 unk318; // 318
    s32 unk31C; // 31C
    s32 unk320; // 320
    u8 unk324[0x4];
    s32 unk328; // 328
    u8 unk32C[0xf];
    u8 unk33B; // 33B
    u8 unk33C[0x1];
    u8 unk33D; // 33D
    u8 unk33E[0x2a];
    f32 unk368; // 368
    f32 unk36C; // 36C
    u8 unk370[0xc];
    f32 unk37C; // 37C
    f32 unk380; // 380
    f32 unk384; // 384
    f32 unk388; // 388
    u8 unk38C[0x8];
    f32 unk394; // 394
    f32 unk398; // 398
    f32 unk39C; // 39C
    f32 unk3A0; // 3A0
    u8 unk3A4[0x4];
    f32 unk3A8; // 3A8
    f32 unk3AC; // 3AC
    u8 unk3B0[0x3];
    u8 unk3B3; // 3B3
    u8 unk3B4[0x1];
    u8 unk3B5; // 3B5
    u8 unk3B6[0x2a];
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0xc];
    f32 unk3F4; // 3F4
    f32 unk3F8; // 3F8
    f32 unk3FC; // 3FC
    f32 unk400; // 400
    u8 unk404[0x8];
    f32 unk40C; // 40C
    f32 unk410; // 410
    f32 unk414; // 414
    f32 unk418; // 418
    u8 unk41C[0x4];
    f32 unk420; // 420
    f32 unk424; // 424
    s32 unk428; // 428
    s32 unk42C; // 42C
    s32 unk430; // 430
    s32 unk434; // 434
    s32 unk438; // 438
    u8 unk43C[0x24];
    s32 unk460; // 460
    s32 unk464; // 464
    s32 unk468; // 468
    u8 unk46C[0x50];
    f32 unk4BC; // 4BC
    f32 unk4C0; // 4C0
    f32 unk4C4; // 4C4
    s32 unk4C8; // 4C8
    s32 unk4CC; // 4CC
    u8 unk4D0[0x8];
    s32 unk4D8; // 4D8
    s32 unk4DC; // 4DC
    f32 unk4E0; // 4E0
    f32 unk4E4; // 4E4
    f32 unk4E8; // 4E8
    f32 unk4EC; // 4EC
    f32 unk4F0; // 4F0
    f32 unk4F4; // 4F4
    f32 unk4F8; // 4F8
    f32 unk4FC; // 4FC
    f32 unk500; // 500
    u8 unk504[0x4];
    f32 unk508; // 508
    f32 unk50C; // 50C
    f32 unk510; // 510
    f32 unk514; // 514
    f32 unk518; // 518
    f32 unk51C; // 51C
    f32 unk520; // 520
    f32 unk524; // 524
    f32 unk528; // 528
    f32 unk52C; // 52C
    f32 unk530; // 530
    f32 unk534; // 534
};

// 0x4 bytes, as far as is known
struct S_003E728C__C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_003E728C__D4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x314 bytes, as far as is known
struct S_003E728C_138
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x179];
    u8 unk181; // 181
    u8 unk182[0xd2];
    f32 unk254; // 254
    f32 unk258; // 258
    f32 unk25C; // 25C
    u8 unk260[0xb0];
    f32 unk310; // 310
};

// 0x8 bytes, as far as is known
struct S_003E728C__FC
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003E728C__D4
{
    S_003E728C__D4_0* unk0; // 0
};

extern sead::Vector3f* sRandomNormals;
