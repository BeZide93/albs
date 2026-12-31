sead::Heap* sead::FrameHeap::tryCreate(u32 size, const sead::SafeString& name, sead::Heap* parent, s8 direction, bool isLockEnabled)
{
    sHeapTreeLock.lock();
    if (!parent) parent = sead::Heap::getCurrent();
    if (parent) {
        if (size == 0) size = parent->getMaxAllocatableSize(4);
        u32 heapSize = size + 3 & ~3;
        if (heapSize >= sizeof(sead::FrameHeap)) {
            u8* memory = (u8*)parent->tryAlloc(heapSize, direction * 4);
            if (memory) {
                void* place = direction == 1 ? memory : memory + heapSize - sizeof(sead::FrameHeap); // the heap itself stands at the end that everything is given out from
                sead::FrameHeap* heap = new (place) sead::FrameHeap(name, parent, memory, heapSize, direction, isLockEnabled);
                field<s32>(heap, 0x18) = (s32)data_006F7DA4;
                sead::CriticalSection* lock = heap->mFlags & 1 ? &heap->mCriticalSection : NULL;
                if (lock) lock->lock();
                bool isForward = heap->mDirection == 1;
                heap->mFreeStart = (u8*)heap->mStart + (isForward ? sizeof(sead::FrameHeap) : 0);
                heap->mFreeEnd = (u8*)heap->mStart + heap->mSize - (isForward ? 0 : sizeof(sead::FrameHeap));
                if (lock) lock->unlock();
                sHeapTreeLock.unlock();
                return heap;
            }
        }
    }
    sHeapTreeLock.unlock();
    return NULL;
}
