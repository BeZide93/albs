// memmove for words: where the two areas overlap, it copies from the end.
void func_00116428(void* to, const void* from, u32 size)
{
    struct Block {
        u32 mWords[4];
    };

    if (to < from || size <= (u32)((u8*)to - (const u8*)from)) {
        memcpy(to, from, size);
        return;
    }
    u8* toEnd = (u8*)to + size;
    const u8* fromEnd = (const u8*)from + size;
    for (; ((u32)toEnd & 3) != 0; --size) *--toEnd = *--fromEnd;
    for (; size >= sizeof(Block); size -= sizeof(Block)) {
        toEnd -= sizeof(Block);
        fromEnd -= sizeof(Block);
        *(Block*)toEnd = *(const Block*)fromEnd;
    }
    for (; size > 0; --size) *--toEnd = *--fromEnd;
}
