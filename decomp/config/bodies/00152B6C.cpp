static CrossHeapAllocator createCecAllocator()
{
    CrossHeapAllocator allocator;
    allocator.mHeap = sead::ExpHeap::tryCreate(0x28000, "CecHeap", NULL, 1, false);
    return allocator;
}

CrossMgr::CrossMgr(ShadowLinkList* list, CrossIcons* icons, bool a3)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mIcons(icons), unk14(a3), mAllocator(createCecAllocator())
{
    mReceived = mReceivedPackets;
    mReceivedNumMax = 20;
    mFirstReceived = 0;
    mReceivedNum = 0;
    mRegisterResult = 1;
    mPacketToSend = NULL;
    mReceiveNumMax = 0;
    mBoxResult = cCrossBoxResult_Ok;
    mHeap = sead::ExpHeap::tryCreate(0x5000, "CrossHeap", NULL, 1, false);
    mThread = new (mHeap, 4) CrossThread(mHeap, this);
}
