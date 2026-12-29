void sead::ExpHeap::destroy()
{
    sHeapTreeLock.lock();
    sead::Heap* parent = mParent;
    void* start = mStart;
    this->~ExpHeap();
    if (parent != NULL && parent->isFreeable()) parent->free(start);
    sHeapTreeLock.unlock();
}
