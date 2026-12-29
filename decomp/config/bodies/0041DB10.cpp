bool nw::snd::internal::FrameHeap::create(void* buffer, s32 size)
{
    if (mHeap) {
        clearSections();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }

    u32 start = ((u32)buffer + 3) & ~3;
    u32 end = (u32)buffer + size;
    if (start > end) return false;
    mHeap = nw::ut::FrameHeap::create((void*)start, end - start, 0, 0);
    if (!mHeap) return false;
    return newSection();
}
