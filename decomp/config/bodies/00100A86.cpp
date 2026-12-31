extern void* __aeabi_vec_cctor_nocookie_nodtor(void* to, void* from, s32 size, s32 count, const void* constructor) __asm__("func_00100A86");

void* __aeabi_vec_cctor_nocookie_nodtor(void* to, void* from, s32 size, s32 count, const void* constructor)
{
    if (constructor != NULL) {
        u8* source = (u8*)from;
        for (u8* element = (u8*)to; count-- != 0; element += size, source += size) ((void (*)(void*, void*))constructor)(element, source);
    }
    return to;
}
