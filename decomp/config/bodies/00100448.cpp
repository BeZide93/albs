s32 _printf_int_oct(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_oct(state, _printf_truncate_unsigned(va_arg(args, u32), state));
}
