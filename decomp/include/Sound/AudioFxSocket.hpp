#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_0048C7F8_4;
struct S_0048C7F8_4_0;
struct S_0048C7F8_8;
struct S_0048C7F8_8_0;
struct S_0048C990_;
struct S_0048C990_14;
struct S_0048C990_24;
struct S_0048C990_4;
struct S_0048C990_4_14;
struct S_0048C990_4_14_0;
struct S_0048C990__;
struct S_0048C990___8;
struct S_0048CA2C_24;
struct S_0048CD0C_18;
namespace sead { class AudioFxSocket; }
namespace sead { class AudioSystem; }
namespace sead { class Heap; }

// 0x20 bytes, as far as is known
struct S_0048C7F8_4_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x1c bytes, as far as is known
struct S_0048C7F8_8
{
    S_0048C7F8_8_0* unk0; // 0
    u8 unk4[0xc];
    s32 unk10; // 10
    s32 unk14; // 14
    sead::Heap* unk18; // 18
};

// 0x8 bytes, as far as is known
struct S_0048C7F8_8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_0048C990__
{
    u8 unk0[0x8];
    S_0048C990___8* unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0048C990___8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0048CA2C_24
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
class sead::AudioFxSocket
{
public:
    void attachWaiting(); // 0048CA2C
    void moveAll(sead::ListImpl* destination, sead::ListImpl* source, bool isBufferFreed); // 0048C990

    s32 unk0; // 0
    sead::AudioSystem* mSystem; // 4
    u8 mBus; // 8
    u8 unk9[0x3];
    sead::ListImpl mWaiting; // C
    s32 mWaitingOffset; // 18
    sead::ListImpl mAttached; // 1C
    s32 mAttachedOffset; // 28
    sead::ListImpl mReleasing; // 2C
    s32 mReleasingOffset; // 38
    bool mIsSuspended; // 3C
    u8 unk3D[0x3];
};

// 0x4 bytes, as far as is known
struct S_0048CD0C_18
{
    sead::AudioFxSocket* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_0048C990_4
{
    u8 unk0[0x14];
    S_0048C990_4_14* unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_0048C990_4_14_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_0048C990_24
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0048C990_14
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0048C7F8_4
{
    S_0048C7F8_4_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0048C990_
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_0048C990_* unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0048C990_4_14
{
    S_0048C990_4_14_0* unk0; // 0
};
