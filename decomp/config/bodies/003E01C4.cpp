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
