s32 _printf_longlong_hex(PrintfState* state, s32 conversion, u64 value)
{
    // The digits, and behind them what stands in front of a pointer and of a number.
    const char* digits = state->mFlags & cPrintfFlag_UpperCase ? "0123456789ABCDEF@0X" : "0123456789abcdef@0x";
    s32 count = 0;
    for (; value != 0; value >>= 4) state->mBuffer[count++] = digits[value & 15];

    const char* prefix = digits;
    s32 prefixLength = 0;
    if (state->mFlags & cPrintfFlag_Alternate) {
        if (conversion == 'p') {
            prefix = digits + 16;
            prefixLength = 1;
        } else if (count != 0) {
            prefix = digits + 17;
            prefixLength = 2;
        }
    }
    return _printf_int_common(state, count, prefix, prefixLength);
}
