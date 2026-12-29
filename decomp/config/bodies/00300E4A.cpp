extern s32 _printf_wchar_common(const char16* format, void* out, va_list args, const void* put) __asm__("func_00300E4A");

s32 _printf_wchar_common(const char16* format, void* out, va_list args, const void* put)
{
    PrintfState state;
    state.mPut = (void*)put;
    state.mOut = out;
    state.mGet = (void*)_printf_input_wchar;
    state.mFormat = (void*)format;
    state.mIsWide = true;
    return __printf(&state, args);
}
