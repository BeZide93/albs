#include "Library/SndFxDelay.hpp"
#include "Library/SndVoiceManager.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxDspDelay.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

bool nn::snd::FxDelay::setParam(nn::snd::FxDelayParam* param)
{
    nn::snd::FxDelayConfig config;
    s8 bus = mBus;
    if ((bus == 0 || bus == 1) && mBuffer != 0) {
        s32 bufferSize = mBufferSize;
        if (bufferSize != 0) {
            f32 lowPassFreq = param->mLowPassFreq;
            if (!(lowPassFreq < 0.0f) && lowPassFreq <= 1.0f) {
                f32 feedbackGain = param->mFeedbackGain;
                if (!(feedbackGain < 0.0f) && feedbackGain <= 1.0f) {
                    s32 v = (s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(param->mDelayTime * 0x3E8))) >> 32);
                    bool isSurround = param->mIsSurround;
                    s32 delayFrames = (u32)v >> 0xC;
                    if (delayFrames == 0) delayFrames = 1;
                    s32 channelNum = isSurround ? 4 : 2;
                    if ((u32)bufferSize >= (u32)(channelNum * delayFrames * 0x280)) {
                        config.mDelayFrames = delayFrames;
                        config.mChannelNum = channelNum;
                        config.mFeedbackGain = toUInt(param->mFeedbackGain * 128.0f);
                        f32 lowPassFreq2 = param->mLowPassFreq;
                        config.mDirtyFlags = 4;
                        if (lowPassFreq2 > 0.95f) lowPassFreq2 = 0.95f;
                        config.mLowPassCoefs[0] = toInt((1.0f - lowPassFreq2) * 128.0f);
                        config.mLowPassCoefs[1] = toInt(lowPassFreq2 * 128.0f);
                        __aeabi_memclr((void*)mBuffer, mBufferSize);
                        nn::dsp::flushDataCache(mBuffer, mBufferSize);
                        s8 bus2 = mBus;
                        return nn::snd::FxManager::getInstance()->setDelay(bus2, &config);
                    }
                }
            }
        }
    }
    return false;
}

nn::snd::FxDelay::FxDelay()
{
    mBuffer = 0;
    mPhysicalAddress = 0;
    mBufferSize = 0;
    mIsBufferAssigned = false;
    mBus = 0xFF;
    mIsEnabled = false;
    mDisableFrame = 0;
}
