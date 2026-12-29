void sead::UnitHeap::freeAll()
{
    enum { cFlag_IsLockEnabled = 1 };

    sead::CriticalSection* criticalSection = NULL;
    if (mFlags & cFlag_IsLockEnabled) {
        criticalSection = &mCriticalSection;
        criticalSection->lock();
    }

    dispose(NULL, NULL);

    // All units are free again: each says where the next one is.
    s32 unitNum = mUnitAreaSize / mUnitSize;
    s32 unitWords = (s32)mUnitSize / 4;
    void** units = (void**)mUnitStart;
    mFreeSize = unitNum * mUnitSize;
    mFreeList = units;
    for (s32 i = 0; i < unitNum - 1; i++) units[i * unitWords] = &units[(i + 1) * unitWords];
    units[(unitNum - 1) * unitWords] = NULL;
    mFirstUnit = units;

    if (criticalSection != NULL) criticalSection->unlock();
}
