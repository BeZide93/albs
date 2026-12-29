ArchiveResource* GameResourceMgr::loadArchive(GameLoadArg* arg, sead::Heap* workHeap)
{
    enum { cDefaultWorkSize = 0x50000, cWorkAlignment = 128, cReservedSize = 0x381 };
    sead::Heap* const cUnchanged = (sead::Heap*)1;

    GameLoadArg loadArg = *arg;

    // The buffer for unpacking: what the heap for it has left, or a small one.
    u32 workSize = cDefaultWorkSize;
    u8* workBuffer = NULL;
    if (workHeap != NULL) {
        u32 freeSize = (workHeap->getMaxAllocatableSize(cWorkAlignment) - cReservedSize) & ~(cWorkAlignment - 1);
        if (freeSize > cDefaultWorkSize) {
            workSize = freeSize;
            workBuffer = new (workHeap, -cWorkAlignment) u8[workSize];
        }
    }
    if (workSize == cDefaultWorkSize) workBuffer = new (loadArg.mInstanceHeap, -cWorkAlignment) u8[workSize];

    sead::SZSDecompressor decompressor(workSize, workBuffer);
    ArchiveResourceFactory factory;
    factory.mListNode.mPrev = NULL;
    factory.mListNode.mNext = NULL;
    factory.mListObject = &factory;
    factory.mList = 0;
    loadArg.mFactory = &factory;

    mCriticalSection.lock();
    sead::Heap* previousHeap = loadArg.mInstanceHeap != NULL ? sHeapMgr->setCurrentHeap(loadArg.mInstanceHeap) : cUnchanged;
    ArchiveResource* archive = sead::DynamicCast<ArchiveResource>(sResourceMgr->tryLoad(&loadArg, "sharc", &decompressor));
    deleteObject(workBuffer);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    mCriticalSection.unlock();
    return archive;
}
