#include "Library/SndSoftwareReverb.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Lays out the lines in the work buffer: one half of it for each of the two channels.
// How many frames of the sound processor (4.888 ms, 160 samples) a time takes. The game takes at least 4.888 ms,
// but the console rounds toward zero, and so that comes out as no frame at all.
static s32 framesOf(u32 milliSeconds)
{
    return milliSeconds > 4.888f ? (u32)(milliSeconds * 0.20458265f) : 0;
}

void nn::snd::SoftwareReverb::reset()
{
    mMaxEarlyReflectionTime = mParam.mEarlyReflectionTime;
    mMaxPreDelayTime = mParam.mPreDelayTime;
    mMaxFilterSize = mFilterSize;

    const s32 earlyLength = framesOf(mParam.mEarlyReflectionTime) * 160;
    const s32 preDelayLength = framesOf(mParam.mPreDelayTime) * 160;
    s32* line = (s32*)(mWorkBuffer + 31 & ~31);
    for (s32 channel = 0; channel < 2; channel++) {
        mEarlyLines[channel] = line;
        line += earlyLength;
        mPreDelayLines[channel] = line;
        line += preDelayLength;
        mCombLines[channel][0] = line;
        line += mFilterSize.mCombLengths[0];
        mCombLines[channel][1] = line;
        line += mFilterSize.mCombLengths[1];
        mAllPassLines[channel] = line;
        line += mFilterSize.mAllPassLength;
    }
    updateCoefs();
    mIsInitialized = true;
}

void nn::snd::SoftwareReverb::process(nn::snd::AuxBusData* samples)
{
    s32 channels[9];
    if (!mIsInitialized) return;
    channels[0] = (s32)samples->mFrontLeft;
    channels[1] = (s32)samples->mFrontRight;
    channels[2] = (s32)samples->mRearLeft;
    channels[3] = (s32)samples->mRearRight;
    s32 channels2 = 0;
    channels[5] = channels2;
    do {
        s32 v = (s32)((u8*)this + channels2 * 4);
        channels[4] = v;
        s32 v2 = (s32)((u8*)this + channels[5] * 8);
        s32 allPassLine = field<s32>(v, 0x7C) + (mAllPassPosition << 2);
        s32 combLine2 = field<s32>(v2, 0x60) + (mCombPositions[1] << 2);
        s32 filterState = field<s32>(v, 0xD0);
        s32 sample = channels[channels[5]];
        s32 earlyLine = field<s32>(v, 0x3C) + (mEarlyPosition << 2);
        s32 i = 0;
        s32 preDelayLine = field<s32>(v, 0x4C) + (mPreDelayPosition << 2);
        s32 combLine = field<s32>(v2, 0x5C) + (mCombPositions[0] << 2);
        do {
            s32 input = field<s32>(sample, 0x0);
            s32 delayed = field<s32>(preDelayLine, 0x0);
            i++;
            field<s32>(preDelayLine, 0x0) = input;
            preDelayLine += 4;
            s32 comb = field<s32>(combLine, 0x0);
            s32 v13 = (comb < 0 ? -comb : comb) * mCombGains[0] >> 7;
            if (comb < 0) v13 = -v13;
            field<s32>(combLine, 0x0) = v13 + delayed;
            combLine += 4;
            s32 comb2 = field<s32>(combLine2, 0x0);
            s32 v15 = (comb2 < 0 ? -comb2 : comb2) * mCombGains[1] >> 7;
            if (comb2 < 0) v15 = -v15;
            field<s32>(combLine2, 0x0) = delayed + v15;
            combLine2 += 4;
            s32 allPassGain = mAllPassGain;
            s32 allPass = field<s32>(allPassLine, 0x0);
            s32 v17 = (allPass < 0 ? -allPass : allPass) * allPassGain >> 7;
            if (allPass < 0) v17 = -v17;
            s32 v18 = v17 + (comb - comb2);
            s32 v19 = v18;
            field<s32>(allPassLine, 0x0) = v18;
            allPassLine += 4;
            if (v19 < 0) v18 = -v18;
            s32 v20 = v18 * allPassGain >> 7;
            if (v19 < 0) v20 = -v20;
            s32 inputCoef = mInputCoef;
            s32 early = field<s32>(earlyLine, 0x0);
            s32 earlyGain = mEarlyGain;
            s32 dampingCoef = mDampingCoef;
            field<s32>(earlyLine, 0x0) = input;
            earlyLine += 4;
            filterState = filterState * dampingCoef + inputCoef * (allPass - v20) >> 7;
            field<s32>(sample, 0x0) = mFusedGain * filterState + early * earlyGain >> 7;
            sample += 4;
        } while (i < 0xA0);
        channels[5]++;
        field<s32>(channels[4], 0xD0) = filterState;
        channels2 = channels[5];
    } while (channels2 < 2);
    s32 v22 = mEarlyPosition + 0xA0;
    s32 v23 = mEarlyLength;
    mEarlyPosition = v22;
    if (v22 >= v23) mEarlyPosition = 0;
    s32 v24 = mPreDelayPosition + 0xA0;
    s32 v25 = mPreDelayLength;
    mPreDelayPosition = v24;
    if (v24 >= v25) mPreDelayPosition = 0;
    s32 v26 = mCombPositions[0] + 0xA0;
    s32 v27 = mCombLengths[0];
    mCombPositions[0] = v26;
    if (v26 >= v27) mCombPositions[0] = 0;
    s32 v28 = mCombPositions[1] + 0xA0;
    s32 v29 = mCombLengths[1];
    mCombPositions[1] = v28;
    if (v28 >= v29) mCombPositions[1] = 0;
    s32 v30 = mAllPassPosition + 0xA0;
    s32 v31 = mAllPassLength;
    mAllPassPosition = v30;
    if (v30 >= v31) mAllPassPosition = 0;
}

// Works out the lengths of the lines and the gains from mParam, and starts with silence.
void nn::snd::SoftwareReverb::updateCoefs()
{
    mEarlyLength = framesOf(mParam.mEarlyReflectionTime) * 160;
    mEarlyPosition = 0;
    mPreDelayLength = framesOf(mParam.mPreDelayTime) * 160;
    mPreDelayPosition = 0;

    // A comb filter's echo is 60 dB lower after the fused time, whatever its length.
    const f32 fusedSamples = (u32)mParam.mFusedTime * 0.001f * 32728.0f;
    mCombLengths[0] = mFilterSize.mCombLengths[0];
    mCombLengths[1] = mFilterSize.mCombLengths[1];
    for (s32 i = 0; i < 2; i++) {
        mCombPositions[i] = 0;
        mCombGains[i] = (s32)(powf(10.0f, mCombLengths[i] * -3.0f / fusedSamples) * 128.0f);
    }

    mAllPassLength = mFilterSize.mAllPassLength;
    mAllPassPosition = 0;
    mAllPassGain = (s32)(mParam.mColoration * 128.0f);
    mFusedGain = (s32)(mParam.mFusedGain * 128.0f);
    mEarlyGain = (s32)(mParam.mEarlyGain * 128.0f);

    const f32 damping = mParam.mDamping > 0.95f ? 0.95f : mParam.mDamping;
    if (mParam.mUsesHighPassDamping) {
        mInputCoef = (s32)((damping - 1.0f) * 128.0f);
        mDampingCoef = (s32)(damping * -128.0f);
    } else {
        mInputCoef = (s32)((1.0f - damping) * 128.0f);
        mDampingCoef = (s32)(damping * 128.0f);
    }
    __aeabi_memclr((void*)mWorkBuffer, mWorkBufferSize);
}
