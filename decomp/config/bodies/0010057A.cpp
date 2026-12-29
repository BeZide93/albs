s32 _printf_wstring(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_lcs_common(state, va_arg(args, const char16*), -1);
}
