#pragma once

#include "Sound/SoundPlayer.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Bgm;
struct S_002583A0_3C;
struct S_002583A0_C;
struct S_0025862C;
struct S_0025862C_3C;
struct S_00258778;
struct S_002587A8;
struct S_00258830;
struct S_00258890;
struct S_00258890_3C;
struct S_00258998;
struct S_00258B6C;
struct S_00258B6C_3C;
struct S_0025915C;
struct S_0025915C_3C;
namespace nw { namespace snd { namespace internal { class StreamSound; } } }

// 0x40 bytes, as far as is known
struct S_0025862C
{
    u8 unk0[0xc];
    nw::snd::SoundHandle unkC; // C
    u8 unk10[0x2c];
    S_0025862C_3C* unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_0025862C_3C
{
    u8 unk0[0x4];
};

// 0x6e bytes, as far as is known
struct S_00258778
{
    u8 unk0[0x60];
    u16 unk60; // 60
    u8 unk62[0xa];
    u8 unk6C; // 6C
    u8 unk6D[0x1];
};

// 0x4 bytes, as far as is known
struct S_002587A8
{
    nw::snd::internal::StreamSound* unk0; // 0
};

// 0x60 bytes, as far as is known
struct S_00258830
{
    u8 unk0[0x14];
    StateMachineBase unk14; // 14
    u8 unk28[0x2c];
    s32 unk54; // 54
    u8 unk58[0x4];
    s32 unk5C; // 5C
};

// 0x68 bytes, as far as is known
struct S_00258890
{
    u8 unk0[0xc];
    nw::snd::SoundHandle unkC; // C
    u8 unk10[0x2c];
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0x20];
    u8 unk64; // 64
    u8 unk65[0x3];
};

// 0x4 bytes, as far as is known
struct S_00258890_3C
{
    u8 unk0[0x4];
};

// 0x60 bytes, as far as is known
struct S_00258998
{
    u8 unk0[0x14];
    StateMachineBase unk14; // 14
    u8 unk28[0x2c];
    s32 unk54; // 54
    u8 unk58[0x4];
    s32 unk5C; // 5C
};

// 0x68 bytes, as far as is known
struct S_00258B6C
{
    u8 unk0[0xc];
    nw::snd::SoundHandle unkC; // C
    u8 unk10[0x2c];
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0x20];
    u8 unk64; // 64
    u8 unk65[0x3];
};

// 0x4 bytes, as far as is known
struct S_00258B6C_3C
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_0025915C
{
    u8 unk0[0x3c];
    S_0025915C_3C* unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_0025915C_3C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_002583A0_3C
{
    u8 unk0[0x4];
};

// 0xb0 bytes, as far as is known
struct S_002583A0_C
{
    u8 unk0[0xac];
    Bgm* unkAC; // AC
};

extern const char* sBgmNameDungeonCastle;
extern const char* sBgmNameBossMediumGanon2ndEvent2;
