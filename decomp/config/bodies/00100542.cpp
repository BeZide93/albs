s32 _printf_string(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_cs_common(state, va_arg(args, const char*), -1);
}
