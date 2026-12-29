// How much is left of a heap from the next multiple of 128 on; where it stands now is marked.
static s32 markRest(VramHeap* heap)
{
    const s32 position = heap->mPosition;
    heap->mMark = position;
    const u32 start = (position < 0 ? position - 127 : position + 127) / 128 * 128;
    const u32 end = heap->mStart + heap->mSize;
    return start < end ? end - start : 0;
}

VramHeapSet::VramHeapSet()
    : mIndex(0)
{
    VramHeap* heapA = sGfxMemoryMgr->mHeapA;
    createHeapA(heapA, markRest(heapA));
    VramHeap* heapB = sGfxMemoryMgr->mHeapB;
    createHeapB(heapB, markRest(heapB));

    mIndex = 0;
    sGfxMemoryMgr->mCurrentHeapA = mPairs[safeIndex(mIndex, 7)].mHeapA;
    sGfxMemoryMgr->mCurrentHeapB = mPairs[safeIndex(mIndex, 7)].mHeapB;
}
