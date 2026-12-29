#include "Library/SndSoftwareDelay.hpp"

#include "Raw.hpp"
#include "Sound/AudioFxNwDelay.hpp"
#include "Types.hpp"

extern u8 data_006EFD70[];

bool nn::snd::SoftwareDelay::setParam(nn::snd::DelayParam* param)
{
    f32 damping = param->mDamping;
    if (!(damping < 0.0f) && damping <= 1.0f) {
        f32 feedbackGain = param->mFeedbackGain;
        if (!(feedbackGain < 0.0f) && feedbackGain <= 1.0f && (mIsInitialized != 1 || ((u32)param->mDelayTime <= (u32)mMaxDelayTime && (mIsMaxSurround || param->mIsSurround != 1)))) {
            s32 v = (s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(param->mDelayTime * 0x3E8))) >> 32);
            mDelayFrames = (u32)v >> 0xC;
            if ((s32)((u32)v >> 0xC) == 0) mDelayFrames = 1;
            mChannelNum = !param->mIsSurround ? 2 : 4;
            mFeedbackCoef = toInt(param->mFeedbackGain * 128.0f);
            f32 damping2 = param->mDamping;
            if (damping2 > 0.95f) damping2 = 0.95f;
            mInputCoef = toInt((1.0f - damping2) * 128.0f);
            mDampingCoef = toInt(damping2 * 128.0f);
            s32 delayTime = param->mDelayTime;
            f32 feedbackGain2 = param->mFeedbackGain;
            f32 damping3 = param->mDamping;
            field<s32>(this, 0x10) = field<s32>(param, 0xC);
            mParam.mDelayTime = delayTime;
            mParam.mFeedbackGain = feedbackGain2;
            mParam.mDamping = damping3;
            return true;
        }
    }
    return false;
}

nn::snd::SoftwareDelay::SoftwareDelay()
{
    field<s32>(this, 0x0) = (s32)data_006EFD70;
    mParam.mDelayTime = 0xFA;
    mParam.mFeedbackGain = 0.4f;
    mParam.mDamping = 0.5f;
    mParam.mIsSurround = false;
    mWorkBuffer = 0;
    mWorkBufferSize = 0;
    mCurrentFrame = 0;
    mFeedbackCoef = 0;
    mInputCoef = 0x10000;
    s32 i = 4;
    mDampingCoef = 0;
    mChannelNum = i;
    s32 j = 0;
    mIsInitialized = false;
    do {
        s32 v = (s32)((u8*)this + j * 4);
        i--;
        j++;
        field<s32>(v, 0x1C) = 0;
    } while (i != 0);
    s32 channelNum = mChannelNum;
    if (channelNum != 0) {
        s32 k = 0;
        do {
            s32 v2 = (s32)((u8*)this + k * 4);
            channelNum--;
            k++;
            field<s32>(v2, 0x2C) = 0;
        } while (channelNum != 0);
    }
}
