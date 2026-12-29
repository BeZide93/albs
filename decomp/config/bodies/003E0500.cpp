// How many frames of the sound processor (4.888 ms, 160 samples) a time takes. The game takes at least 4.888 ms,
// but the console rounds toward zero, and so that comes out as no frame at all.
static s32 framesOf(u32 milliSeconds)
{
    return milliSeconds > 4.888f ? (u32)(milliSeconds * 0.20458265f) : 0;
}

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
