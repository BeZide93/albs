// Copies to a place that is 1 to 3 bytes after a multiple of 4: each word gets its first bytes from the word before.
void copyMemoryToOffset1(void* dest, void* src, s32 size, u32 destOffset)
{
    u32* to = (u32*)((u32)dest & ~3);
    if (destOffset == 2) {
        copyMemoryToOffset2(to, src, size);
        return;
    }
    if (destOffset > 2) {
        copyMemoryToOffset3(to, src, size);
        return;
    }

    const u32* from = (const u32*)src;
    u32 kept = *to & 0xFF;
    for (; size >= 4; size -= 4) {
        u32 word = *from++;
        *to++ = kept | word << 8;
        kept = word >> 24;
    }

    // The byte that is kept and what is left.
    const u8* lastFrom = (const u8*)from - 1;
    u8* lastTo = (u8*)to;
    for (size = (size + 1) & 7; size != 0; --size) *lastTo++ = *lastFrom++;
}
