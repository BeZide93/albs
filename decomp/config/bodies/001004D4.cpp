s32 _printf_int_hex(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_hex(state, conversion, _printf_truncate_unsigned(va_arg(args, u32), state));
}
