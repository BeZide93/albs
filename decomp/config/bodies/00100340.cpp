extern void _printf_wctomb(PrintfState* state, const char16* text, s32 length) __asm__("func_00100340");

void _printf_wctomb(PrintfState* state, const char16* text, s32 length)
{
    // The first time only counts how many characters fit, and how many bytes they are.
    char bytes[8];
    s32 shift[2] = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != L'\0'); ++used) {
        u32 written = _wcrtomb(bytes, text[used], shift);
        if (written == -1) continue;
        if (hasPrecision && size + written > state->mPrecision) break;
        size += written;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift[0] = shift[1] = 0;
    for (s32 i = 0; i < used; ++i) {
        u32 written = _wcrtomb(bytes, text[i], shift);
        if (written == -1) continue;
        for (u32 j = 0; j < written; ++j) state->put(bytes[j]);
    }
    state->mCount += size;
    _printf_post_padding(state);
}
