s32 _mbrtowc(char16* character, u8 byte, s32* state)
{
    const u8* table = *__rt_ctype_table();
    if (table[0x101] == 1) {                                                 // a character set with more than one byte for some
        const s32* entry = (const s32*)(table + 0x103);                      // how far its function is from the entry itself
        return ((s32 (*)(char16*, u8, s32*))((s32)entry + *entry))(character, byte, state);
    }
    if (table[byte] == 0) return -1;
    *character = byte;
    return 1;
}
