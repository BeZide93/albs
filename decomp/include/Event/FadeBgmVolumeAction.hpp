#pragma once

#include "Types.hpp"

class FadeBgmVolumeAction;
struct S_0010C7E0_16C;
struct S_0010C7E0_180;
struct S_0010C7E0_1C;
struct S_0010C7E0_2C;
struct S_0010C7E0_3C;
struct S_0010C7E0_4C;
struct S_0010C7E0_C4;

// 0x4 bytes, as far as is known
struct S_0010C7E0_1C
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_0010C7E0_180
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0010C7E0_C4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0010C7E0_3C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0010C7E0_4C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0010C7E0_16C
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0010C7E0_2C
{
    u8 unk0[0x4];
};

// An action that a message's tag puts at a point in time of the text: fades the music's volume.
// 0x14 bytes, as far as is known
class FadeBgmVolumeAction
{
public:
    virtual void execute(); // 0055EC10 v00

    f32 mTime; // 4
    s32 mKind; // 8
    f32 mVolume; // C
    s32 mFrames; // 10
};
