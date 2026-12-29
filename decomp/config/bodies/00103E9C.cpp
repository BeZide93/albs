GameResourceMgr::GameResourceMgr()
    : mStageSide(0), mLevel(0), mCurrentHeap(NULL), mCurrentResources(NULL), mVramHeaps(NULL), mFileDevice(NULL)
{
    for (s32 i = 0; i < 7; ++i) mArchives[i] = NULL;

    sead::RomFileDevice* romDevice = new sead::RomFileDevice();
    AnyFileDevice* fileDevice = new AnyFileDevice(1, NULL, 4);
    mFileDevice = fileDevice;
    fileDevice->addDevice(romDevice);

    mVramHeaps = new VramHeapSet();

    sead::Heap* heap = sead::ExpHeap::tryCreate(0x1A60000, "Res:Root", NULL, 1, false);
    mLevels[safeIndex(mLevel, 7)].mHeap = heap;
    mCurrentHeap = heap;
    mLevels[safeIndex(mLevel, 7)].mResources.mPtrNum = 0;
    mCurrentResources = &mLevels[safeIndex(mLevel, 7)].mResources;
}
