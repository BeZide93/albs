#pragma once

#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class SRCResultTimeUp;
struct S_00392480;
struct S_00392480_;
struct S_00392480_24;
struct S_00392850;
struct S_00484648_;
struct S_00484648_EC;
struct S_00484648_F0;
struct S_004846E0;
struct S_00484738;
struct S_005844EC;
struct S_005844FC;
struct S_00584788;
class ShadowLinkBattle;

// 0x14 bytes, as far as is known
struct S_00392480_
{
    s32 unk0; // 0
    u8 unk4[0x4];
    const char* unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00392480_24
{
    s32 unk0; // 0
};

// 0x78 bytes, as far as is known
struct S_004846E0
{
    u8 unk0[0x74];
    s32 unk74; // 74
};

// 0xec bytes, as far as is known
struct S_00484738
{
    u8 unk0[0x74];
    StateMachine<SRCResultTimeUp> unk74; // 74
    u8 unk98[0x4c];
    S_00392850* unkE4; // E4
    S_00392850* unkE8; // E8
};

// 0x45 bytes, as far as is known
struct S_00484648_EC
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x71 bytes, as far as is known
struct S_00484648_
{
    u8 unk0[0x70];
    u8 unk70; // 70
};

// 0x45 bytes, as far as is known
struct S_00484648_F0
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x3c bytes, as far as is known
struct S_00392480
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    S_00392480_24* unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    AnimLayout* unk34; // 34
    s32* unk38; // 38
};

// 0x14 bytes, as far as is known
struct S_005844EC
{
    u8 unk0[0x10];
    ShadowLinkBattle* unk10; // 10
};

// 0x38 bytes, as far as is known
struct S_005844FC
{
    u8 unk0[0x34];
    ShadowLinkBattle* unk34; // 34
};

// 0x3c bytes, as far as is known
struct S_00584788
{
    u8 unk0[0x38];
    ShadowLinkBattle* unk38; // 38
};
