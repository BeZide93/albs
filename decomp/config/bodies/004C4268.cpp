SaveMgr::SaveMgr()
    : mThread(NULL), mFile(NULL), mWasCreated(false), mIsMounted(false), mNeedsLoad(false), mSavedLifeMax(0), mFileNum(0),
      mState(cSaveState_None), mKeepsLastFile(false), mLastSaveFrame(0)
{
    initializeCrc32Table();
    sead::TickTime now;
    s32 high;
    s32 low = svc<0x28, 0>(high);
    now.mTick = join(low, high);
    sGlobalRandom->init((u32)now.mTick, 0x67, (u32)(now.mTick >> 32), 0x11);
    mFile = &mSaveData.mFiles[mFileNum];
}
