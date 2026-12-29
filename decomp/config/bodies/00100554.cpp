extern s32 _printf_lcs_common(PrintfState* state, const char16* text, s32 length) __asm__("func_00100554");

s32 _printf_lcs_common(PrintfState* state, const char16* text, s32 length)
{
    if (state->mIsWide) {
        _printf_wstr(state, text, length);
    } else {
        _printf_wctomb(state, text, length);
    }
    return 1;
}
