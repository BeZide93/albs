#include "Sound/AudioFxSoftwareReverb.hpp"

#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool sead::AudioFxSoftwareReverb::assignWorkBuffer(s32 buffer, s32 size)
{
    return mEffect->assignWorkBuffer(buffer, size);
}

bool nn::snd::SoftwareReverb::assignWorkBuffer(s32 buffer, s32 size)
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

void sead::AudioFxSoftwareReverb::releaseWorkBuffer()
{
    mEffect->releaseWorkBuffer();
}

void nn::snd::SoftwareReverb::releaseWorkBuffer()
{
    mWorkBuffer = 0;
}

s32 sead::AudioFxSoftwareReverb::getWorkBufferSize()
{
    return mEffect->getWorkBufferSize();
}

s32 nn::snd::SoftwareReverb::getWorkBufferSize()
{
    s32 earlyReflectionTime = mParam.mEarlyReflectionTime;
    f32 x = 4.888f;
    s32 earlyFrames = toUInt(((f32)(u32)earlyReflectionTime > 4.888f ? (f32)(u32)earlyReflectionTime : x) * 0.20458265f);
    s32 preDelayTime = mParam.mPreDelayTime;
    s32 combLengths = mFilterSize.mCombLengths[0];
    s32 combLengths2 = mFilterSize.mCombLengths[1];
    s32 allPassLength = mFilterSize.mAllPassLength;
    if ((f32)(u32)preDelayTime > 4.888f) x = (f32)(u32)preDelayTime;
    s32 preDelayFrames = toUInt(x * 0.20458265f);
    return ((combLengths2 << 2) + (earlyFrames * 0x280 + preDelayFrames * 0x280 + (combLengths << 2)) + (allPassLength << 2)) * 2 + 32;
}

void nn::snd::SoftwareReverb::finalize()
{
    if (mIsInitialized) {
        mIsInitialized = false;
        mEarlyLines[0] = NULL;
        mPreDelayLines[0] = NULL;
        mCombLines[0][0] = NULL;
        mCombLines[0][1] = NULL;
        mAllPassLines[0] = NULL;
        mEarlyLines[1] = NULL;
        mPreDelayLines[1] = NULL;
        mCombLines[1][0] = NULL;
        mCombLines[1][1] = NULL;
        mAllPassLines[1] = NULL;
    }
}

bool sead::AudioFxSoftwareReverb::setParam(nn::snd::ReverbParam* param)
{
    mParam = param;
    return mEffect->setParam(param);
}

nn::snd::SoftwareReverb* sead::AudioFxSoftwareReverb::getEffect()
{
    return mEffect;
}

nn::snd::ReverbParam* sead::AudioFxSoftwareReverb::getParam()
{
    return mParam;
}
