extern s32 _wcrtomb(char* to, char16 character, s32* state) __asm__("func_003004F4");

s32 _wcrtomb(char* to, char16 character, s32* state)
{
    const u8* table = *__rt_ctype_table();
    if (table[0x101] == 1) {                                                 // a character set with more than one byte for some
        const s32* entry = (const s32*)(table + 0x107);                      // how far its function is from the entry itself
        return ((s32 (*)(char*, char16, s32*))((s32)entry + *entry))(to, character, state);
    }
    if (character > 0xFF || table[character] == 0) return -1;
    *to = character;
    return 1;
}
