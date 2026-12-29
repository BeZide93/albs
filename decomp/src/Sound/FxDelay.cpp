#include "Sound/FxDelayParts.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Raw.hpp"
#include "Sound/FxDelay.hpp"
#include "Types.hpp"

bool nw::snd::FxDelay::initialize()
{
    s32 isInitialized;
    if (mIsInitialized) {
        isInitialized = 0;
    } else {
        mMaxDelayTime = mParam.mDelayTime;
        mIsMaxSurround = mParam.mIsSurround;
        u32 delayFrames = mDelayFrames;
        s32 channelNum = mChannelNum;
        s32 lineMemory = (s32)((u8*)mWorkBuffer + 0x1F) & ~0x1F;
        if (channelNum != 0) {
            s32 i = 0;
            do {
                s32 line = delayFrames * 0x280 * i + lineMemory;
                s32 lineBase = (s32)((u8*)this + i * 4);
                channelNum--;
                i++;
                field<s32>(lineBase, 0x24) = line;
            } while (channelNum != 0);
        }
        mCurrentFrame = 0;
        __aeabi_memclr(mWorkBuffer, mWorkBufferSize);
        s32 channelNum2 = mChannelNum;
        if (channelNum2 != 0) {
            s32 j = 0;
            do {
                s32 historyBase = (s32)((u8*)this + j * 4);
                channelNum2--;
                j++;
                field<s32>(historyBase, 0x34) = 0;
            } while (channelNum2 != 0);
        }
        isInitialized = 1;
        mIsInitialized = isInitialized;
    }
    return isInitialized;
}

void nw::snd::FxDelay::updateBuffer(s32 channelNum, nn::snd::AuxBusData* data, s32 sampleNum)
{
    s32* channelSamples[5];
    if (mIsInitialized) {
        s32 i = 0;
        channelSamples[0] = data->mFrontLeft;
        channelSamples[1] = data->mFrontRight;
        channelSamples[2] = data->mRearLeft;
        channelSamples[3] = data->mRearRight;
        u32 currentFrame = mCurrentFrame;
        if (mChannelNum != 0) {
            do {
                s32 channelBase = (s32)((u8*)this + i * 4);
                s32 samples = (s32)channelSamples[i];
                s32 delayLine = field<s32>(channelBase, 0x24);
                s32 linePosition = currentFrame * 0xA0;
                s32 j = 0;
                if (sampleNum != 0) {
                    do {
                        s32 delayedSample = field<s32>(delayLine, linePosition * 4);
                        s32 feedbackCoef = mFeedbackCoef;
                        s32 inputSample = field<s32>(samples, j * 4);
                        s32 feedback = (delayedSample < 0 ? feedbackCoef * -delayedSample : feedbackCoef * delayedSample) >> 7;
                        s32 dampedPart = mDampingCoef * field<s32>(channelBase, 0x34);
                        s32 inputCoef = mInputCoef;
                        if (delayedSample < 0) feedback = -feedback;
                        s32 lineSample = inputCoef * (inputSample - feedback) + dampedPart >> 7;
                        field<s32>(channelBase, 0x34) = lineSample;
                        field<s32>(delayLine, linePosition * 4) = lineSample;
                        field<s32>(samples, j * 4) = delayedSample;
                        j++;
                        linePosition++;
                    } while ((u32)j < (u32)sampleNum);
                }
                i++;
            } while ((u32)i < mChannelNum);
        }
        s32 nextFrame = (s32)mCurrentFrame + 1;
        u32 delayFrames = mDelayFrames;
        mCurrentFrame = nextFrame;
        if (delayFrames <= (u32)nextFrame) mCurrentFrame = 0;
    }
}

void nw::snd::FxDelay::finalize()
{
    if (mIsInitialized) {
        mIsInitialized = false;
        mParam.mDelayTime = 0;
        mParam.mFeedbackGain = 0.0f;
        mParam.mDamping = 0.0f;
        field<s32>(this, 0x18) = 0;
        s32 channelNum = mChannelNum;
        if (channelNum != 0) {
            s32 i = 0;
            do {
                s32 lineBase = (s32)((u8*)this + i * 4);
                channelNum--;
                i++;
                field<s32>(lineBase, 0x24) = 0;
            } while (channelNum != 0);
        }
    }
}

nw::snd::FxDelay::FxDelay()
{
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mParam.mDelayTime = 0xFA;
    mParam.mFeedbackGain = 0.4f;
    mParam.mDamping = 0.5f;
    mParam.mIsSurround = false;
    mWorkBuffer = NULL;
    mWorkBufferSize = 0;
    mCurrentFrame = 0;
    mFeedbackCoef = 0;
    mInputCoef = 0x10000;
    mDampingCoef = 0;
    mChannelNum = 4;
    mIsInitialized = false;
    s32 channelNum = mChannelNum;
    s32 i = 0;
    do {
        s32 lineBase = (s32)((u8*)this + i * 4);
        channelNum--;
        i++;
        field<s32>(lineBase, 0x24) = 0;
    } while (channelNum != 0);
    s32 channelNum2 = mChannelNum;
    if (channelNum2 != 0) {
        s32 j = 0;
        do {
            s32 historyBase = (s32)((u8*)this + j * 4);
            channelNum2--;
            j++;
            field<s32>(historyBase, 0x34) = 0;
        } while (channelNum2 != 0);
    }
}
