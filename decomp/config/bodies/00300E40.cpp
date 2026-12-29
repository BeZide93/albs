s32 _printf_input_wchar(PrintfState* state)
{
    const char16* format = (const char16*)state->mFormat;
    state->mFormat = (void*)(format + 1);
    return *format;
}
