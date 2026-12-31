extern const s32 data_006F6974[];

sead::AudioDataHeap::AudioDataHeap(s32 size, sead::Heap* heap) : mBuffer(NULL), mDataMgr(NULL), mArchive(NULL)
{
    field<const s32*>(this, 0x20) = data_006F6974; // the second parent's table
    if (!heap) heap = sead::Heap::getCurrent();
    if (size == 0) size = heap->getMaxAllocatableSize(32) - 32;
    mBuffer = operator new[](size, heap, 32);
    create(mBuffer, size);
}
