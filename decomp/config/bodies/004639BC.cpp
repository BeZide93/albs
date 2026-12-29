void CollectContents::createLayout()
{
    sead::Heap* heap = sMenuMgr->mBottomSlot.mHeap;
    sead::Heap* oldHeap = heap ? sHeapMgr->setCurrentHeap(heap) : (sead::Heap*)1;
    sAreTextCommandsDynamic = true;
    init(sCollectContentsLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mPriority = 0x43;
    for (s32 i = 0; i < 26; i++) mIcons[i] = new CollectIcon(mLayout, i);
    mLoadState = cCollectLoadState_Ready;
    mLoadThread->requestQuit();
    delete mLoadThread;
    sAreTextCommandsDynamic = false;
    if (oldHeap != (sead::Heap*)1) sHeapMgr->setCurrentHeap(oldHeap);
}
