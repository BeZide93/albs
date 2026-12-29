#include "Library/SndFxReverb.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndVoiceManager.hpp"
#include "Library/Sound/FxReverbFilterSize.hpp"
#include "Sound/AudioFxDspReverb.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

s32 nn::snd::FxReverbParam::getWorkBufferSize()
{
    nn::snd::FxReverbFilterSize* filterSize = mFilterSize;
    s32 earlyFrames = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(mEarlyReflectionTime * 0x3E8))) >> 32) >> 0xC;
    s32 v2 = mPreDelayTime * 0x3E8;
    if (earlyFrames < 1) earlyFrames = 1;
    s32 preDelayFrames = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)v2)) >> 32) >> 0xC;
    if (preDelayFrames < 1) preDelayFrames = 1;
    if (!filterSize) filterSize = &sDefaultFxReverbFilterSize;
    return filterSize->mAllPassLength + (filterSize->mCombLengths[0] + filterSize->mCombLengths[1]) + (preDelayFrames + earlyFrames) * 0xA0 << 3;
}

bool nn::snd::FxReverb::attach(s8 bus)
{
    if (!mIsBufferAssigned || mBus != -1 || (bus != 0 && bus != 1)) return false;
    bool isAcquired = nn::snd::FxManager::getInstance()->acquire(1, bus);
    if (isAcquired) {
        isAcquired = true;
        mBus = bus;
    }
    return isAcquired;
}

bool nn::snd::FxReverb::setEnabled(bool isEnabled)
{
    nn::snd::FxReverbConfig config;
    s8 bus = mBus;
    if ((bus != 0 && bus != 1) || mBuffer == 0 || mBufferSize == 0) return false;
    config.mIsEnabled = isEnabled;
    config.mDirtyFlags = 1;
    s8 bus2 = mBus;
    bool isSent = nn::snd::FxManager::getInstance()->setReverb(bus2, &config);
    if ((isEnabled & ~isSent) == 0) mIsEnabled = isEnabled;
    if (!mIsEnabled) mDisableFrame = sDspInterface.mFrameCount;
    return isSent;
}
