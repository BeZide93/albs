s32 _printf_ll_oct(PrintfState* state, s32 conversion, va_list args)
{
    return _printf_longlong_oct(state, va_arg(args, u64));
}
