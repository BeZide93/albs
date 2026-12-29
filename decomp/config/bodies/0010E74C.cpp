void moveMemory(void* dest, void* src, u32 size)
{
    if (dest < src || size <= (u32)dest - (u32)src) {
        copyMemory(dest, src, size);
        return;
    }

    // The two overlap: from the end to the start.
    u8* to = (u8*)dest + size;
    u8* from = (u8*)src + size;
    if (size > 8) {
        if (((u32)from & 2) != 0) {
            *--to = *--from;
            *--to = *--from;
            size -= 2;
        }
        if (((u32)from & 1) != 0) {
            *--to = *--from;
            --size;
        }
        u32 destOffset = (u32)to & 3;
        if (destOffset != 0) {
            moveMemoryToOffset1(to, from, size, destOffset);
            return;
        }
        for (; size >= 32; size -= 32) {
            to -= 32;
            from -= 32;
            copy<8>(to, from);
        }
    }
    for (; size != 0; --size) *--to = *--from;
}
