s32 _printf_ll_hex(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_hex(state, conversion, va_arg(args, u64));
}
