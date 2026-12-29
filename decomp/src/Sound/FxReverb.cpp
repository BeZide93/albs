#include "Sound/FxReverbParts.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Sound/FxReverb.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

// How many frames of 160 samples last so long. One takes 4.888 ms, which is also the least that counts; as the game rounds
// toward zero, that gives no frame at all.
static u32 getFrameNum(u32 time)
{
    f32 ms = (f32)time;
    return ms > 4.888f ? (u32)(ms * 0.20458265f) : 0;
}

bool nw::snd::FxReverb::initialize()
{
    mMaxEarlyReflectionTime = mParam.mEarlyReflectionTime;
    mMaxPreDelayTime = mParam.mPreDelayTime;
    mMaxFilterSize = mFilterSize;
    mIsMaxSurround = mParam.mIsSurround;

    u32 earlyLength = getFrameNum(mMaxEarlyReflectionTime) * 160;
    u32 preDelayLength = getFrameNum(mMaxPreDelayTime) * 160;
    s32* line = (s32*)(((u32)mWorkBuffer + 31) & ~31);
    for (s32 i = 0; i < mChannelNum; i++) {
        mEarlyLines[i] = line;
        line += earlyLength;
        mPreDelayLines[i] = line;
        line += preDelayLength;
        mCombLines[i][0] = line;
        line += mMaxFilterSize.mCombLengths[0];
        mCombLines[i][1] = line;
        line += mMaxFilterSize.mCombLengths[1];
        mAllPassLines[i] = line;
        line += mMaxFilterSize.mAllPassLength;
    }

    updateCoefs();
    mIsInitialized = true;
    return true;
}

void nw::snd::FxReverb::updateBuffer(s32 channelNum, nn::snd::AuxBusData* data, s32 sampleNum, f32 unused1, f32 unused2)
{
    s32 work[13];
    (f32&)work[11] = unused1;
    (f32&)work[12] = unused2;
    if (mIsInitialized) {
        s32 i = 0;
        s32 preDelayPosition = i;
        work[0] = (s32)data->mFrontLeft;
        s32 combPosition0 = i;
        s32 combPosition1 = i;
        work[1] = (s32)data->mFrontRight;
        s32 allPassPosition = i;
        work[2] = (s32)data->mRearLeft;
        work[3] = (s32)data->mRearRight;
        u8 channelNum2 = mChannelNum;
        s32 nextChannel = i;
        work[9] = i;
        if (channelNum2 > 0) {
            do {
                s32 channelBase = (s32)((u8*)this + nextChannel * 4);
                work[7] = channelBase;
                s32 j = 0;
                work[6] = field<s32>(channelBase, 0x44);
                s32 preDelayLine = field<s32>(channelBase, 0x54);
                combPosition0 = mCombPositions[0];
                combPosition1 = mCombPositions[1];
                preDelayPosition = mPreDelayPosition;
                allPassPosition = mAllPassPosition;
                i = mEarlyPosition;
                s32 dampedSample = field<s32>(channelBase, 0xD8);
                if (sampleNum > 0) {
                    s32 channel = work[9];
                    work[10] = (s32)((u8*)this + work[9] * 8);
                    s32 input = work[channel];
                    s32 output = input;
                    for (;;) {
                        s32 inputSample = field<s32>(input, j * 4);
                        s32 earlyLine = work[6];
                        s32 earlyGain = mEarlyGain;
                        s32 earlySample = field<s32>(earlyLine, i * 4);
                        field<s32>(earlyLine, i * 4) = inputSample;
                        s32 preDelayedSample = field<s32>(preDelayLine, preDelayPosition * 4);
                        field<s32>(preDelayLine, preDelayPosition * 4) = inputSample;
                        s32 combLine0 = field<s32>(work[10], 0x64);
                        s32 combSample0 = field<s32>(combLine0, combPosition0 * 4);
                        work[8] = earlySample * earlyGain;
                        s32 combGains = mCombGains[0];
                        s32 combFeedback0 = (combSample0 < 0 ? combGains * -combSample0 : combGains * combSample0) >> 7;
                        if (combSample0 < 0) combFeedback0 = -combFeedback0;
                        field<s32>(combLine0, combPosition0 * 4) = combFeedback0 + preDelayedSample;
                        s32 combLine1 = field<s32>(work[10], 0x68);
                        s32 combGains2 = mCombGains[1];
                        s32 combSample1 = field<s32>(combLine1, combPosition1 * 4);
                        field<s32>(combLine1, combPosition1 * 4) = preDelayedSample + (combSample1 >= 0 ? combGains2 * combSample1 >> 7 : -(combGains2 * -combSample1 >> 7));
                        s32 allPassGain = mAllPassGain;
                        i++;
                        preDelayPosition++;
                        combPosition0++;
                        s32 allPassLine = field<s32>(work[7], 0x84);
                        combPosition1++;
                        s32 allPassSample = field<s32>(allPassLine, allPassPosition * 4);
                        s32 allPassFeedback = (allPassSample < 0 ? -allPassSample * allPassGain : allPassSample * allPassGain) >> 7;
                        if (allPassSample < 0) allPassFeedback = -allPassFeedback;
                        s32 allPassInput = allPassFeedback + (combSample0 - combSample1);
                        field<s32>(allPassLine, allPassPosition * 4) = allPassInput;
                        allPassPosition++;
                        s32 inputCoef = mInputCoef;
                        s32 allPassForward = (allPassInput < 0 ? -allPassInput * allPassGain : allPassInput * allPassGain) >> 7;
                        if (allPassInput < 0) allPassForward = -allPassForward;
                        dampedSample = dampedSample * mDampingCoef + inputCoef * (allPassSample - allPassForward) >> 7;
                        field<s32>(output, j * 4) = mFusedGain * dampedSample + work[8] >> 7;
                        j++;
                        if (j >= sampleNum) break;
                        input = output;
                    }
                }
                field<s32>(work[7], 0xD8) = dampedSample;
                nextChannel = work[9] + 1;
                work[9] = nextChannel;
            } while (nextChannel < mChannelNum);
        }
        if ((u32)mEarlyLength <= (u32)i) {
            mEarlyPosition = 0;
        } else {
            mEarlyPosition = i;
        }
        if ((u32)mPreDelayLength <= (u32)preDelayPosition) {
            mPreDelayPosition = 0;
        } else {
            mPreDelayPosition = preDelayPosition;
        }
        if ((u32)mCombLengths[0] <= (u32)combPosition0) {
            mCombPositions[0] = 0;
        } else {
            mCombPositions[0] = combPosition0;
        }
        if ((u32)mCombLengths[1] <= (u32)combPosition1) {
            mCombPositions[1] = 0;
        } else {
            mCombPositions[1] = combPosition1;
        }
        if ((u32)mAllPassLength <= (u32)allPassPosition) {
            mAllPassPosition = 0;
        } else {
            mAllPassPosition = allPassPosition;
        }
    }
}

void nw::snd::FxReverb::updateCoefs()
{
    mEarlyLength = getFrameNum(mParam.mEarlyReflectionTime) * 160;
    mEarlyPosition = 0;
    mPreDelayLength = getFrameNum(mParam.mPreDelayTime) * 160;
    mPreDelayPosition = 0;

    f32 fusedSamples = (f32)mParam.mFusedTime * 0.001f * 32728.0f;
    mCombLengths[0] = mFilterSize.mCombLengths[0];
    mCombLengths[1] = mFilterSize.mCombLengths[1];
    for (s32 i = 0; i < 2; i++) {
        mCombPositions[i] = 0;
        mCombGains[i] = (s32)(powf(10.0f, (f32)mCombLengths[i] * -3.0f / fusedSamples) * 128.0f);
    }

    mAllPassLength = mFilterSize.mAllPassLength;
    mAllPassPosition = 0;
    mAllPassGain = (s32)(mParam.mColoration * 128.0f);
    mEarlyGain = (s32)(mParam.mEarlyGain * 128.0f);
    mFusedGain = (s32)(mParam.mFusedGain * 128.0f);

    f32 damping = mParam.mDamping;
    if (damping > 0.95f) damping = 0.95f;
    if (mParam.mUsesHighPassDamping) {
        mInputCoef = (s32)((damping - 1.0f) * 128.0f);
        mDampingCoef = (s32)(damping * -128.0f);
    } else {
        mInputCoef = (s32)((1.0f - damping) * 128.0f);
        mDampingCoef = (s32)(damping * 128.0f);
    }

    __aeabi_memclr(mWorkBuffer, mWorkBufferSize);
}

void nw::snd::FxReverb::finalize()
{
    if (mIsInitialized) {
        mIsInitialized = false;
        for (s32 channel = 0; mChannelNum > channel; channel++) {
            s32 lineBase = (s32)((u8*)this + channel * 4);
            s32 combLineBase = (s32)((u8*)this + channel * 8);
            field<s32>(lineBase, 0x44) = 0;
            field<s32>(lineBase, 0x54) = 0;
            field<s32>(combLineBase, 0x64) = 0;
            field<s32>(combLineBase, 0x68) = 0;
            field<s32>(lineBase, 0x84) = 0;
        }
    }
}

nw::snd::FxReverb::FxReverb()
{
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mParam.mEarlyReflectionTime = 0x3C;
    mParam.mFusedTime = 0xFA0;
    mParam.mPreDelayTime = 0x64;
    mParam.mColoration = 0.5f;
    mParam.mDamping = 0.4f;
    mParam.mFilterSize = &sDefaultNwReverbFilterSize;
    mParam.mEarlyGain = 0.6f;
    mParam.mFusedGain = 0.4f;
    mParam.mIsSurround = false;
    mParam.mUsesHighPassDamping = false;
    mWorkBuffer = NULL;
    s32 combLengths = sDefaultNwReverbFilterSize.mCombLengths[0];
    s32 combLengths2 = sDefaultNwReverbFilterSize.mCombLengths[1];
    s32 allPassLength = sDefaultNwReverbFilterSize.mAllPassLength;
    mEarlyGain = 0;
    mFilterSize.mCombLengths[0] = combLengths;
    mFusedGain = 0;
    mInputCoef = 0;
    mDampingCoef = 0;
    mFilterSize.mCombLengths[1] = combLengths2;
    mFilterSize.mAllPassLength = allPassLength;
    mMaxFilterSize.mCombLengths[0] = 0xBE0;
    mMaxFilterSize.mCombLengths[1] = 0xE60;
    mMaxFilterSize.mAllPassLength = 0x820;
    mChannelNum = 4;
    mIsInitialized = false;
    mEarlyLength = 0xA0;
    mEarlyPosition = 0;
    mPreDelayLength = 0xA0;
    mPreDelayPosition = 0;
    mCombLengths[0] = 0xA0;
    mCombPositions[0] = 0;
    mCombGains[0] = 0;
    mCombLengths[1] = 0xA0;
    mCombPositions[1] = 0;
    mCombGains[1] = 0;
    mAllPassLength = 0xA0;
    mAllPassPosition = 0;
    mAllPassGain = 0;
    mEarlyLines[0] = NULL;
    mPreDelayLines[0] = NULL;
    mCombLines[0][0] = NULL;
    mCombLines[0][1] = NULL;
    mAllPassLines[0] = NULL;
    unk94 = 0;
    mFilterStates[0] = 0;
    mEarlyLines[1] = NULL;
    mPreDelayLines[1] = NULL;
    mCombLines[1][0] = NULL;
    mCombLines[1][1] = NULL;
    mAllPassLines[1] = NULL;
    unk98 = 0;
    mFilterStates[1] = 0;
    mEarlyLines[2] = NULL;
    mPreDelayLines[2] = NULL;
    mCombLines[2][0] = NULL;
    mCombLines[2][1] = NULL;
    mAllPassLines[2] = NULL;
    unk9C = 0;
    mFilterStates[2] = 0;
    mEarlyLines[3] = NULL;
    mPreDelayLines[3] = NULL;
    mCombLines[3][0] = NULL;
    mCombLines[3][1] = NULL;
    mAllPassLines[3] = NULL;
    unkA0 = 0;
    mFilterStates[3] = 0;
}
