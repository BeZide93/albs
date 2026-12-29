// The destructor of nn::fnd::HeapBase, which every heap ends with. Neither a parent nor children may be left.
nn::fnd::UnitHeap* destroyHeapBase(nn::fnd::UnitHeap* heap)
{
    field<const void*>(heap, 0) = data_006EFD10;
    if (heap->mParent != NULL) nndbgPanic();
    if (heap->mChildren != NULL) nndbgPanic();

    while (heap->mChildren != NULL) {
        nn::fnd::IntrusiveLinkedListNode* child = heap->mChildren;
        heap->mChildren = child->mNext;
        child->mNext = NULL;
        child->mPrev = NULL;
    }
    return heap;
}
