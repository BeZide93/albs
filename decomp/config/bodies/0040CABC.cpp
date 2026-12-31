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
