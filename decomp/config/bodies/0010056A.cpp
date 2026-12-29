s32 _printf_wchar(PrintfState* state, s32 conversion, va_list args)
{
    char16* text = (char16*)state->mBuffer;
    text[0] = va_arg(args, s32);
    text[1] = L'\0';
    return _printf_lcs_common(state, text, 1);
}
