s32 _printf_char(PrintfState* state, s32 conversion, va_list args)
{
    state->mBuffer[0] = va_arg(args, s32);
    state->mBuffer[1] = '\0';
    return _printf_cs_common(state, state->mBuffer, 1);
}
