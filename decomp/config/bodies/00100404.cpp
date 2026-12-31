s32 _printf_longlong_oct(PrintfState* state, u64 value)
{
    s32 count = 0;
    for (; value != 0; value >>= 3) state->mBuffer[count++] = '0' + (value & 7);

    const char* prefix = "";
    s32 prefixLength = 0;
    if ((state->mFlags & cPrintfFlag_Alternate) && ((state->mFlags & cPrintfFlag_Precision) || count != 0)) {
        prefix = "0";
        prefixLength = 1;
        --state->mPrecision;
    }
    return _printf_int_common(state, count, prefix, prefixLength);
}
