extern s32 memcmp(const void* left, const void* right, u32 size) __asm__("func_00100858");

s32 memcmp(const void* left, const void* right, u32 size)
{
    const u8* a = (const u8*)left;
    const u8* b = (const u8*)right;
    if ((((u32)a | (u32)b) & 3) == 0) {
        for (; size >= 4; size -= 4, a += 4, b += 4) {
            u32 wordA = *(const u32*)a;
            u32 wordB = *(const u32*)b;
            if (wordA == wordB) continue;
            for (s32 above = 24; above > 0; above -= 8) {
                s32 difference = (wordA << above >> above) - (wordB << above >> above);
                if (difference != 0) return difference;
            }
            return (wordA >> 24) - (wordB >> 24);
        }
    }
    for (; size != 0; --size) {
        s32 difference = *a++ - *b++;
        if (difference != 0) return difference;
    }
    return 0;
}
