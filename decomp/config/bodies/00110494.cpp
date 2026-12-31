void func_00110494(void* to, u32 size, s32 value)
{
    s32* word = (s32*)to;
    for (; size >= 4; size -= 4) *word++ = value;
    u8* end = (u8*)word;
    if ((size & 2) != 0) {
        *(u16*)end = value;
        end += 2;
    }
    if ((size & 1) != 0) *end = value;
}
