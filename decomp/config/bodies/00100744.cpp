extern s32 swprintf(char16* buffer, u32 size, const char16* format, ...) __asm__("func_00100744");
extern "C" u32 func_00300E4A(const char16* format, void* out, void* args, const void* put);
extern "C" void func_00300E70(s32 character, char16** out);

s32 swprintf(char16* buffer, u32 size, const char16* format, ...)
{
    char16* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };      // where the next one goes, and the end
    va_list args;
    va_start(args, format);
    u32 length = func_00300E4A(format, out, *(void**)&args, (const void*)func_00300E70);
    va_end(args);
    if (size != 0) {
        ++out[1];
        func_00300E70(L'\0', out);
    }
    return length < size ? length : -1;
}
