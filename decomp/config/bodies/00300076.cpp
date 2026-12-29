s32 _printf_truncate_signed(s32 value, PrintfState* state)
{
    if (state->mFlags & cPrintfFlag_Char) return (s8)value;
    if (state->mFlags & cPrintfFlag_Short) return (s16)value;
    return value;
}
