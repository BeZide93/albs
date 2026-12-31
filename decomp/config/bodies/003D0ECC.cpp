nn::cec::MessageBox::MessageBox(s32 a1)
    : mIsInitialized(false),
      mIsInboxInfoCached(false),
      mIsOutboxInfoCached(false)
{
    sIsCecInboxAllocated = false;
    sIsCecOutboxAllocated = false;
    memset(&mCachedInboxInfo, 0, sizeof(mCachedInboxInfo));
    memset(&mCachedOutboxInfo, 0, sizeof(mCachedOutboxInfo));
    if (a1 != 0) return;

    mInboxInfo.mMagic = 0x6262;
    mOutboxInfo.mMagic = 0x6262;
    mOutboxIndexMagic = 0x6767;
    mTitleId = 0;
    nn::cec::isInitialized();
    mIsEulaCheckSkipped = func_003D0FD8() != 0;
    mIsInitialized = true;
}
