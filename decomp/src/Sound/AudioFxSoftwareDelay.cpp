#include "Sound/AudioFxSoftwareDelay.hpp"

#include "Library/SndSoftwareDelay.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxNwDelay.hpp"
#include "Types.hpp"

bool sead::AudioFxSoftwareDelay::assignWorkBuffer(s32 buffer, s32 size)
{
    return mEffect->assignWorkBuffer(buffer, size);
}

bool nn::snd::SoftwareDelay::assignWorkBuffer(s32 buffer, s32 size)
{
    s32 isAssigned;
    if (buffer != 0) {
        mWorkBuffer = buffer;
        mWorkBufferSize = size;
        isAssigned = 1;
    } else {
        isAssigned = 0;
    }
    return isAssigned;
}

void sead::AudioFxSoftwareDelay::releaseWorkBuffer()
{
    mEffect->releaseWorkBuffer();
}

void nn::snd::SoftwareDelay::releaseWorkBuffer()
{
    mWorkBuffer = 0;
}

s32 sead::AudioFxSoftwareDelay::getWorkBufferSize()
{
    return mEffect->getWorkBufferSize();
}

s32 nn::snd::SoftwareDelay::getWorkBufferSize()
{
    s32 lineFrames = mDelayFrames * mChannelNum;
    return lineFrames * 0x280 + 32;
}

void nn::snd::SoftwareDelay::finalize()
{
    if (mIsInitialized) {
        mIsInitialized = false;
        mParam.mDelayTime = 0;
        mParam.mFeedbackGain = 0.0f;
        mParam.mDamping = 0.0f;
        field<s32>(this, 0x10) = 0;
        s32 channelNum = mChannelNum;
        if (channelNum != 0) {
            s32 i = 0;
            do {
                s32 v = (s32)((u8*)this + i * 4);
                channelNum--;
                i++;
                field<s32>(v, 0x1C) = 0;
            } while (channelNum != 0);
        }
    }
}

bool sead::AudioFxSoftwareDelay::setParam(nn::snd::DelayParam* param)
{
    mParam = param;
    return mEffect->setParam(param);
}

nn::snd::SoftwareDelay* sead::AudioFxSoftwareDelay::getEffect()
{
    return mEffect;
}

nn::snd::DelayParam* sead::AudioFxSoftwareDelay::getParam()
{
    return mParam;
}
