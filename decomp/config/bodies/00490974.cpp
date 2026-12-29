void* allocateMessageProjectMemory(s32 size)
{
    return operator new[](size, sMessageProjectHeap, 4);
}
