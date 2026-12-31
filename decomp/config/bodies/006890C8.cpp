static char* createBuffer(s32 size, sead::Heap* heap)
{
    char* buffer = new (heap, 4) char[size];
    if (buffer != NULL) memset(buffer, 0, size);
    return buffer;
}

sead::HeapSafeString::HeapSafeString(sead::Heap* heap, const sead::SafeString& text)
    : BufferedSafeString(createBuffer(text.calcLength() + 1, heap), text.calcLength() + 1)
{
    copy(text);
}
