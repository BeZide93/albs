s32 _printf_input_char(PrintfState* state)
{
    const char* format = (const char*)state->mFormat;
    state->mFormat = (void*)(format + 1);
    return *format;
}
