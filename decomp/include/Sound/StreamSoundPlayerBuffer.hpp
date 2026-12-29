#pragma once

#include "Types.hpp"

struct S_0041A2DC_6C;
struct S_0041A2DC_70;
struct S_0041A57C_;
struct S_0041A57C_0;
namespace nn { namespace snd { class AdpcmContext; } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamChannel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamTrack; } } } }

// 0x18 bytes, as far as is known
struct S_0041A57C_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_0041A57C_
{
    nn::snd::AdpcmContext* unk0; // 0
};

// 0x24 bytes, as far as is known
class nw::snd::internal::driver::StreamTrack
{
public:
    bool mIsActive; // 0
    u8 unk1[0x3];
    nw::snd::internal::driver::StreamChannel* mChannels[2]; // 4
    u8 mChannelCount; // C
    u8 mInitialVolume; // D
    u8 mInitialPan; // E
    u8 mInitialSurroundPan; // F
    u8 mMainSend; // 10
    u8 mFxSends[2]; // 11
    u8 mLowPassFreq; // 13
    s8 mBiquadFilterType; // 14
    u8 mBiquadFilterValue; // 15
    u8 mSurroundMode; // 16
    u8 unk17[0x1];
    f32 mVolume; // 18
    f32 mPan; // 1C
    f32 mSurroundPan; // 20
};

// 0x4 bytes, as far as is known
struct S_0041A2DC_6C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0041A2DC_70
{
    u8 unk0[0x4];
};
