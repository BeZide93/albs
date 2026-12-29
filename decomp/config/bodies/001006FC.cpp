extern s32 vswprintf(char16* buffer, u32 size, const char16* format, va_list args) __asm__("func_001006FC");
extern "C" u32 func_00300E4A(const char16* format, void* out, void* args, const void* put);
extern "C" void func_00300E70(s32 character, char16** out);

s32 vswprintf(char16* buffer, u32 size, const char16* format, va_list args)
{
    char16* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };      // where the next one goes, and the end
    u32 length = func_00300E4A(format, out, *(void**)&args, (const void*)func_00300E70);
    if (size != 0) {
        ++out[1];
        func_00300E70(L'\0', out);
    }
    return length < size ? length : -1;
}
