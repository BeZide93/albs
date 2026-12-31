void CapFaderUraOmote::onFadeChange(s32* change)
{
    if (*change == 2) {
        sead::Heap* const cUnchanged = (sead::Heap*)1;
        sead::Heap* heap = mCapture->start(mTiming, mCaptureKind, mAllocatesTextures);
        sead::Heap* previousHeap = heap != NULL ? sHeapMgr->setCurrentHeap(heap) : cUnchanged;
        loadResources(heap);
        mCapture->adjustHeap();
        if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    }
    vcall<void>(this, 0x80, change); // onCaptureFadeChange
}
