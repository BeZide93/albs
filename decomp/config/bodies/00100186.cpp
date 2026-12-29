extern void _printf_str(PrintfState* state, const char* text, u32 length) __asm__("func_00100186");

void _printf_str(PrintfState* state, const char* text, u32 length)
{
    u32 size = 1;
    if (length != 1) {                                                       // one is a character of %c, which may be 0
        if (state->mFlags & cPrintfFlag_Precision) length = state->mPrecision;
        for (size = 0; size < length && text[size] != '\0';) ++size;
    }
    state->mWidth -= size;
    state->mCount += size;
    _printf_pre_padding(state);
    for (const char* end = text + size; text < end;) state->put(*text++);
    _printf_post_padding(state);
}
