#include "Sound/BasicSoundPlayer.hpp"

#include "Library/OsLightEvent.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::BasicSoundPlayer::finalize()
{
    mFinalizedEvent.signal();
}

void nn::os::LightEvent::signal()
{
    s32 v8;
    s32 v2;
    if (unk0 == -1) {
        do {
            s32 v = ldrex((s32)this);
            v2 = strex(0, (s32)this);
        } while (v2 != 0);
        nn::svc::arbitrateAddress(sAddressArbiter, (s32)this, 0, 1, 0, 0);
    } else if (unk0 == -2) {
        nn::os::lockSimpleLock((s32*)((u8*)this + 0x4));
        do {
            s32 v7 = ldrex((s32)this);
            v8 = strex(1, (s32)this);
        } while (v8 != 0);
        nn::svc::arbitrateAddress(sAddressArbiter, (s32)this, 0, -1, 0, 0);
        nn::os::unlockSimpleLock((s32*)((u8*)this + 0x4));
    }
}

void nw::snd::internal::driver::BasicSoundPlayer::initialize()
{
    mIsActive = false;
    mIsStarted = false;
    mIsPaused = false;
    mIsFinished = false;
    unk10 = 0;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mLowPassFreq = 0.0f;
    mIsFrontBypass = false;
    mBiquadFilterType = 0xFF;
    mBiquadFilterValue = 0.0f;
    mMainSend = 0.0f;
    mPanMode = 0;
    mPanCurve = 0;
    mFxSend[0] = 0.0f;
    mFxSend[1] = 0.0f;
    field<s32>(this, 0x40) = 0;
}

void nw::snd::internal::driver::BasicSoundPlayer::setBiquadFilter(s8 type, f32 value)
{
    mBiquadFilterValue = value;
    mBiquadFilterType = type;
}

void nw::snd::internal::driver::BasicSoundPlayer::setFxSend(s32 bus, f32 send)
{
    mFxSend[bus] = send;
}

nw::snd::internal::driver::BasicSoundPlayer::BasicSoundPlayer()
{
    mFinalizedEvent.unk0 = 0;
    field<s32>(this, 0x8) = 0;
    mFinalizedEvent.initialize(true);
    mIsActive = false;
    mIsStarted = false;
    mIsPaused = false;
    mIsFinished = false;
    unk10 = 0;
    mVolume = 1.0f;
    mPitch = 1.0f;
    mPan = 0.0f;
    mSurroundPan = 0.0f;
    mLowPassFreq = 0.0f;
    mIsFrontBypass = false;
    mBiquadFilterType = 0xFF;
    mBiquadFilterValue = 0.0f;
    mMainSend = 0.0f;
    mPanMode = 0;
    mPanCurve = 0;
    mFxSend[0] = 0.0f;
    mFxSend[1] = 0.0f;
    mFinalizedEvent.signal();
}
