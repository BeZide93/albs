extern s32 vsnprintf(char* buffer, u32 size, const char* format, va_list args) __asm__("func_0010013C");
extern "C" s32 func_001002FE(const char* format, void* out, void* args, const void* put);
extern "C" void func_0010032E(s32 character, char** out);
extern "C" void func_00100324(s32 character, char** out);

s32 vsnprintf(char* buffer, u32 size, const char* format, va_list args)
{
    char* out[2] = { buffer, size != 0 ? buffer + size - 1 : buffer };        // where the next one goes, and the end
    s32 length = func_001002FE(format, out, *(void**)&args, (const void*)func_0010032E);
    if (size != 0) func_00100324('\0', out);
    return length;
}
