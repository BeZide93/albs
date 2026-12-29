extern s32 _printf_cs_common(PrintfState* state, const char* text, s32 length) __asm__("func_0010051C");

s32 _printf_cs_common(PrintfState* state, const char* text, s32 length)
{
    if (state->mIsWide) {
        _printf_mbtowc(state, text, length);
    } else {
        _printf_str(state, text, length);
    }
    return 1;
}
