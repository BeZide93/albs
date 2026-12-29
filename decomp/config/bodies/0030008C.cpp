u32 _printf_truncate_unsigned(u32 value, PrintfState* state)
{
    if (state->mFlags & cPrintfFlag_Char) return (u8)value;
    if (state->mFlags & cPrintfFlag_Short) return (u16)value;
    return value;
}
