#include "Sound/AudioFxDspReverb.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndFxReverb.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

bool sead::AudioFxDspReverb::assignWorkBuffer(s32 buffer, s32 size)
{
    return mEffect->assignWorkBuffer(buffer, size);
}

bool nn::snd::FxReverb::assignWorkBuffer(s32 buffer, s32 size)
{
    s32 isAssigned;
    if (mIsBufferAssigned || buffer == 0 || size == 0) return false;
    if (mBuffer == 0 && (u32)buffer >= 0x14000000 && (u32)(buffer + size) < 0x1C000000) {
        mBufferSize = size;
        mBuffer = buffer;
        mPhysicalAddress = buffer + 0xC000000;
        isAssigned = 1;
        mIsBufferAssigned = true;
    } else {
        isAssigned = 0;
    }
    return isAssigned;
}

// The DSP may go on using the work buffer for two more frames after the effect was turned off.
bool nn::snd::FxReverb::isInUse()
{
    if (mIsEnabled || (sDspInterface.mIsInitialized && (s8)(sDspInterface.mFrameCount - mDisableFrame) <= 2)) return true;
    return false;
}

s32 sead::AudioFxDspReverb::getWorkBufferSize()
{
    return mEffect->mParam->getWorkBufferSize();
}

void sead::AudioFxDspReverb::releaseWorkBuffer()
{

}

bool sead::AudioFxDspReverb::setParam(nn::snd::FxReverbParam* param)
{
    mParam = param;
    mEffect->mParam = param;
    return true;
}

nn::snd::FxReverb* sead::AudioFxDspReverb::getEffect()
{
    return mEffect;
}

nn::snd::FxReverbParam* sead::AudioFxDspReverb::getParam()
{
    return mParam;
}
