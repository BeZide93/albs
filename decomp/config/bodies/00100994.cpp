extern void _printf_mbtowc(PrintfState* state, const char* text, s32 length) __asm__("func_00100994");

void _printf_mbtowc(PrintfState* state, const char* text, s32 length)
{
    // The first time only counts how many bytes are needed, and how many characters they are.
    char16 character;
    s32 shift[2] = { 0, 0 };
    s32 size = 0;
    s32 used = 0;
    bool hasPrecision = (state->mFlags & cPrintfFlag_Precision) != 0;
    for (; (!hasPrecision || size < state->mPrecision) && (used < length || text[used] != '\0'); ++used) {
        if (_mbrtowc(&character, text[used], shift) == 1) ++size;
    }
    state->mWidth -= size;
    _printf_pre_padding(state);
    shift[0] = shift[1] = 0;
    for (s32 i = 0; i < used; ++i) {
        if (_mbrtowc(&character, text[i], shift) != 1) continue;
        state->put(character);
        ++state->mCount;
    }
    _printf_post_padding(state);
}
