void* allocateMessageSetMemory(s32 size)
{
    return operator new[](size, sMessageSetHeap, 4);
}
