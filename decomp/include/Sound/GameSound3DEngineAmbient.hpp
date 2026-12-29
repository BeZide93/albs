#pragma once

#include "Types.hpp"

struct S_002568BC_0;
struct S_002568BC_14;
namespace nw { namespace snd { class SoundAmbientParam; } }

// 0x14 bytes, as far as is known
struct S_002568BC_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
struct S_002568BC_14
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x28 bytes, as far as is known
class nw::snd::SoundAmbientParam
{
public:
    f32 mVolume; // 0
    f32 mPitch; // 4
    f32 mPan; // 8
    f32 mSurroundPan; // C
    f32 mFxSend; // 10
    f32 mLowPassFilterFrequency; // 14
    f32 mBiquadFilterValue; // 18
    s32 mBiquadFilterType; // 1C
    s32 mPriority; // 20
    u32 mUserData; // 24
};
