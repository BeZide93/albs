// Moves to an end that is 1 to 3 bytes after a multiple of 4: each word gets its last bytes from the word after it.
void moveMemoryToOffset1(void* destEnd, void* srcEnd, s32 size, u32 destOffset)
{
    u32* to = (u32*)((u32)destEnd & ~3);
    if (destOffset == 2) {
        moveMemoryToOffset2(to, srcEnd, size);
        return;
    }
    if (destOffset > 2) {
        moveMemoryToOffset3(to, srcEnd, size);
        return;
    }

    const u32* from = (const u32*)srcEnd;
    u32 kept = *to & ~0xFF;
    for (; size >= 4; size -= 4) {
        u32 word = *--from;
        *to-- = kept | word >> 24;
        kept = word << 8;
    }

    // The three bytes that are kept and what is left.
    const u8* lastFrom = (const u8*)from + 3;
    u8* lastTo = (u8*)(to + 1);
    for (size = (size + 3) & 7; size != 0; --size) *--lastTo = *--lastFrom;
}
