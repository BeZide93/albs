s32 _printf_int_dec(PrintfState* state, s32 conversion, va_list args)
{
    const char* sign = "";
    s32 signLength = 0;
    u32 value = va_arg(args, u32);
    if (conversion == 'u') {
        value = _printf_truncate_unsigned(value, state);
    } else {
        s32 number = _printf_truncate_signed(value, state);
        value = number;
        if (number < 0) {
            value = -number;
            sign = "-";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Plus) {
            sign = "+";
            signLength = 1;
        } else if (state->mFlags & cPrintfFlag_Space) {
            sign = " ";
            signLength = 1;
        }
    }
    s32 count = 0;
    for (; value != 0; value /= 10) state->mBuffer[count++] = '0' + value % 10;
    return _printf_int_common(state, count, sign, signLength);
}
