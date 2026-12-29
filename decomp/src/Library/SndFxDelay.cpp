#include "Library/SndFxDelay.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndVoiceManager.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxDspDelay.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

s32 nn::snd::FxDelayParam::getWorkBufferSize()
{
    bool isSurround = mIsSurround;
    s32 v = (s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(mDelayTime * 0x3E8))) >> 32);
    s32 delayFrames = (u32)v >> 0xC;
    if (delayFrames == 0) delayFrames = 1;
    s32 bufferFrames = (isSurround ? 4 : 2) * delayFrames;
    return bufferFrames * 0x280;
}

bool nn::snd::FxDelay::attach(s8 bus)
{
    nn::snd::FxDelayConfig config;
    bool v;
    if (!mIsBufferAssigned || mBus != -1 || (bus != 0 && bus != 1)) {
        v = false;
    } else {
        v = nn::snd::FxManager::getInstance()->acquire(0, bus);
        if (v) {
            s32 physicalAddress = mPhysicalAddress;
            config.mDirtyFlags = 2;
            config.mBufferAddress = ror(physicalAddress, 16);
            bool isSent = nn::snd::FxManager::getInstance()->setDelay(bus, &config);
            if (isSent) mBus = bus;
            return isSent;
        }
    }
    return v;
}

bool nn::snd::FxDelay::setEnabled(bool isEnabled)
{
    nn::snd::FxDelayConfig config;
    s8 bus = mBus;
    if ((bus != 0 && bus != 1) || mBuffer == 0 || mBufferSize == 0) return false;
    config.mIsEnabled = isEnabled;
    config.mDirtyFlags = 1;
    s8 bus2 = mBus;
    bool isSent = nn::snd::FxManager::getInstance()->setDelay(bus2, &config);
    if ((isEnabled & ~isSent) == 0) mIsEnabled = isEnabled;
    if (!mIsEnabled) mDisableFrame = sDspInterface.mFrameCount;
    return isSent;
}
