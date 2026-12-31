void sead::UnitHeap::destroy()
{
    sHeapTreeLock.lock();
    sead::Heap* parent = mParent;
    void* start = mStart;
    this->~UnitHeap();
    if (parent != NULL && parent->isFreeable()) parent->free(start);
    sHeapTreeLock.unlock();
}
