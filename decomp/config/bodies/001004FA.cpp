s32 _printf_hex_ptr(PrintfState* state, s32 conversion, va_list args)
{
    state->mFlags |= cPrintfFlag_Precision;
    state->mPrecision = 8;
    return _printf_longlong_hex(state, conversion, va_arg(args, u32));
}
