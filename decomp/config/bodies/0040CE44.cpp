// How many frames of 160 samples last so long. One takes 4.888 ms, which is also the least that counts; as the game rounds
// toward zero, that gives no frame at all.
static u32 getFrameNum(u32 time)
{
    f32 ms = (f32)time;
    return ms > 4.888f ? (u32)(ms * 0.20458265f) : 0;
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
