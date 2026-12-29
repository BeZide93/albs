void sead::FrameHeap::destroy()
{
    sHeapTreeLock.lock();
    sead::Heap* parent = mParent;
    void* start = mStart;
    this->~FrameHeap();
    if (parent != NULL && parent->isFreeable()) parent->free(start);
    sHeapTreeLock.unlock();
}
