extern s32 _printf_char_common(const char* format, void* out, va_list args, const void* put) __asm__("func_001002FE");

s32 _printf_char_common(const char* format, void* out, va_list args, const void* put)
{
    PrintfState state;
    state.mPut = (void*)put;
    state.mOut = out;
    state.mGet = (void*)_printf_input_char;
    state.mFormat = (void*)format;
    state.mIsWide = false;
    return __printf(&state, args);
}
