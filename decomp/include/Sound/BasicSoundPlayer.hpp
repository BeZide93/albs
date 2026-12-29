#pragma once

#include "Resource/ResourceMgrCreate.hpp"
#include "Types.hpp"

struct S_0041959C;
struct S_004195A8;
namespace nw { namespace snd { namespace internal { namespace driver { class BasicSoundPlayer; } } } }

// 0x30 bytes, as far as is known
struct S_0041959C
{
    u8 unk0[0x28];
    f32 unk28; // 28
    u8 unk2C; // 2C
    u8 unk2D[0x3];
};

// 0x3c bytes, as far as is known
struct S_004195A8
{
    u8 unk0[0x38];
    f32 unk38; // 38
};

// 0x44 bytes, as far as is known
class nw::snd::internal::driver::BasicSoundPlayer
{
public:
    BasicSoundPlayer(); // 004195B4
    virtual ~BasicSoundPlayer() {} // v00
    virtual void initialize(); // 00419534 v08
    virtual void finalize(); // 001080CC v0C
    virtual void start() = 0; // v10
    virtual void stop() = 0; // v14
    virtual void pause(bool isPaused) = 0; // v18
    void setBiquadFilter(s8 type, f32 value); // 0041959C
    void setFxSend(s32 bus, f32 send); // 004195A8
    f32 getFxSend(s32 bus); // 0056D544

    nn::os::LightEvent mFinalizedEvent; // 4
    bool mIsActive; // C
    bool mIsStarted; // D
    bool mIsPaused; // E
    bool mIsFinished; // F
    u8 unk10; // 10
    u8 unk11[0x3];
    f32 mVolume; // 14
    f32 mPitch; // 18
    f32 mPan; // 1C
    f32 mSurroundPan; // 20
    f32 mLowPassFreq; // 24
    f32 mBiquadFilterValue; // 28
    s8 mBiquadFilterType; // 2C
    u8 unk2D[0x1];
    bool mIsFrontBypass; // 2E
    u8 unk2F[0x1];
    f32 mMainSend; // 30
    u8 mPanMode; // 34
    u8 mPanCurve; // 35
    u8 unk36[0x2];
    f32 mFxSend[2]; // 38
    u8 unk40[0x4];
};
